// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdarg.h>
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <cstring>
#include <stdint.h>
#include <windows.h>
#include <setjmp.h>
#include <string.h>
#include <limits.h>
#include "MemoryManager.h"
#include <new>
#include <atomic>
#include "shared/LuaState.h"
#include "enums/hkbInternal.h"
#include "enums/hkbInternal_hks.h"

// @f4 0x141a02b20  Havok/behavior/script/hkbscriptinit.cxx:38
namespace ns_hkbLuaBase_openLua {
extern "C" void hkbInternal_HksStateSettings_ctor(void* self);
extern "C" void* hkbInternal_hks_newstate(void* settings);
extern "C" char hkLuaMemoryCallback;

class hkbLuaBase
{
public:
    static void* openLua();
};

struct HksStateSettings
{
    char m_pad[8];
    void* m_callback;
    char m_rest[0x80];
};

// src: PC_PDB_2019 0x141a02b20
void* hkbLuaBase::openLua()
{
    HksStateSettings stateSettings;
    hkbInternal_HksStateSettings_ctor(&stateSettings);
    stateSettings.m_callback = &hkLuaMemoryCallback;
    return hkbInternal_hks_newstate(&stateSettings);
}
}   // namespace ns_hkbLuaBase_openLua

// @f4 0x141a02b60  Havok/behavior/script/hkbscriptinit.cxx:53
namespace ns_hkbLuaBase_initDebugger {
class hkbLuaBase
{
public:
    static bool isLuaDebuggerConnected(void* vL);
};

// src: PC_PDB_2019 0x141a02b60
bool hkbLuaBase::isLuaDebuggerConnected(void* vL)
{
    return false;
}
}   // namespace ns_hkbLuaBase_initDebugger

// @f4 0x141a02b70  Havok/behavior/script/hkbscriptinit.cxx:92
// src: PC_PDB_2019 0x141a02b70
struct hkbLuaBase
{
    static void closeLuaDebugger(void* vL);
};

// Closes the debugger session attached to the Lua state vL.
void hkbLuaBase::closeLuaDebugger(void* vL)
{
}

// @f4 0x141a02b80  Havok/behavior/script/hkbscriptinit.cxx:106
bool hkbLuaBase_isLuaDebuggerConnected()
{
    return false;
}

// @f4 0x141a02b90  Havok/behavior/script/hkbscriptinit.cxx:121
namespace ns_hkbLuaBase_getFileInfoFromFunction {
struct HksObject
{
    uint32_t type;
    uint32_t unk04;
    uint64_t value;
};

struct lua_State
{
    uint8_t unk00[0x48];
    HksObject* stack;
    uint8_t unk50[0x20];
    HksObject global;
};

struct lua_Debug
{
    uint8_t unk00[0x20];
    const char* source;
    uint8_t unk28[0x10];
    int line;
    uint8_t unk3c[0x214];
};

struct hkStringPtr
{
    void* m_stringAndFlag;
};

struct LuaFileInfo
{
    hkStringPtr m_fileName;
    int m_lineNumber;
};

lua_State* hkbLuaBase_convertToLuaState(void* vL);
void hkbInternal_hksi_lua_pushlstring(lua_State* state, const char* text, uint64_t length);
HksObject hkbInternal_hks_obj_getfield(lua_State* state, HksObject object, HksObject key);
int hkbInternal_lua_getinfo(lua_State* state, const int32_t& level, lua_Debug* debug);
void hkStringPtr_operator_assign_char(hkStringPtr* destination, const char* source);

extern int32_t str_S_2;

// src: PC_PDB_2019 0x141a02b90
int hkbLuaBase_getFileInfoFromFunction(void* vL, const char* functionName, LuaFileInfo* result)
{
    lua_State* state = hkbLuaBase_convertToLuaState(vL);
    HksObject global = state->global;

    if (functionName == 0)
    {
        HksObject* top = state->stack;
        HksObject* newTop = top + 1;
        top->type = (uint32_t)(uintptr_t)functionName;
        state->stack = newTop;
    }
    else
    {
        hkbInternal_hksi_lua_pushlstring(state, functionName, strlen(functionName));
    }

    HksObject* stack = state->stack;
    HksObject key = stack[-1];
    HksObject field = hkbInternal_hks_obj_getfield(state, global, key);
    stack = state->stack;
    stack[-1] = field;

    lua_Debug debugInfo;
    state->stack = stack;
    int status = hkbInternal_lua_getinfo(state, str_S_2, &debugInfo);
    if (status != 0)
    {
        hkStringPtr_operator_assign_char(&result->m_fileName, debugInfo.source);
        result->m_lineNumber = debugInfo.line;
    }
    return status;
}
}   // namespace ns_hkbLuaBase_getFileInfoFromFunction

// @f4 0x141a02c80  Havok/behavior/script/hkbscriptinit.cxx:146
namespace ns_hkbLuaBase_convertToLuaState {
// src: PC_PDB_2019 0x141a02c80  static hkbInternal::lua_State* hkbLuaBase::convertToLuaState(void* luaState)
struct hkbLuaBase_convertToLuaState
{
    hkbLuaBase_convertToLuaState();
};

hkbLuaBase_convertToLuaState::hkbLuaBase_convertToLuaState()
{
}
}   // namespace ns_hkbLuaBase_convertToLuaState

// @f4 0x141a02c90  Havok/behavior/script/hkbScriptInternal.cxx:69
namespace ns_hkbLuaInterpreterCheck {
namespace hkbInternal {

enum HksObjectType
{
    TANY = -2,
    TNONE = -1,
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12,
    NUM_TYPE_OBJECTS = 14
};

struct lua_State;

namespace hks {
struct cclosure;
struct HksClosure;
struct HksGlobal;
struct HashTable;
struct InternString;
struct Metatable;
struct StructInst;
struct UpValue;
struct UserData;
}

union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct GenericChunkHeader
{
    unsigned __int64 m_flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* m_next;
};

struct UserData : ChunkHeader
{
    HashTable* m_env;
    Metatable* m_meta;
    char m_data[8];
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

struct CallStack
{
    struct ActivationRecord;

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const void* m_current_lua_pc;
    const void* m_hook_return_addr;
    int m_hook_level;
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
};

void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 len);
HksObject hks_obj_getfield(lua_State* s, const HksObject object, const HksObject key);
int hksi_lua_error(lua_State* s);

}

namespace hkbLuaBase {

struct LuaOptions
{
    const char* m_functionName;
    const void* m_skeleton;
    const void* m_context;
    const void* m_handleEvent;
    void* m_generatorOutput;
    void* m_spatialQueryInterface;
    float m_timestep;
    int m_functionRef;
    unsigned int m_interpreterMagic;
};

}

static inline int isTopUserdata(hkbInternal::lua_State* s)
{
    const hkbInternal::HksObject* obj = s->m_apistack.top - 1;
    if (obj < s->m_apistack.base)
        return 0;
    unsigned int type = obj->t & 0xf;
    return type == hkbInternal::TUSERDATA || type == hkbInternal::TLIGHTUSERDATA;
}

static inline void* toTopUserdata(hkbInternal::lua_State* s)
{
    const hkbInternal::HksObject* obj = s->m_apistack.top - 1;
    if (obj < s->m_apistack.base)
        return 0;
    unsigned int type = obj->t & 0xf;
    if (type == hkbInternal::TUSERDATA)
        return obj->v.userData->m_data;
    if (type == hkbInternal::TLIGHTUSERDATA)
        return obj->v.ptr;
    return 0;
}

// src: PC_PDB_2019 0x141a02c90
void hkbLuaInterpreterCheck(hkbInternal::lua_State* s)
{
    using namespace hkbInternal;

    // Inlined hksi_lua_getglobal(s, "hkbSelf")
    HksObject globals = s->globals;
    hksi_lua_pushlstring(s, "hkbSelf", sizeof("hkbSelf") - 1);
    HksObject value = hks_obj_getfield(s, globals, *(s->m_apistack.top - 1));

    // Q14: __restrict on the popped stack pointer preserves the pop/push arithmetic in rax
    HksObject* __restrict popped = s->m_apistack.top;
    s->m_apistack.top = popped - 1;
    HksObject* dst = s->m_apistack.top;
    *dst = value;
    s->m_apistack.top = dst + 1;

    if (!isTopUserdata(s) || static_cast<const hkbLuaBase::LuaOptions*>(toTopUserdata(s))->m_interpreterMagic != 0x7344ee80u)
    {
        hksi_lua_pushlstring(s, "Cannot execute Lua here", sizeof("Cannot execute Lua here") - 1);
        hksi_lua_error(s);
    }

    --s->m_apistack.top;
}
}   // namespace ns_hkbLuaInterpreterCheck

// @f4 0x141a02d80  Havok/script/vm/virtualmachine/vm-core.cpp:325
namespace ns_hkbInternal_HksCompilerSettings_ctor {
// src: PC_PDB_2019 0x141a02d80 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class function;

extern char hkbInternal_hks_identity_map[];

struct hkbInternal_HksCompilerSettings_BytecodeSharingF_8f57
{
    hkbInternal_HksCompilerSettings_BytecodeSharingF_8f57() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct hkbInternal_HksCompilerSettings_IntLiteralOption_a585
{
    hkbInternal_HksCompilerSettings_IntLiteralOption_a585() : unk00(0) {}

    uint32_t unk00;   // 00
};

namespace hkbInternal {
class HksCompilerSettings
{
public:
    HksCompilerSettings();

    int m_emitStructCode;   // 00
    void* m_stripNames;   // 08 const char**
    int m_emitGlobalMemoization;   // 10
    int _m_isHksGlobalMemoTestingMode;   // 14
    hkbInternal_HksCompilerSettings_BytecodeSharingF_8f57 m_bytecodeSharingFormat;   // 18 hkbInternal::HksCompilerSettings::BytecodeSharingFormat
    hkbInternal_HksCompilerSettings_IntLiteralOption_a585 m_enableIntLiterals;   // 1C hkbInternal::HksCompilerSettings::IntLiteralOptions
    function* m_debugMap;   // 20
};
}


hkbInternal::HksCompilerSettings::HksCompilerSettings()
    : m_emitStructCode((int)0x1), m_stripNames(0), m_emitGlobalMemoization((int)0x1), _m_isHksGlobalMemoTestingMode(0), m_bytecodeSharingFormat(), m_enableIntLiterals(), m_debugMap((function*)hkbInternal_hks_identity_map)
{
}
}   // namespace ns_hkbInternal_HksCompilerSettings_ctor

// @f4 0x141a02db0  Havok/script/vm/virtualmachine/vm-core.cpp:338
namespace ns_hkbInternal_HksCompilerSettings_setStrip {
// src: PC_PDB_2019 0x141a02db0
namespace hkbInternal {
class HksCompilerSettings {
public:
    void setStrip(char const * *);
};
}

void hkbInternal::HksCompilerSettings::setStrip(char const * * functionNames)
{
    *reinterpret_cast<char const * **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x8) = functionNames;
}
}   // namespace ns_hkbInternal_HksCompilerSettings_setStrip

// @f4 0x141a02dc0  Havok/script/vm/virtualmachine/vm-core.cpp:343
int64_t hkbInternal_HksCompilerSettings_getStripSize(int64_t self)
{
  int64_t *value1;
  int64_t value2;
  int64_t index;

  value1 = *(int64_t **)(self + 8);
  if (value1 == (int64_t *)0x0) {
    return 0;
  }
  index = 0;
  value2 = *value1;
  while (value2 != 0) {
    value1 = value1 + 1;
    index = index + 1;
    value2 = *value1;
  }
  return index;
}

// @f4 0x141a02df0  Havok/script/vm/virtualmachine/vm-core.cpp:358
namespace ns_hkbInternal_HksStateSettings_ctor {
struct Allocator;
void hkbInternal_HksCompilerSettings_ctor(Allocator* allocator) throw();
const Allocator* hkbInternal_HksStateSettings_getDefaultCompilerSettings() throw();
void hkbInternal_hks_defaultAllocator();
void hkbInternal_hksDefaultPanic();
// src: reasoned name
extern char hkbInternal_hksDefaultLogger[];

// src: reasoned name
struct Allocator {
    void* unknown000[5];
    Allocator() { hkbInternal_HksCompilerSettings_ctor(this); }
};

// A script state's settings.  src: string "Main State"
struct StateSettings {
    int32_t stackSize;
    int32_t callDepth;
    void (*allocate)();
    void* allocateContext;
    void (*free)();
    void* panic;
    const char* name;
    int32_t unknown030;
    int32_t unknown034;
    int32_t unknown038;
    char unknown03c[4];
    Allocator allocator;
    void* unknown068;
    int32_t unknown070;
    char unknown074[4];
    void* unknown078;
    int32_t unknown080;
    int32_t unknown084;
    int32_t unknown088;

    StateSettings();
};

StateSettings::StateSettings()
{
    allocate = hkbInternal_hks_defaultAllocator;
    allocateContext = 0;
    free = hkbInternal_hksDefaultPanic;
    stackSize = 100;
    panic = hkbInternal_hksDefaultLogger;
    callDepth = 10;
    unknown030 = 8;
    unknown034 = 8;
    unknown038 = 0x80;
    name = "Main State";
    unknown070 = -1;
    unknown068 = 0;
    allocator = *hkbInternal_HksStateSettings_getDefaultCompilerSettings();
    unknown078 = 0;
    unknown080 = 0;
    unknown084 = 1;
    unknown088 = 0x20;
}
}   // namespace ns_hkbInternal_HksStateSettings_ctor

// @f4 0x141a02ed0  Havok/script/vm/virtualmachine/vm-core.cpp:380
namespace ns_hkbInternal_HksStateSettings_setDefaultCompilerSettings {
extern uint64_t hkbInternal_HksStateSettings_getDefaultCompilerSettings(void);

void hkbInternal_HksStateSettings_setDefaultCompilerSettings(uint64_t *settings)
{
  uint64_t *value1;

  value1 = (uint64_t *)hkbInternal_HksStateSettings_getDefaultCompilerSettings();
  *value1 = *settings;
  value1[1] = settings[1];
  value1[2] = settings[2];
  value1[3] = settings[3];
  value1[4] = settings[4];
  return;
}
}   // namespace ns_hkbInternal_HksStateSettings_setDefaultCompilerSettings

// @f4 0x141a02f10  Havok/script/vm/virtualmachine/vm-core.cpp:385
extern unsigned char s_defaultCompilerSettings[];

void* hkbInternal_HksStateSettings_getDefaultCompilerSettings()
{
    return s_defaultCompilerSettings;
}

// @f4 0x141a02f20  Havok/script/vm/platform/assert/assert.cpp:24
namespace ns_hkbInternal_hks_seterrorfunction {
extern void* hksErrorFunction;

void hkbInternal_hks_seterrorfunction(void* func)
{
    hksErrorFunction = func;
}
}   // namespace ns_hkbInternal_hks_seterrorfunction

// @f4 0x141a02f30  Havok/script/vm/platform/assert/assert.cpp:30
extern void* hksErrorFunction;

void* hkbInternal_hks_geterrorfunction()
{
    return hksErrorFunction;
}

// @f4 0x141a02f40  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3743
namespace ns_hkbInternal_HksFixedHeapSettings_ctor {
extern void hkbInternal_hks_defaultAllocator();
extern uint8_t hkbInternal_hks_defaultOutOfMemory;
extern uint8_t hkbInternal_hks_defaultLowWarn;

struct HksFixedHeapSettings
{
    uint64_t m_size;
    void* m_allocator;
    uint64_t m_userdata;
    void* m_outofmemory;
    uint32_t m_lowMemoryWarningPercent;
    uint32_t unk24;
    void* m_lowMemoryWarn;
};

HksFixedHeapSettings* hkbInternal_HksFixedHeapSettings_ctor(HksFixedHeapSettings* object)
{
    object->m_size = 0x200000;
    object->m_userdata = 0;
    object->m_allocator = (void*)&hkbInternal_hks_defaultAllocator;
    object->m_lowMemoryWarningPercent = 0x64;
    object->m_outofmemory = &hkbInternal_hks_defaultOutOfMemory;
    object->m_lowMemoryWarn = &hkbInternal_hks_defaultLowWarn;
    return object;
}
}   // namespace ns_hkbInternal_HksFixedHeapSettings_ctor

// @f4 0x141a02f90  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3755
namespace ns_hkbInternal_hks_fixedheapcreate {
typedef uint64_t (*Callback4R)(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t hkbInternal_hks_dlmalloc_hks_create_mspace_with_base(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_fixedheapcreate(uint64_t *settings)
{
  uint64_t value1;
  uint64_t value2;
  int64_t base;

  value2 = ((Callback4R)(settings[1]))((uint64_t)(settings[2]), (uint64_t)(0), (uint64_t)(0), (uint64_t)(*settings));
  base = hkbInternal_hks_dlmalloc_hks_create_mspace_with_base((uint64_t)(value2), (uint64_t)(*settings), (uint64_t)(0));
  *(uint64_t *)(base + 0x390) = settings[1];
  value1 = settings[2];
  *(uint64_t *)(base + 0x3a0) = value2;
  *(uint64_t *)(base + 0x398) = value1;
  *(uint64_t *)(base + 0x3b8) = settings[3];
  *(uint32_t *)(base + 0x3c0) = *(uint32_t *)(settings + 4);
  *(uint64_t *)(base + 0x3c8) = settings[5];
  return;
}
}   // namespace ns_hkbInternal_hks_fixedheapcreate

// @f4 0x141a03010  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3774
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_dlmalloc_hks_destroy_mspace(void);

void hkbInternal_hks_fixedheapdestroy(int64_t heap)
{
  uint64_t UNRECOVERED_JUMPTABLE;

  uint64_t value1;
  uint64_t value2;
  uint64_t value3;

  UNRECOVERED_JUMPTABLE = *(uint64_t *)(heap + 0x390);
  value1 = *(uint64_t *)(heap + 0x398);
  value2 = *(uint64_t *)(heap + 0x3a0);
  value3 = *(uint64_t *)(heap + 0x3b0);
  hkbInternal_hks_dlmalloc_hks_destroy_mspace();
                     ((Callback4V)(UNRECOVERED_JUMPTABLE))((uint64_t)(value1), (uint64_t)(value2), (uint64_t)(value3), (uint64_t)(0));
  return;
}

// @f4 0x141a03080  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3788
namespace ns_hkbInternal_hks_fixedheapallocator {
struct State
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t usedAmount;
    uint64_t limit;
    uint64_t unk3b8;
    uint32_t percent;
    uint32_t unk3c4;
    void (*callback)(State*, uint64_t, uint64_t);
};

void hkbInternal_hks_dlmalloc_hks_mspace_free(State* state);
void* hkbInternal_hks_dlmalloc_hks_mspace_realloc(State* state, void* tag, uint64_t amount);

void* hkbInternal_hks_fixedheapallocator(State* ud, void* ptr, uint64_t osize, uint64_t nsize)
{
    if (nsize == 0) {
        hkbInternal_hks_dlmalloc_hks_mspace_free(ud);
        ud->usedAmount -= osize;
        return 0;
    }

    void* result = hkbInternal_hks_dlmalloc_hks_mspace_realloc(ud, ptr, nsize);
    if (result != 0) {
        uint64_t limit = ud->limit;
        uint32_t percent = ud->percent;
        ud->usedAmount += nsize - osize;
        uint64_t used = ud->usedAmount;
        if (used > limit * percent / 100)
            ud->callback(ud, used, limit);
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_fixedheapallocator

// @f4 0x141a03140  Havok/script/vm/virtualmachine/memory/garbagecollectorweights.cpp:20
namespace ns_hkbInternal_hks_HksGcWeights_initialize {
struct HksGcWeights;

struct HksGcWeights
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    void initialize();
};


void HksGcWeights::initialize()
{
    m0 = 0x3c;
    m4 = 0x54;
    m8 = 0x78;
    mc = 0x18;
    m10 = 0x3c;
    m14 = 0xc;
    m18 = 3;
    m1c = 4;
    m20 = 4;
    m24 = 4;
    m28 = 0xc0;
    m2c = 0xc;
}
}   // namespace ns_hkbInternal_hks_HksGcWeights_initialize

// @f4 0x141a031a0  Havok/script/vm/virtualmachine/memory/garbagecollectorweights.cpp:71
int hkbInternal_hks_HksGcWeights_calculateScale(int *self)
{
  return (self[0xb] + self[10] + self[9] + self[8] + self[7] + self[6] +
          self[5] + self[4] + self[3] + self[2] + self[1] + *self) / 0x33;
}

// @f4 0x141a031f0  Havok/script/vm/virtualmachine/vm-core.cpp:574
void hkbInternal_hksi_lua_atpanic();

void hkbInternal_lua_atpanic(void)
{
    hkbInternal_hksi_lua_atpanic();
    return;
}

// @f4 0x141a03200  Havok/script/vm/virtualmachine/vm-core.cpp:826
namespace ns_hkbInternal_lua_call {
namespace hkbInternal
{
    struct lua_State;
    void hksi_lua_call(lua_State* s, int nargs, int nresults);

    // src: PC_PDB_2019 0x141a03200
    void lua_call(lua_State* s, int nargs, int nresults)
    {
        hksi_lua_call(s, nargs, nresults);
    }
}
}   // namespace ns_hkbInternal_lua_call

// @f4 0x141a03210  Havok/script/vm/virtualmachine/vm-core.cpp:624
namespace ns_hkbInternal_lua_close {
struct Container;

struct HksGlobal;

struct lua_State
{
    uint64_t unk00;
    uint64_t unk08;
    HksGlobal* inner;
};

struct HksGlobal
{
    void (*unk00)(void* arg, HksGlobal* self, int code, int flags);
    void* unk08;
    uint8_t unk10[0x48];
    uint8_t unk58;
    uint8_t unk59[0x14f];
    uint8_t unk1a8[0x30];
    void* unk1d8;
    uint8_t unk1e0[2];
    uint16_t unk1e2;
    uint8_t unk1e4[0x3a4];
    void* unk588;
    int32_t unk590;
};

void hkbInternal_hksi_hks_dumpstats(lua_State* object);
void hkbInternal_LuaPlus_LuaObject_Reset(void* item);
void hkbInternal_hks_GarbageCollector_shutdown(void* part);
void hkbInternal_hks_MemoryManager_release(HksGlobal* inner, void* data, uint64_t flags, int count);
void hkbInternal_hks_StringTable_shutdown(void* part, lua_State* object);
void hkbInternal_hks_MemoryManager_shutdown(Container*);

void hkbInternal_lua_close(lua_State* s)
{
    s->inner->unk590 = -1;
    hkbInternal_hksi_hks_dumpstats(s);

    void* item = s->inner->unk588;
    while (item != 0)
    {
        hkbInternal_LuaPlus_LuaObject_Reset(item);
        item = s->inner->unk588;
    }

    hkbInternal_hks_GarbageCollector_shutdown(&s->inner->unk58);

    hkbInternal_hks_MemoryManager_release(s->inner, s->inner->unk1d8, (uint64_t)s->inner->unk1e2 << 3, 0x13);

    HksGlobal* inner = s->inner;
    hkbInternal_hks_StringTable_shutdown(&inner->unk1a8, s);

    void* arg = inner->unk08;
    void (*callback)(void*, HksGlobal*, int, int) = inner->unk00;
    hkbInternal_hks_MemoryManager_shutdown(reinterpret_cast<Container*>(inner));
    return callback(arg, inner, 0x5a8, 0);
}
}   // namespace ns_hkbInternal_lua_close

// @f4 0x141a032e0  Havok/script/vm/virtualmachine/vm-core.cpp:1395
namespace ns_hkbInternal_lua_concat {
namespace hkbInternal
{
    struct lua_State;
    void hksi_lua_concat(lua_State* s, int n);

    // src: PC_PDB_2019 0x141a032e0
    void lua_concat(lua_State* s, int n)
    {
        hksi_lua_concat(s, n);
    }
}
}   // namespace ns_hkbInternal_lua_concat

// @f4 0x141a032f0  Havok/script/vm/virtualmachine/vm-core.cpp:938
namespace ns_hkbInternal_lua_cpcall {
void hkbInternal_hksi_lua_cpcall();

void hkbInternal_lua_cpcall(void)
{
    hkbInternal_hksi_lua_cpcall();
    return;
}
}   // namespace ns_hkbInternal_lua_cpcall

// @f4 0x141a03300  Havok/script/vm/virtualmachine/vm-core.cpp:1416
namespace ns_hkbInternal_lua_createtable {
namespace hkbInternal
{
    struct lua_State;
    void hksi_lua_createtable(lua_State* s, int narr, int nrec);

    // src: PC_PDB_2019 0x141a03300
    void lua_createtable(lua_State* s, int narr, int nrec)
    {
        hksi_lua_createtable(s, narr, nrec);
    }
}
}   // namespace ns_hkbInternal_lua_createtable

// @f4 0x141a03310  Havok/script/vm/virtualmachine/vm-core.cpp:1050
void hkbInternal_hksi_hks_dump(void*, void*, void*, int);

void hkbInternal_lua_dump(void* apArg1, void* apArg2, void* apArg3)
{
    hkbInternal_hksi_hks_dump(apArg1, apArg2, apArg3, ::hkbInternal::HKS_BYTECODE_STRIPPING_NONE);
}

// @f4 0x141a03320  Havok/script/vm/virtualmachine/vm-core.cpp:1429
namespace ns_hkbInternal_lua_error {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_error(lua_State* s);

    // src: PC_PDB_2019 0x141a03320
    int lua_error(lua_State* s)
    {
        return hksi_lua_error(s);
    }
}
}   // namespace ns_hkbInternal_lua_error

// @f4 0x141a03330  Havok/script/vm/virtualmachine/vm-core.cpp:1000
namespace ns_hkbInternal_lua_gc {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_gc(lua_State* s, int what, int data);

    // src: PC_PDB_2019 0x141a03330
    int lua_gc(lua_State* s, int what, int data)
    {
        return hksi_lua_gc(s, what, data);
    }
}
}   // namespace ns_hkbInternal_lua_gc

// @f4 0x141a03340  Havok/script/vm/virtualmachine/vm-core.cpp:1520
namespace ns_hkbInternal_lua_getallocf {
void hkbInternal_hksi_lua_getallocf();

void hkbInternal_lua_getallocf(void)
{
    hkbInternal_hksi_lua_getallocf();
    return;
}
}   // namespace ns_hkbInternal_lua_getallocf

// @f4 0x141a03350  Havok/script/vm/virtualmachine/vm-core.cpp:1109
void hkbInternal_hksi_lua_load();

void hkbInternal_lua_load(void)
{
    hkbInternal_hksi_lua_load();
    return;
}

// @f4 0x141a03360  Havok/script/vm/virtualmachine/vm-core.cpp:392
namespace ns_hkbInternal_lua_newstate {
struct Context
{
    void* unk00;
    void* unk08;
    void* unk10;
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
    uint64_t unk88;
};

void hkbInternal_HksStateSettings_ctor(Context* context);
void hkbInternal_hksi_hks_newstate(Context* context);

void hkbInternal_lua_newstate(void* f, void* heap)
{
    Context settings;
    hkbInternal_HksStateSettings_ctor(&settings);
    settings.unk08 = f;
    settings.unk10 = heap;
    hkbInternal_hksi_hks_newstate(&settings);
}
}   // namespace ns_hkbInternal_lua_newstate

// @f4 0x141a033b0  Havok/script/vm/virtualmachine/vm-core.cpp:555
namespace ns_hkbInternal_lua_newthread {
namespace hkbInternal
{
    struct lua_State;
    lua_State* hksi_lua_newthread(lua_State* s);

    // src: PC_PDB_2019 0x141a033b0
    lua_State* lua_newthread(lua_State* s)
    {
        return hksi_lua_newthread(s);
    }
}
}   // namespace ns_hkbInternal_lua_newthread

// @f4 0x141a033c0  Havok/script/vm/virtualmachine/vm-core.cpp:1548
namespace ns_hkbInternal_lua_newuserdata {
namespace hkbInternal
{
    struct lua_State;
    void* hksi_lua_newuserdata(lua_State* s, size_t size);

    // src: PC_PDB_2019 0x141a033c0
    void* lua_newuserdata(lua_State* s, size_t size)
    {
        return hksi_lua_newuserdata(s, size);
    }
}
}   // namespace ns_hkbInternal_lua_newuserdata

// @f4 0x141a033d0  Havok/script/vm/virtualmachine/vm-core.cpp:914
namespace ns_hkbInternal_lua_pcall {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);

    // src: PC_PDB_2019 0x141a033d0
    int lua_pcall(lua_State* s, int nargs, int nresults, int errfunc)
    {
        return hksi_lua_pcall(s, nargs, nresults, errfunc);
    }
}
}   // namespace ns_hkbInternal_lua_pcall

// @f4 0x141a033e0  Havok/script/vm/virtualmachine/vm-core.cpp:1185
namespace ns_hkbInternal_lua_pushfstring {
// src: PC_PDB_2019 0x141a033e0

namespace hkbInternal
{
    struct lua_State
    {
    };

    // The formatter that takes a prepared argument list.
    const char* hksi_lua_pushvfstring(lua_State* L, const char* pfmt, char* args);

    // src: PC_PDB_2019 0x141a033e0
    char const* lua_pushfstring(lua_State* s, char const* fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        const char* result = hksi_lua_pushvfstring(s, fmt, args);
        va_end(args);
        return result;
    }
}
}   // namespace ns_hkbInternal_lua_pushfstring

// @f4 0x141a03410  Havok/script/vm/virtualmachine/vm-core.cpp:1228
void hkbInternal_hksi_lua_pushvfstring();

void hkbInternal_lua_pushvfstring(void)
{
    hkbInternal_hksi_lua_pushvfstring();
    return;
}

// @f4 0x141a03420  Havok/script/vm/virtualmachine/vm-core.cpp:1710
namespace ns_hkbInternal_lua_resume {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_resume(lua_State* s, int narg);

    // src: PC_PDB_2019 0x141a03420
    int lua_resume(lua_State* s, int narg)
    {
        return hksi_lua_resume(s, narg);
    }
}
}   // namespace ns_hkbInternal_lua_resume

// @f4 0x141a03430  Havok/script/vm/virtualmachine/vm-core.cpp:1780
void hkbInternal_hksi_lua_setallocf();

void hkbInternal_lua_setallocf(void)
{
    hkbInternal_hksi_lua_setallocf();
    return;
}

// @f4 0x141a03440  Havok/script/vm/virtualmachine/vm-core.cpp:1246
namespace ns_hkbInternal_lua_typename {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_lua_typename(lua_State* s, int tp);

    // src: PC_PDB_2019 0x141a03440
    const char* lua_typename(lua_State* s, int tp)
    {
        return hksi_lua_typename(s, tp);
    }
}
}   // namespace ns_hkbInternal_lua_typename

// @f4 0x141a03450  Havok/script/vm/virtualmachine/vm-core.cpp:1766
namespace ns_hkbInternal_lua_yield {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_yield(lua_State* s, int nresults);

    // src: PC_PDB_2019 0x141a03450
    int lua_yield(lua_State* s, int nresults)
    {
        return hksi_lua_yield(s, nresults);
    }
}
}   // namespace ns_hkbInternal_lua_yield

// @f4 0x141a03460  Havok/script/vm/virtualmachine/vm-core.cpp:1123
namespace ns_hkbInternal_hks_pushnamedcclosure {
void hkbInternal_hksi_hks_pushnamedcclosure();

void hkbInternal_hks_pushnamedcclosure(void)
{
    hkbInternal_hksi_hks_pushnamedcclosure();
    return;
}
}   // namespace ns_hkbInternal_hks_pushnamedcclosure

// @f4 0x141a03470  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:1162
struct Obj
{
    void hkbInternal_hks_profile();
};

void Obj::hkbInternal_hks_profile()
{
}

// @f4 0x141a03480  Havok/script/vm/virtualmachine/vm-core.cpp:1036
void hkbInternal_hksi_hks_dump();

void hkbInternal_hks_dump(void)
{
    hkbInternal_hksi_hks_dump();
    return;
}

// @f4 0x141a03490  Havok/script/vm/virtualmachine/vm-core.cpp:610
namespace ns_hkbInternal_hks_dumpstats {
namespace hkbInternal
{
    struct lua_State;
    void hksi_hks_dumpstats(lua_State* s);

    // src: PC_PDB_2019 0x141a03490
    void hks_dumpstats(lua_State* s)
    {
        hksi_hks_dumpstats(s);
    }
}
}   // namespace ns_hkbInternal_hks_dumpstats

// @f4 0x141a034a0  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:1211
namespace ns_hkbInternal_hks_tick {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

// The script VM tick is stubbed out.
// src: PC_PDB_2019 0x141a034a0
void hks_tick(lua_State* s)
{
}

}
}   // namespace ns_hkbInternal_hks_tick

// @f4 0x141a034b0  Havok/script/vm/virtualmachine/vm-core.cpp:1095
namespace ns_hkbInternal_hks_load {
void hkbInternal_hksi_hks_load();

void hkbInternal_hks_load(void)
{
    hkbInternal_hksi_hks_load();
    return;
}
}   // namespace ns_hkbInternal_hks_load

// @f4 0x141a034c0  Havok/script/vm/virtualmachine/vm-core.cpp:508
void hkbInternal_hksi_hks_newstate();

void hkbInternal_hks_newstate(void)
{
    hkbInternal_hksi_hks_newstate();
    return;
}

// @f4 0x141a034d0  Havok/script/vm/virtualmachine/vm-core.cpp:294
namespace ns_hkbInternal_hks_setname {
namespace hkbInternal
{
    struct lua_State;
    void hksi_hks_setname(lua_State* s, const char* name);

    // src: PC_PDB_2019 0x141a034d0
    void hks_setname(lua_State* s, const char* name)
    {
        hksi_hks_setname(s, name);
    }
}
}   // namespace ns_hkbInternal_hks_setname

// @f4 0x141a034e0  Havok/script/vm/virtualmachine/vm-core.cpp:309
namespace ns_hkbInternal_hks_getname {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_hks_getname(lua_State* s);

    // src: PC_PDB_2019 0x141a034e0
    const char* hks_getname(lua_State* s)
    {
        return hksi_hks_getname(s);
    }
}
}   // namespace ns_hkbInternal_hks_getname

// @f4 0x141a034f0  Havok/script/vm/virtualmachine/vm-core.cpp:1793
void hkbInternal_hksi_hks_graphheap();

void hkbInternal_hks_graphheap(void)
{
    hkbInternal_hksi_hks_graphheap();
    return;
}

// @f4 0x141a03500  Havok/script/vm/virtualmachine/vm-core.cpp:1806
namespace ns_hkbInternal_hks_memorystats {
namespace hkbInternal
{
    struct lua_State;
    void hksi_hks_memorystats(lua_State* s, char const* filename);

    // src: PC_PDB_2019 0x141a03500
    void hks_memorystats(lua_State* s, char const* filename)
    {
        hksi_hks_memorystats(s, filename);
    }
}
}   // namespace ns_hkbInternal_hks_memorystats

// @f4 0x141a03510  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:68
void hkbInternal_hksi_lua_gethook();

void hkbInternal_lua_gethook(void)
{
    hkbInternal_hksi_lua_gethook();
    return;
}

// @f4 0x141a03520  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:83
namespace ns_hkbInternal_lua_gethookcount {
void hkbInternal_hksi_lua_gethookcount();

void hkbInternal_lua_gethookcount(void)
{
    hkbInternal_hksi_lua_gethookcount();
    return;
}
}   // namespace ns_hkbInternal_lua_gethookcount

// @f4 0x141a03530  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:98
void hkbInternal_hksi_lua_gethookmask();

void hkbInternal_lua_gethookmask(void)
{
    hkbInternal_hksi_lua_gethookmask();
    return;
}

// @f4 0x141a03540  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:133
namespace ns_hkbInternal_lua_sethook {
void hkbInternal_hksi_lua_sethook();

void hkbInternal_lua_sethook(void)
{
    hkbInternal_hksi_lua_sethook();
    return;
}
}   // namespace ns_hkbInternal_lua_sethook

// @f4 0x141a03550  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:817
namespace ns_hkbInternal_lua_getinfo {
namespace hkbInternal
{
    struct lua_State;
    struct lua_Debug;
    int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);

    // src: PC_PDB_2019 0x141a03550
    int lua_getinfo(lua_State* s, const char* what, lua_Debug* ar)
    {
        return hksi_lua_getinfo(s, what, ar);
    }
}
}   // namespace ns_hkbInternal_lua_getinfo

// @f4 0x141a03560  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:841
namespace ns_hkbInternal_lua_getlocal {
namespace hkbInternal
{
    struct lua_State;
    struct lua_Debug;
    const char* hksi_lua_getlocal(lua_State* s, lua_Debug* ar, int n);

    // src: PC_PDB_2019 0x141a03560
    const char* lua_getlocal(lua_State* s, lua_Debug* ar, int n)
    {
        return hksi_lua_getlocal(s, ar, n);
    }
}
}   // namespace ns_hkbInternal_lua_getlocal

// @f4 0x141a03570  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:895
namespace ns_hkbInternal_lua_getstack {
namespace hkbInternal
{
    struct lua_State;
    struct lua_Debug;
    int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);

    // src: PC_PDB_2019 0x141a03570
    int lua_getstack(lua_State* s, int level, lua_Debug* ar)
    {
        return hksi_lua_getstack(s, level, ar);
    }
}
}   // namespace ns_hkbInternal_lua_getstack

// @f4 0x141a03580  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:959
namespace ns_hkbInternal_lua_getupvalue {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_lua_getupvalue(lua_State* s, int funcindex, int n);

    // src: PC_PDB_2019 0x141a03580
    const char* lua_getupvalue(lua_State* s, int funcindex, int n)
    {
        return hksi_lua_getupvalue(s, funcindex, n);
    }
}
}   // namespace ns_hkbInternal_lua_getupvalue

// @f4 0x141a03590  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:988
namespace ns_hkbInternal_lua_setlocal {
namespace hkbInternal
{
    struct lua_State;
    struct lua_Debug;
    const char* hksi_lua_setlocal(lua_State* s, lua_Debug* ar, int n);

    // src: PC_PDB_2019 0x141a03590
    const char* lua_setlocal(lua_State* s, lua_Debug* ar, int n)
    {
        return hksi_lua_setlocal(s, ar, n);
    }
}
}   // namespace ns_hkbInternal_lua_setlocal

// @f4 0x141a035a0  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:1057
namespace ns_hkbInternal_lua_setupvalue {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_lua_setupvalue(lua_State* s, int funcindex, int n);

    // src: PC_PDB_2019 0x141a035a0
    const char* lua_setupvalue(lua_State* s, int funcindex, int n)
    {
        return hksi_lua_setupvalue(s, funcindex, n);
    }
}
}   // namespace ns_hkbInternal_lua_setupvalue

// @f4 0x141a035b0  Havok/script/vm/virtualmachine/vm-core.cpp:1504
void hkbInternal_hksi_hks_error();

void hkbInternal_hks_error(void)
{
    hkbInternal_hksi_hks_error();
    return;
}

// @f4 0x141a035c0  Havok/script/vm/virtualmachine/vm-core.cpp:1162
namespace ns_hkbInternal_hks_pushcclosure {
void hkbInternal_hksi_hks_pushcclosure();

void hkbInternal_hks_pushcclosure(void)
{
    hkbInternal_hksi_hks_pushcclosure();
    return;
}
}   // namespace ns_hkbInternal_hks_pushcclosure

// @f4 0x141a035d0  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:1251
void hkbInternal_hksi_hks_setfname();

void hkbInternal_hks_setfname(void)
{
    hkbInternal_hksi_hks_setfname();
    return;
}

// @f4 0x141a035e0  Havok/script/vm/virtualmachine/vm-core.cpp:1844
namespace ns_hkbInternal_hks_setgcweights {
void hkbInternal_hksi_hks_setgcweights();

void hkbInternal_hks_setgcweights(void)
{
    hkbInternal_hksi_hks_setgcweights();
    return;
}
}   // namespace ns_hkbInternal_hks_setgcweights

// @f4 0x141a035f0  Havok/script/vm/virtualmachine/vm-core.cpp:1856
void hkbInternal_hksi_hks_getgcweights();

void hkbInternal_hks_getgcweights(void)
{
    hkbInternal_hksi_hks_getgcweights();
    return;
}

// @f4 0x141a03600  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:53
void hkbInternal_hksi_hks_debugprint();

void hkbInternal_hks_debugprint(void)
{
    hkbInternal_hksi_hks_debugprint();
    return;
}

// @f4 0x141a03610  Havok/script/vm/virtualmachine/vm-core.cpp:1831
void hkbInternal_hksi_hks_debugbreakpoint();

void hkbInternal_hks_debugbreakpoint(void)
{
    hkbInternal_hksi_hks_debugbreakpoint();
    return;
}

// @f4 0x141a03620  Havok/script/vm/virtualmachine/vm-core_struct.cpp:66
void hkbInternal_hksi_hks_structname();

void hkbInternal_hks_structname(void)
{
    hkbInternal_hksi_hks_structname();
    return;
}

// @f4 0x141a03630  Havok/script/vm/virtualmachine/vm-core_struct.cpp:148
void hkbInternal_hksi_hks_structid();

void hkbInternal_hks_structid(void)
{
    hkbInternal_hksi_hks_structid();
    return;
}

// @f4 0x141a03640  Havok/script/vm/virtualmachine/vm-core_struct.cpp:107
void hkbInternal_hksi_hks_newstruct();

void hkbInternal_hks_newstruct(void)
{
    hkbInternal_hksi_hks_newstruct();
    return;
}

// @f4 0x141a03650  Havok/script/vm/virtualmachine/vm-aux.cpp:1570
void hkbInternal_hksi_hksL_checkstruct();

void hkbInternal_hksL_checkstruct(void)
{
    hkbInternal_hksi_hksL_checkstruct();
    return;
}

// @f4 0x141a03660  Havok/script/vm/virtualmachine/vm-core.cpp:1983
void hkbInternal_hksi_hks_combine();

void hkbInternal_hks_combine(void)
{
    hkbInternal_hksi_hks_combine();
    return;
}

// @f4 0x141a03670  Havok/script/vm/virtualmachine/vm-core.cpp:563
uint64_t hkbInternal_hksi_lua_atpanic(int64_t s,uint64_t panicf)
{
  uint64_t value1;

  value1 = *(uint64_t *)(*(int64_t *)(s + 0x10) + 0x580);
  *(uint64_t *)(*(int64_t *)(s + 0x10) + 0x580) = panicf;
  return value1;
}

// @f4 0x141a03690  Havok/script/vm/virtualmachine/vm-core.cpp:817
void hkbInternal_hks_vm_call_internal(void* obj, int64_t index, int value, int flags);

void hkbInternal_hksi_lua_call(void* obj, int index, int value)
{
	hkbInternal_hks_vm_call_internal(obj, index, value, 0);
}

// @f4 0x141a036b0  Havok/script/vm/virtualmachine/vm-core.cpp:617
namespace ns_hkbInternal_hksi_lua_close {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

// The script VM tick is stubbed out.
// src: PC_PDB_2019 0x141a036b0
void hksi_lua_close(lua_State* s)
{
}

}
}   // namespace ns_hkbInternal_hksi_lua_close

// @f4 0x141a036c0  Havok/script/vm/virtualmachine/vm-core.cpp:1340
namespace ns_hkbInternal_hksi_lua_concat {
// Havok Script (hks) API: lua_concat, as Lua 5.1's lapi.c (luaV_concat's loop inlined, hks style).
namespace hkbInternal
{
    struct lua_State;
    struct hksInstruction;

    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    namespace hks
    {
        class InternString;

        enum Metamethod
        {
            HKS_TM_CONCAT = 9
        };

        class StringTable
        {
        public:
            InternString* internHashed(lua_State* L, const char* str, size_t len, unsigned int hash);
        };

        class CallStack
        {
        public:
            void growApiStack(lua_State* L, int extra);
        };

        void callBinaryHandler(lua_State* L, const HksObject* p1, const HksObject* p2, Metamethod event,
                               const char* opName, const hksInstruction* pc);
    }

    struct HksGlobal
    {
        uint8_t pad0000[0x1a8];
        hks::StringTable m_stringTable;   // 0x1a8
    };

    struct lua_State
    {
        uint8_t pad0000[0x10];
        HksGlobal* m_global;          // 0x10
        hks::CallStack m_callStack;   // 0x18
        uint8_t pad0019[0x2f];
        HksObject* m_top;             // 0x48
        HksObject* m_base;            // 0x50
        HksObject* m_stackEnd;        // 0x58
    };

    enum
    {
        LUA_TNUMBER = 3,
        LUA_TSTRING = 4
    };

    int concatenateStrings(lua_State* L, int total);

    extern const char str_empty[];   // ""
    extern const char str_empty_31[];   // the concatenation operator's name

    __forceinline bool hks_obj_tostringable(const HksObject* o)
    {
        unsigned int t = o->t & 0xf;
        return t == LUA_TNUMBER || t == LUA_TSTRING;
    }

    // src: PC_PDB_2019 0x141a036c0
    void hksi_lua_concat(lua_State* L, int n)
    {
        if (n < 0)
            return;
        if (n == 0)
        {
            // push the empty string
            hks::InternString* s = L->m_global->m_stringTable.internHashed(L, str_empty, 0, 0x6b6f7265);
            L->m_top->v = s;
            L->m_top->t = LUA_TSTRING;
            ++L->m_top;
            return;
        }
        if (n == 1)
            return;
        do
        {
            if (L->m_top + 3 > L->m_stackEnd)
                L->m_callStack.growApiStack(L, 3);
            HksObject* __restrict top = L->m_top;
            const HksObject* o1 = top - 2;
            const HksObject* o2 = top - 1;
            uint32_t t2 = o2->t & 0xf;
            if (hks_obj_tostringable(o1) && (t2 == LUA_TSTRING || t2 == LUA_TNUMBER))
                n -= concatenateStrings(L, n) - 1;
            else
            {
                hks::callBinaryHandler(L, o1, o2, hks::HKS_TM_CONCAT, str_empty_31, 0);
                // the result is pushed above the operands: move it below them and drop them
                top = L->m_top;
                HksObject c = *(top + (-1));
                top[-1] = top[-2];
                top[-2] = top[-3];
                top[-3] = c;
                --n;
                L->m_top -= 2;
            }
        } while (n > 1);
    }
}
}   // namespace ns_hkbInternal_hksi_lua_concat

// @f4 0x141a03820  Havok/script/vm/virtualmachine/vm-core.cpp:922
namespace ns_hkbInternal_hksi_lua_cpcall {
struct HksObject {
    uint32_t kind;
    void* object;
};

struct lua_State {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    HksObject* entry;
};

void hkbInternal_hksi_hks_pushcclosure(void* self, void* arg, void* unused, uint32_t zero, uint32_t zeroStack, uint32_t zeroStack2);
void hkbInternal_hksi_lua_pcall(void* self, uint32_t count, void* unused, uint32_t zero);

void hkbInternal_hksi_lua_cpcall(lua_State* s, void* func, void* ud)
{
    hkbInternal_hksi_hks_pushcclosure(s, func, 0, 0, 0, 0);

    HksObject* entry = s->entry;
    entry->object = ud;
    entry->kind = 2;
    s->entry = entry + 1;

    hkbInternal_hksi_lua_pcall(s, 1, 0, 0);
}
}   // namespace ns_hkbInternal_hksi_lua_cpcall

// @f4 0x141a03880  Havok/script/vm/virtualmachine/vm-core.cpp:1402
namespace ns_hkbInternal_hksi_lua_createtable {
namespace hkbInternal {

struct lua_State;

namespace hks {

struct HashTable {
    static HashTable* Create(lua_State* s, unsigned int narr, unsigned int nrec);
};

} // namespace hks

enum HksObjectType {
    TTABLE = 5
};

union HksValue {
    hks::HashTable* table;
    void* ptr;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

} // namespace hks

struct lua_State {
    void* m_chunkHeaderNext;
    void* m_chunkHeaderSize;
    void* m_global;
    void* m_callStackRecords;
    void* m_callStackLastRecord;
    void* m_callStackCurrent;
    void* m_callStackCurrentLuaPc;
    void* m_callStackHookReturnAddr;
    void* m_callStackHookLevel;
    hks::ApiStack m_apistack;
};

void hksi_lua_createtable(lua_State* s, int narr, int nrec);

// src: PC_PDB_2019 0x141a03880
void hksi_lua_createtable(lua_State* s, int narr, int nrec) {
    HksObject tableObj;
    tableObj.v.table = hks::HashTable::Create(s, narr, nrec);
    tableObj.t = TTABLE;
    HksObject* top = s->m_apistack.top;
    *top = tableObj;
    s->m_apistack.top = top + 1;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_createtable

// @f4 0x141a038c0  Havok/script/vm/virtualmachine/vm-core.cpp:1044
void hkbInternal_hksi_hks_dump(void*, void*, void*, int);

void hkbInternal_hksi_lua_dump(void* apArg1, void* apArg2, void* apArg3)
{
    hkbInternal_hksi_hks_dump(apArg1, apArg2, apArg3, ::hkbInternal::HKS_BYTECODE_STRIPPING_NONE);
}

// @f4 0x141a038d0  Havok/script/vm/virtualmachine/vm-core.cpp:1423
namespace ns_hkbInternal_hksi_lua_error {
void hkbInternal_hksi_hks_error(void*, unsigned int);

void hkbInternal_hksi_lua_error(void* s)
{
    hkbInternal_hksi_hks_error(s, hkbInternal::LUA_ERRRUN);
}
}   // namespace ns_hkbInternal_hksi_lua_error

// @f4 0x141a038e0  Havok/script/vm/virtualmachine/vm-core.cpp:947
namespace ns_hkbInternal_hksi_lua_gc {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_lua_gc@hkbInternal@@YAHPEAUlua_State@1@HH@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal { struct lua_State; int hksi_lua_gc(lua_State* s, int what, int data); }
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_CClosure;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_Closure;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_Header;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_State;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_StructInst;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_Table;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_Userdata;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	enum HksObjectType {};
}
namespace hkbInternal { namespace hks {
	enum GCResumePhase {};
}}
namespace hkbInternal { namespace hks {
	enum GC_Call_Type {};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	struct HksCompilerSettings
	{
		enum BytecodeSharingFormat {};
		enum IntLiteralOptions {};
		int m_emitStructCode;
		const char** m_stripNames;
		int m_emitGlobalMemoization;
		int _m_isHksGlobalMemoTestingMode;
		hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
		hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
		void* m_debugMap;
	};
}
namespace hkbInternal { namespace hks {
	class ChunkList
	{
	public:
		hkbInternal::hks::ChunkHeader m_head;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights
	{
		int m_removeString;
		int m_finalizeUserdataNoMM;
		int m_finalizeUserdataGcMM;
		int m_cleanCoroutine;
		int m_removeWeak;
		int m_markObject;
		int m_traverseString;
		int m_traverseUserdata;
		int m_traverseCoroutine;
		int m_traverseWeakTable;
		int m_freeChunk;
		int m_sweepTraverse;
	};
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector
	{
	public:
		struct GreyStack;
		struct RemarkStack;
		struct ResumeStack;
		struct WeakStack;
		struct ResumeStack
		{
			hkbInternal::hks::ResumeData_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		struct GreyStack
		{
			hkbInternal::HksObject* m_storage;
			unsigned __int64 m_numEntries;
			unsigned __int64 m_numAllocated;
		};
		struct RemarkStack
		{
			hkbInternal::hks::HashTable** m_storage;
			unsigned __int64 m_numAllocated;
			unsigned __int64 m_numEntries;
		};
		struct WeakStack
		{
			hkbInternal::hks::WeakStack_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
	friend int hkbInternal::hksi_lua_gc(hkbInternal::lua_State* s, int what, int data);
		private:
		void createFinalizerState();
	public:
		int setStepMul(int mul);
		int stepNonIncremental(hkbInternal::lua_State * callingState, hkbInternal::hks::GC_Call_Type callType);
		int stepIncremental(hkbInternal::lua_State * callingState, hkbInternal::hks::GC_Call_Type callType, int size);
		int m_target;
		int m_stepsLeft;
		int m_stepLimit;
		hkbInternal::hks::HksGcWeights m_costs;
		int m_unit;
		_SETJMP_FLOAT128 (*m_jumpPoint)[16];
		hkbInternal::lua_State* m_mainState;
		hkbInternal::lua_State* m_finalizerState;
		hkbInternal::hks::MemoryManager* m_memory;
		int m_phase;
		hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;
		hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;
		hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;
		hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;
		int m_finalizing;
		hkbInternal::HksObject m_safeTableValue;
		hkbInternal::lua_State* m_startOfStateStackList;
		hkbInternal::lua_State* m_endOfStateStackList;
		hkbInternal::lua_State* m_currentState;
		hkbInternal::HksObject m_safeValue;
		void* m_compiler;
		void* m_bytecodeReader;
		void* m_bytecodeWriter;
		int m_pauseMultiplier;
		int m_stepMultiplier;
		bool m_stopped;
		void* m_gcPolicy;
		unsigned __int64 m_pauseTriggerMemoryUsage;
		int m_stepTriggerCountdown;
		unsigned int m_stringTableIndex;
		unsigned int m_stringTableSize;
		hkbInternal::hks::UserData* m_lastBlackUD;
		hkbInternal::hks::UserData* m_activeUD;
	};
}}
namespace hkbInternal { namespace hks {
	class MemoryManager
	{
	public:
		enum ChunkColor {};
		void* m_allocator;
		void* m_allocatorUd;
		hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;
		unsigned __int64 m_used;
		unsigned __int64 m_highwatermark;
		hkbInternal::hks::ChunkList m_allocationList;
		hkbInternal::hks::ChunkList m_sweepList;
		hkbInternal::hks::ChunkHeader* m_lastKeptChunk;
		hkbInternal::lua_State* m_state;
	};
}}
namespace hkbInternal { namespace hks {
	struct ProtoList
	{
		hkbInternal::hks::StructProto** m_protoList;
		unsigned short m_protoSize;
		unsigned short m_protoAllocSize;
	};
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData
	{
		struct Stats;
		struct Stats
		{
			unsigned __int64 hksTime;
			unsigned __int64 callbackTime;
			unsigned __int64 gcTime;
			unsigned __int64 cFinalizerTime;
			unsigned __int64 compilerTime;
			unsigned int hkssTimeSamples;
			unsigned int callbackTimeSamples;
			unsigned int gcTimeSamples;
			unsigned int compilerTimeSamples;
			unsigned int num_newuserdata;
			unsigned int num_tablerehash;
			unsigned int num_pushstring;
			unsigned int num_pushcfunction;
			unsigned int num_newtables;
		};
		__int64 stackDepth;
		__int64 callbackDepth;
		unsigned __int64 lastTimer;
		hkbInternal::hks::RuntimeProfileData::Stats frameStats;
		unsigned __int64 gcStartTime;
		unsigned __int64 finalizerStartTime;
		unsigned __int64 compilerStartTime;
		unsigned __int64 compilerStartGCTime;
		unsigned __int64 compilerStartGCFinalizerTime;
		unsigned __int64 compilerCallbackStartTime;
		__int64 compilerDepth;
		void* outFile;
		hkbInternal::lua_State* rootState;
	};
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache
	{
	public:
		hkbInternal::HksObject m_objects[41];
	};
}}
namespace hkbInternal { namespace hks {
	class StringTable
	{
	public:
		hkbInternal::hks::InternString** m_data;
		unsigned int m_count;
		unsigned int m_mask;
		hkbInternal::hks::StringPinner* m_pinnedStrings;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal
	{
		hkbInternal::hks::MemoryManager m_memory;
		hkbInternal::hks::GarbageCollector m_collector;
		hkbInternal::hks::StringTable m_stringTable;
		hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;
		unsigned int m_tableVersionInitializer;
		hkbInternal::HksObject m_registry;
		hkbInternal::hks::ProtoList m_protoList;
		hkbInternal::hks::HashTable* m_structProtoByName;
		hkbInternal::hks::ChunkList m_userDataList;
		hkbInternal::lua_State* m_root;
		hkbInternal::hks::StaticStringCache m_staticStringCache;
		hkbInternal::hks::DebugInstance* m_debugger;
		void* m_profiler;
		hkbInternal::hks::RuntimeProfileData m_runProfilerData;
		hkbInternal::HksCompilerSettings m_compilerSettings;
		void* m_panicFunction;
		hkbInternal::LuaPlus::LuaObject* m_luaplusObjectList;
		int m_heapAssertionFrequency;
		int m_heapAssertionCount;
		void* m_logFunction;
		hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;
	};
}}
namespace hkbInternal {
	int hksi_lua_gc(hkbInternal::lua_State * s, int what, int data);
}
// ref: Lua 5.1.5 lapi.c lua_gc (MIT), the base of Havok Script
namespace hkbInternal {
int hksi_lua_gc(lua_State* s, int what, int data)
{
    int res = 0;
    switch (what)
    {
    case 0:
        s->m_global->m_collector.m_stopped = true;
        break;
    case 1:
    {
        hks::GarbageCollector& gc = s->m_global->m_collector;
        gc.m_stopped = false;
        if (gc.m_finalizerState == 0)
            gc.createFinalizerState();
        break;
    }
    case 3:
        res = (int)s->m_global->m_memory.m_used / 1024;
        break;
    case 4:
        res = (int)s->m_global->m_memory.m_used % 1024;
        break;
    case 6:
        res = s->m_global->m_collector.m_pauseMultiplier;
        s->m_global->m_collector.m_pauseMultiplier = data;
        break;
    case 7:
        res = s->m_global->m_collector.setStepMul(data);
        break;
    case 2:
        s->m_global->m_collector.stepNonIncremental(s, (hks::GC_Call_Type)1);
        break;
    case 5:
        res = s->m_global->m_collector.stepIncremental(s, (hks::GC_Call_Type)1, data);
        break;
    default:
        res = -1;
        break;
    }
    return res;
}
}
}   // namespace ns_hkbInternal_hksi_lua_gc

// @f4 0x141a03a30  Havok/script/vm/virtualmachine/vm-core.cpp:1512
uint64_t hkbInternal_hksi_lua_getallocf(int64_t s,uint64_t *ud)
{
  uint64_t *value1;

  value1 = *(uint64_t **)(s + 0x10);
  if (ud != (uint64_t *)0x0) {
    *ud = value1[1];
  }
  return *value1;
}

// @f4 0x141a03a50  Havok/script/vm/virtualmachine/vm-core.cpp:1103
namespace ns_hkbInternal_hksi_lua_load {
extern void hkbInternal_hksi_hks_load(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hksi_lua_load(int64_t s,uint64_t reader,uint64_t data,uint64_t chunkname)
{
  hkbInternal_hksi_hks_load((uint64_t)(s), (uint64_t)(*(int64_t *)(s + 0x10) + 0x558), (uint64_t)(reader), (uint64_t)(data), (uint64_t)(chunkname));
  return;
}
}   // namespace ns_hkbInternal_hksi_lua_load

// @f4 0x141a03a80  Havok/script/vm/virtualmachine/vm-core.cpp:518
namespace ns_hkbInternal_hksi_lua_newthread {
extern "C" {
extern char hkbInternal_hks_StaticStringCache_s_strings_35_m_flags[];
}

// hkbInternal_hksi_lua_newthread: 245 bytes.
// Real name (PC_PDB_2019): hkbInternal::hksi_lua_newthread
// Declaration: hkbInternal::lua_State* hkbInternal::hksi_lua_newthread(hkbInternal::lua_State* s)
// Decorated: ?hksi_lua_newthread@hkbInternal@@YAPEAUlua_State@1@PEAU21@@Z
// Locals: thread
// Original source file: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp
// Tag it: // src: PC_PDB_2019 0x141a03a80   (pack.json "pdb" has the layouts of the classes involved)
// src: PC_PDB_2019 0x141a03a80

namespace hkbInternal {
struct lua_State;
namespace hks {
    enum AllocTypes { ALLOC_TYPE_THREAD = 0xe };
    typedef struct { int type; void* value; } HksObject;
    typedef struct { HksObject* top; HksObject* base; } ApiStack;
    struct HksState {
        char m_pad00[0xb0];
        lua_State* m_state;
    };
    struct HksGlobal {
        char m_pad00[0x200];
        HksState* m_state;
    };
    struct DebugHook {
        void* m_hook;
        unsigned int m_flags;
        char m_padD4[4];
        unsigned int m_value;
        char m_padDC[0xc];
    };
    void* getMemoryNoSweep(lua_State*, size_t, AllocTypes);
}

struct lua_State {
    char m_pad00[0x10];
    hks::HksGlobal* m_global;
    char m_pad18[0x30];
    hks::ApiStack m_apistack;
    char m_pad58[0x18];
    hks::HksObject globals;
    hks::HksObject m_cEnv;
    char m_pad90[0x18];
    const char* m_name;
    lua_State* m_next;
    lua_State* m_nextStateStack;
    unsigned int m_status;
    unsigned int m_error;
    hks::DebugHook m_debugHook;
};

extern "C" {
void hkbInternal_init_state_common(hkbInternal::lua_State*, hkbInternal::lua_State*);
}

lua_State* hksi_lua_newthread(lua_State* s) {
    lua_State* thread = (lua_State*)hks::getMemoryNoSweep(
        s, sizeof(lua_State), hks::ALLOC_TYPE_THREAD);
    memset((char*)thread + 0x10, 0, 0xd8);
    thread->m_name = hkbInternal_hks_StaticStringCache_s_strings_35_m_flags;
    memcpy(&thread->globals, &s->globals, sizeof(hks::HksObject));
    thread->m_global = s->m_global;
    thread->m_debugHook.m_hook = s->m_debugHook.m_hook;
    thread->m_debugHook.m_flags = s->m_debugHook.m_flags;
    thread->m_debugHook.m_value = s->m_debugHook.m_value;
    thread->m_status = 1;

    thread->m_next = s->m_global->m_state->m_state;
    s->m_global->m_state->m_state = thread;

    hks::HksObject top = { 8, thread };
    hks::HksObject* topPtr = s->m_apistack.top;
    *topPtr = top;
    s->m_apistack.top = topPtr + 1;
    hkbInternal_init_state_common(s, thread);
    return thread;
}
}
}   // namespace ns_hkbInternal_hksi_lua_newthread

// @f4 0x141a03b80  Havok/script/vm/virtualmachine/vm-core.cpp:1528
namespace ns_hkbInternal_hksi_lua_newuserdata {
namespace hkbInternal
{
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

    struct lua_State;

    namespace hks
    {
        enum
        {
            TUSERDATA = 7,
            TCFUNCTION = 10
        };

        class CallStack
        {
        public:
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

        struct UserData
        {
            static UserData* Create(lua_State* s, size_t size);

            size_t m_hash;
            UserData* m_next;
            void* m_meta;
            size_t m_size;
        };

        struct cclosure
        {
            static cclosure* Create(lua_State* s, int (*function)(lua_State*), int numUpvalues, int isHksFunc, int treatClosureAsFunc);
        };

        struct HksGlobal
        {
            void* unk000;
            void* unk008;
            void* unk010;
            void* unk018;
            void* unk020;
            void* unk028;
            void* unk030;
            void* unk038;
            void* unk040;
            void* unk048;
            void* unk050;
            void* unk058;
            void* unk060;
            void* unk068;
            void* unk070;
            void* unk078;
            void* unk080;
            void* unk088;
            void* unk090;
            void* unk098;
            void* unk0a0;
            void* unk0a8;
            void* unk0b0;
            void* unk0b8;
            void* unk0c0;
            void* unk0c8;
            void* unk0d0;
            void* unk0d8;
            void* unk0e0;
            void* unk0e8;
            void* unk0f0;
            void* unk0f8;
            void* unk100;
            void* unk108;
            void* unk110;
            void* unk118;
            void* unk120;
            void* unk128;
            void* unk130;
            void* unk138;
            void* unk140;
            void* unk148;
            void* unk150;
            void* unk158;
            void* unk160;
            void* unk168;
            void* unk170;
            void* unk178;
            void* unk180;
            void* unk188;
            void* unk190;

            UserData* m_userDataList;
        };
    }

    struct lua_State
    {
        void* m_next;
        void* m_flags;
        hks::HksGlobal* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    void hksi_hks_setfname(lua_State* s, const char* name);

    // Creates a full userdata of `size` bytes, pushes it and returns its memory.
    // src: PC_PDB_2019 0x141a03b80
    void* hksi_lua_newuserdata(lua_State* s, size_t size)
    {
        hks::UserData* ud = hks::UserData::Create(s, size);
        HksObject userdata_object;
        userdata_object.t = hks::TUSERDATA;
        userdata_object.v.ptr = ud;
        hks_pushobject(s, userdata_object);
        hks::HksGlobal* g = s->m_global;
        ud->m_hash &= ~size_t(1);
        if (g->m_userDataList->m_next == ud)
        {
            g->m_userDataList = ud;
        }
        return ud + 1;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_newuserdata

// @f4 0x141a03be0  Havok/script/vm/virtualmachine/vm-core.cpp:834
namespace ns_hkbInternal_hksi_lua_pcall {
namespace hkbInternal {
struct lua_State;
struct hksInstruction;
namespace hks {
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
struct InternString;
} // namespace hks
union HksValue {
  hks::cclosure *cClosure;
  hks::HksClosure *closure;
  hks::UserData *userData;
  hks::HashTable *table;
  hks::StructInst *tstruct;
  hks::InternString *str;
  lua_State *thread;
  void *ptr;
  float number;
  unsigned native;
  int boolean;
};
struct HksObject {
  unsigned t;
  HksValue v;
};
namespace hks {
struct CallStack {
  struct ActivationRecord {
    HksObject *m_base;
    const hksInstruction *m_returnAddress;
    short m_tailCallDepth, m_numVarargs;
    int m_numExpectedReturns;
  };
  ActivationRecord *m_records, *m_lastrecord, *m_current;
  const hksInstruction *m_current_lua_pc, *m_hook_return_addr;
  int m_hook_level;
  void recoverFromError(lua_State *, int, HksObject *);
};
struct ApiStack {
  HksObject *top, *base, *alloc_top, *bottom;
};
} // namespace hks
namespace hks {
struct HksGlobal;
struct UpValue;
struct CallSite;
struct InternString;
struct DebugHook {
  void (*m_callback)();
  int m_mask, m_count, m_counter;
  bool m_inuse;
  const hksInstruction *m_prevPC;
};
} // namespace hks
struct lua_State {
  char gcObject[16];
  hks::HksGlobal *m_global;
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
  hks::UpValue *pending;
  HksObject globals, m_cEnv;
  hks::CallSite *m_callsites;
  int m_numberOfCCalls;
  void *m_context;
  hks::InternString *m_name;
  lua_State *m_next, *m_nextStateStack;
  int m_status, m_error;
  hks::DebugHook m_debugHook;
};
namespace hks {
typedef void (*ProtectedFunction)(lua_State *, void *, int,
                                  const hksInstruction *);
int runProtected(lua_State *, ProtectedFunction, void *, int);
void vm_call_internal(lua_State *, void *, int, const hksInstruction *);
} // namespace hks

// src: PC_PDB_2019 0x141a03be0
int hksi_lua_pcall(lua_State *s, int nargs, int nresults, int errfunc) {
  hks::ApiStack &stack = s->m_apistack;
  hks::CallStack &calls = s->m_callStack;
  int base = int(stack.base - stack.bottom);
  int top = int(stack.top - stack.bottom);
  int level = int(calls.m_current - calls.m_records);
  int depth = s->m_numberOfCCalls;
  bool inHook = s->m_debugHook.m_inuse;
  void *arg = reinterpret_cast<void *>(static_cast<ptrdiff_t>(nargs));
  int status = hks::runProtected(s, hks::vm_call_internal, arg, nresults);
  if (!status)
    return 0;
  {
    if (errfunc) {
      int index = (errfunc < 0 ? top : base - 1) + errfunc;
      HksObject *handler = stack.bottom + index;
      unsigned type = handler->t & 15;
      int handlerStatus = 1;
      if (type - 9u <= 1u) {
        HksObject *end = stack.top + 1;
        *stack.top = *handler;
        stack.top = end;
        HksObject *function = end - 1, *argument = end - 2;
        HksObject callback = *function;
        *function = *argument;
        *argument = callback;
        stack.top = end;
        handlerStatus = hks::runProtected(s, hks::vm_call_internal,
                                          reinterpret_cast<void *>(1), 1);
      }
      if (handlerStatus) {
        status = -300;
      }
    }
    s->m_numberOfCCalls = depth;
    calls.recoverFromError(s, level,
                           s->m_apistack.bottom + (ptrdiff_t(top) - nargs));
    HksObject *error = stack.top - 1;
    stack.base = stack.bottom + base;
    stack.top = stack.bottom + (ptrdiff_t(top) - (nargs + 1));
    HksObject *slot = stack.top;
    *slot = *error;
    s->m_apistack.top = slot + 1;
    if (s->m_debugHook.m_inuse && !inHook) {
      calls.m_hook_return_addr = 0;
      calls.m_hook_level = -2;
      s->m_debugHook.m_inuse = inHook;
    }
  }
  return status;
}
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_pcall

// @f4 0x141a03dc0  Havok/script/vm/virtualmachine/vm-core.cpp:1169
namespace ns_hkbInternal_hksi_lua_pushfstring {
// src: PC_PDB_2019 0x141a03dc0

namespace hkbInternal
{
    struct lua_State
    {
    };

    // The formatter that takes a prepared argument list.
    const char* hksi_lua_pushvfstring(lua_State* L, const char* pfmt, char* args);

    // src: PC_PDB_2019 0x141a03dc0
    char const* hksi_lua_pushfstring(lua_State* s, char const* fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        const char* result = hksi_lua_pushvfstring(s, fmt, args);
        va_end(args);
        return result;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_pushfstring

// @f4 0x141a03df0  Havok/script/vm/virtualmachine/vm-core.cpp:1206
namespace ns_hkbInternal_hksi_lua_pushvfstring {
namespace hkbInternal {

struct HksObj {
    uint32_t t;
    void* v;
};

struct HksGlobal {
    uint8_t pad00[0x1a8];
    uint8_t stringTable[1];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    HksObj* top;
};

extern "C" {
int __fastcall hkbInternal_hkss_stringPrintVector(char* buf, int size, const char* fmt, void* args);
char* __fastcall hkbInternal_hks_StringTable_internHashed(void* st, lua_State* s, const char* str, size_t len, uint32_t hash);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Formats a string into a stack buffer, interns it, pushes it on the Lua stack, and returns its C string.
// src: PC_PDB_2019 0x141a03df0
const char* hksi_lua_pushvfstring(lua_State* s, const char* fmt, void* argp) {
    char buff[512];
    int n = hkbInternal_hkss_stringPrintVector(buff, 512, fmt, argp);
    size_t len = static_cast<size_t>(n);
    HksGlobal* g = s->m_global;
    char* istr = hkbInternal_hks_StringTable_internHashed(g->stringTable, s, buff, len, stringHash_inline(buff, len));
    HksObj string_object;
    string_object.t = 4;
    string_object.v = istr;
    HksObj* top = s->top;
    *top = string_object;
    s->top = top + 1;
    return istr + 0x14;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_pushvfstring

// @f4 0x141a040b0  Havok/script/vm/virtualmachine/vm-core.cpp:1667
namespace ns_hkbInternal_hksi_lua_resume {
// Resumes a suspended coroutine and reports how it stopped.

namespace hkbInternal
{
    struct lua_State;
    struct hksInstruction;

    namespace hks
    {

        // src: reasoned name
        struct GlobalState
        {
            uint64_t unk000;
            uint64_t unk008;
            uint64_t unk010;
            uint64_t unk018;
            uint64_t unk020;
            uint64_t unk028;
            uint64_t unk030;
            uint64_t unk038;
            uint64_t unk040;
            uint64_t unk048;
            uint64_t unk050;
            uint64_t unk058;
            uint64_t unk060;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            uint64_t unk110;
            uint64_t unk118;
            uint64_t unk120;
            uint64_t unk128;
            uint64_t unk130;
            uint64_t unk138;
            uint64_t unk140;
            uint64_t unk148;
            uint64_t unk150;
            uint64_t unk158;
            uint64_t unk160;
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            uint64_t unk1D0;
            uint64_t unk1D8;
            uint64_t unk1E0;
            uint64_t unk1E8;
            uint64_t unk1F0;
            uint64_t unk1F8;
            lua_State* mainThread;
        };

        void vm_resume(lua_State* s, void* userData, int argCount, const hksInstruction* instruction);
        int runProtected(lua_State* s, void (*func)(lua_State*, void*, int, const hksInstruction*), void* userData, int argCount);
    }

    struct lua_State
    {
        uint64_t unk000;
        uint64_t unk008;
        hks::GlobalState* global;
        uint64_t unk018;
        uint64_t unk020;
        uint64_t unk028;
        uint64_t unk030;
        uint64_t unk038;
        uint64_t unk040;
        uint64_t unk048;
        uint64_t unk050;
        uint64_t unk058;
        uint64_t unk060;
        uint64_t unk068;
        uint64_t unk070;
        uint64_t unk078;
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0A0;
        uint64_t unk0A8;
        uint64_t unk0B0;
        uint64_t unk0B8;
        int status;
        int errorCode;
    };

    int hksi_luaL_error(lua_State* s, const char* format, ...);
    void hksi_lua_pushlstring(lua_State* s, const char* text, size_t length);

    // src: PC_PDB_2019 0x141a040b0
    int hksi_lua_resume(lua_State* s, int narg)
    {
        if (s->global->mainThread == s)
            return hksi_luaL_error(s, "You cannot resume the main state");

        if (s->status != 1 && s->status != 3)
        {
            hksi_lua_pushlstring(s, "cannot resume non-suspended coroutine", sizeof("cannot resume non-suspended coroutine") - 1);
            return -100;
        }

        if (hks::runProtected(s, hks::vm_resume, reinterpret_cast<void*>(static_cast<intptr_t>(narg)), 0) != 0)
        {
            s->status = 4;
            s->errorCode = -100;
        }

        switch (s->status)
        {
        case 1:
        case 2:
            return 0;
        case 3:
            return -2;
        case 4:
            return s->errorCode;
        }
        return 0;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_resume

// @f4 0x141a04170  Havok/script/vm/virtualmachine/vm-core.cpp:1774
namespace ns_hkbInternal_hksi_lua_setallocf {
struct lua_State;
struct HksGlobal;

struct lua_State
{
    uint8_t pad0[0x10];
    HksGlobal* m10; // +0x10
};

struct HksGlobal
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* hkbInternal_hksi_lua_setallocf(lua_State* s, void* f, void* ud)
{
    HksGlobal* value = s->m10;
    s->m10->m0 = f;
    value->m8 = ud;
    return value;
}
}   // namespace ns_hkbInternal_hksi_lua_setallocf

// @f4 0x141a04190  Havok/script/vm/virtualmachine/vm-core.cpp:1236
namespace ns_hkbInternal_hksi_lua_typename {
// src: PC_PDB_2019 0x141a04190

namespace hkbInternal
{
struct lua_State;

extern char const* hkbInternal_hks_TypeName_1[];

char const* hksi_lua_typename(lua_State* s, int tp)
{
    return hkbInternal_hks_TypeName_1[tp];
}
}
}   // namespace ns_hkbInternal_hksi_lua_typename

// @f4 0x141a041b0  Havok/script/vm/virtualmachine/vm-core.cpp:1718
namespace ns_hkbInternal_hksi_lua_yield {
namespace hkbInternal
{
    struct HksObject
    {
        uint64_t value;
        uint64_t type;
    };

    struct lua_State;

    struct HksGlobal
    {
        char pad00[0x200];
        lua_State* m_mainState;                 // 0x200
    };

    struct ApiStack
    {
        HksObject* m_top;                       // 0x48 in lua_State
        HksObject* m_base;                      // 0x50
        HksObject* m_alloc;
        HksObject* m_bottom;
    };

    struct lua_State
    {
        char pad00[0x10];
        HksGlobal* m_global;                    // 0x10
        char pad18[0x30];
        ApiStack m_apistack;                    // 0x48
        char pad68[0x30];
        int m_numberOfCCalls;                   // 0x98
        char pad9c[0x24];
        int m_status;                           // 0xc0
    };

    int hksi_luaL_error(lua_State* s, const char* fmt, ...);
    int hksi_lua_yield(lua_State* s, int nresults);
}

extern const char str_attempt_to_yield_across_metamethod_C_cal[];

// src: PC_PDB_2019 0x141a041b0
int hkbInternal::hksi_lua_yield(hkbInternal::lua_State* s, int nresults)
{
    using namespace hkbInternal;
    if (s->m_status != 2)
    {
        if (s->m_status == 3)
            return hksi_luaL_error(s, "attempt to yield a yielded coroutine");
        return hksi_luaL_error(s, "attempt to yield a paused coroutine");
    }
    if (s->m_numberOfCCalls > 1)
        return hksi_luaL_error(s, str_attempt_to_yield_across_metamethod_C_cal);
    if (s->m_global->m_mainState == s)
        return hksi_luaL_error(s, "You cannot yield the main state");
    for (int i = 0; i < nresults; i++)
        s->m_apistack.m_base[i] = s->m_apistack.m_top[i - nresults];
    s->m_apistack.m_top = s->m_apistack.m_base + nresults;
    s->m_status = 3;
    return -0x39355;
}
}   // namespace ns_hkbInternal_hksi_lua_yield

// @f4 0x141a042a0  Havok/script/vm/virtualmachine/vm-core.cpp:1117
namespace ns_hkbInternal_hksi_hks_pushnamedcclosure {
// src: PC_PDB_2019 0x141a042a0
//
// hksi_hks_pushnamedcclosure: pushes a C closure and gives it a name, with the
// profiler flag forwarded and no extra closure values.

namespace hkbInternal
{
struct lua_State;

void hksi_hks_pushcclosure(lua_State* s, int (*pfn)(lua_State*), int n, const char* functionName, int uiFlags,
                           int bTreatClosureAsFuncForProf);

void hksi_hks_pushnamedcclosure(lua_State* s, int (*fn)(lua_State*), int n, const char* functionName,
                                int treatClosureAsFuncForProf)
{
	hksi_hks_pushcclosure(s, fn, n, functionName, 0, treatClosureAsFuncForProf);
}
}
}   // namespace ns_hkbInternal_hksi_hks_pushnamedcclosure

// @f4 0x141a042e0  Havok/script/vm/virtualmachine/vm-core.cpp:1008
namespace ns_hkbInternal_hksi_hks_dump {
namespace hkbInternal {
namespace hks {
class BytecodeWriter;
}
}

hkbInternal::hks::BytecodeWriter* hkbInternal_hks_BytecodeWriter_getGcPrev(hkbInternal::hks::BytecodeWriter* writer);

namespace hkbInternal {

enum HksBytecodeStrippingLevel {
    HKS_STRIP_NONE = 0,
    HKS_STRIP_DEBUG = 1,
    HKS_STRIP_ALL = 2
};

enum HksObjectType {
    TANY = -2,
    TNONE = -1,
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12
};

struct lua_State;

typedef int (*HksWriter)(lua_State*, const void*, unsigned __int64, void*);

namespace hks {

struct Method;
class BytecodeWriter;

class BytecodeWriter {
public:
    BytecodeWriter(lua_State* s, HksWriter writer, void* data, HksBytecodeStrippingLevel strippingLevel, BytecodeWriter* prev);
    int dumpFunction(const Method* method);

    lua_State* m_state;
    HksWriter m_writer;
    void* m_data;
    HksBytecodeStrippingLevel m_strippingLevel;
    int m_endianness;
    int m_status;
    int m_pad24;
    void* m_prototypes;
    int m_prototypeCount;
    int m_pad34;
    BytecodeWriter* m_gcPrev;
    unsigned __int64 m_bytesWritten;
    unsigned __int64 unk48;
};

struct HksGlobal {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 unkB0;
    unsigned __int64 unkB8;
    unsigned __int64 unkC0;
    unsigned __int64 unkC8;
    unsigned __int64 unkD0;
    unsigned __int64 unkD8;
    unsigned __int64 unkE0;
    unsigned __int64 unkE8;
    unsigned __int64 unkF0;
    unsigned __int64 unkF8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    BytecodeWriter* m_bytecodeWriter;
};

struct cclosure {
    unsigned __int64 m_flags;
    void* m_next;
    Method* m_method;
};

} // namespace hks

struct HksObject {
    unsigned int t;
    unsigned int m_pad04;
    hks::cclosure* cClosure;
};

namespace hks {

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

} // namespace hks

struct lua_State {
    unsigned __int64 m_flags;
    void* m_nextChunk;
    hks::HksGlobal* m_global;
    unsigned __int64 m_callStack00;
    unsigned __int64 m_callStack08;
    unsigned __int64 m_callStack10;
    unsigned __int64 m_callStack18;
    unsigned __int64 m_callStack20;
    unsigned __int64 m_callStack28;
    hks::ApiStack m_apistack;
};

static __inline bool hksi_lua_isfunction_stack(lua_State* s, int index)
{
    const HksObject* o = s->m_apistack.top + index;
    return o >= s->m_apistack.base && ((o->t & 0xf) == TIFUNCTION || (o->t & 0xf) == TCFUNCTION);
}

static __inline bool hksi_lua_iscfunction_stack(lua_State* s, int index)
{
    const HksObject* o = s->m_apistack.top + index;
    return o >= s->m_apistack.base && (o->t & 0xf) == TCFUNCTION;
}

// src: PC_PDB_2019 0x141a042e0
int hksi_hks_dump(lua_State* s, int (*writer)(lua_State*, const void*, unsigned __int64, void*), void* data, HksBytecodeStrippingLevel strippingLevel)
{
    // Q14: initializing result = 1 before the branch keeps m_apistack.top in rax
    // across the function checks and reproduces the original register allocation.
    int result = 1;
    if (hksi_lua_isfunction_stack(s, -1) && !hksi_lua_iscfunction_stack(s, -1))
    {
        const hks::Method* method = s->m_apistack.top[-1].cClosure->m_method;
        hks::BytecodeWriter serializer(s, writer, data, strippingLevel, s->m_global->m_bytecodeWriter);
        s->m_global->m_bytecodeWriter = &serializer;
        result = serializer.dumpFunction(method);
        s->m_global->m_bytecodeWriter = hkbInternal_hks_BytecodeWriter_getGcPrev(&serializer);
    }
    return result;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_hks_dump

// @f4 0x141a043c0  Havok/script/vm/virtualmachine/vm-core.cpp:583
namespace ns_hkbInternal_hksi_hks_dumpstats {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_hks_dumpstats@hkbInternal@@YAXPEAUlua_State@1@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	struct HksCompilerSettings
	{
		enum BytecodeSharingFormat {};
		enum IntLiteralOptions {};
		int m_emitStructCode;
		const char** m_stripNames;
		int m_emitGlobalMemoization;
		int _m_isHksGlobalMemoTestingMode;
		hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
		hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
		void* m_debugMap;
	};
}
namespace hkbInternal { namespace hks {
	class ChunkList
	{
	public:
		hkbInternal::hks::ChunkHeader m_head;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights
	{
		int m_removeString;
		int m_finalizeUserdataNoMM;
		int m_finalizeUserdataGcMM;
		int m_cleanCoroutine;
		int m_removeWeak;
		int m_markObject;
		int m_traverseString;
		int m_traverseUserdata;
		int m_traverseCoroutine;
		int m_traverseWeakTable;
		int m_freeChunk;
		int m_sweepTraverse;
	};
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector
	{
	public:
		struct GreyStack;
		struct RemarkStack;
		struct ResumeStack;
		struct WeakStack;
		struct ResumeStack
		{
			hkbInternal::hks::ResumeData_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		struct GreyStack
		{
			hkbInternal::HksObject* m_storage;
			unsigned __int64 m_numEntries;
			unsigned __int64 m_numAllocated;
		};
		struct RemarkStack
		{
			hkbInternal::hks::HashTable** m_storage;
			unsigned __int64 m_numAllocated;
			unsigned __int64 m_numEntries;
		};
		struct WeakStack
		{
			hkbInternal::hks::WeakStack_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		int m_target;
		int m_stepsLeft;
		int m_stepLimit;
		hkbInternal::hks::HksGcWeights m_costs;
		int m_unit;
		_SETJMP_FLOAT128 (*m_jumpPoint)[16];
		hkbInternal::lua_State* m_mainState;
		hkbInternal::lua_State* m_finalizerState;
		hkbInternal::hks::MemoryManager* m_memory;
		int m_phase;
		hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;
		hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;
		hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;
		hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;
		int m_finalizing;
		hkbInternal::HksObject m_safeTableValue;
		hkbInternal::lua_State* m_startOfStateStackList;
		hkbInternal::lua_State* m_endOfStateStackList;
		hkbInternal::lua_State* m_currentState;
		hkbInternal::HksObject m_safeValue;
		void* m_compiler;
		void* m_bytecodeReader;
		void* m_bytecodeWriter;
		int m_pauseMultiplier;
		int m_stepMultiplier;
		bool m_stopped;
		void* m_gcPolicy;
		unsigned __int64 m_pauseTriggerMemoryUsage;
		int m_stepTriggerCountdown;
		unsigned int m_stringTableIndex;
		unsigned int m_stringTableSize;
		hkbInternal::hks::UserData* m_lastBlackUD;
		hkbInternal::hks::UserData* m_activeUD;
	};
}}
namespace hkbInternal { namespace hks {
	class MemoryManager
	{
	public:
		enum ChunkColor {};
		void* m_allocator;
		void* m_allocatorUd;
		hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;
		unsigned __int64 m_used;
		unsigned __int64 m_highwatermark;
		hkbInternal::hks::ChunkList m_allocationList;
		hkbInternal::hks::ChunkList m_sweepList;
		hkbInternal::hks::ChunkHeader* m_lastKeptChunk;
		hkbInternal::lua_State* m_state;
	};
}}
namespace hkbInternal { namespace hks {
	struct ProtoList
	{
		hkbInternal::hks::StructProto** m_protoList;
		unsigned short m_protoSize;
		unsigned short m_protoAllocSize;
	};
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData
	{
		struct Stats;
		struct Stats
		{
			unsigned __int64 hksTime;
			unsigned __int64 callbackTime;
			unsigned __int64 gcTime;
			unsigned __int64 cFinalizerTime;
			unsigned __int64 compilerTime;
			unsigned int hkssTimeSamples;
			unsigned int callbackTimeSamples;
			unsigned int gcTimeSamples;
			unsigned int compilerTimeSamples;
			unsigned int num_newuserdata;
			unsigned int num_tablerehash;
			unsigned int num_pushstring;
			unsigned int num_pushcfunction;
			unsigned int num_newtables;
		};
		__int64 stackDepth;
		__int64 callbackDepth;
		unsigned __int64 lastTimer;
		hkbInternal::hks::RuntimeProfileData::Stats frameStats;
		unsigned __int64 gcStartTime;
		unsigned __int64 finalizerStartTime;
		unsigned __int64 compilerStartTime;
		unsigned __int64 compilerStartGCTime;
		unsigned __int64 compilerStartGCFinalizerTime;
		unsigned __int64 compilerCallbackStartTime;
		__int64 compilerDepth;
		void* outFile;
		hkbInternal::lua_State* rootState;
	};
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache
	{
	public:
		hkbInternal::HksObject m_objects[41];
	};
}}
namespace hkbInternal { namespace hks {
	class StringTable
	{
	public:
		hkbInternal::hks::InternString** m_data;
		unsigned int m_count;
		unsigned int m_mask;
		hkbInternal::hks::StringPinner* m_pinnedStrings;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal
	{
		hkbInternal::hks::MemoryManager m_memory;
		hkbInternal::hks::GarbageCollector m_collector;
		hkbInternal::hks::StringTable m_stringTable;
		hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;
		unsigned int m_tableVersionInitializer;
		hkbInternal::HksObject m_registry;
		hkbInternal::hks::ProtoList m_protoList;
		hkbInternal::hks::HashTable* m_structProtoByName;
		hkbInternal::hks::ChunkList m_userDataList;
		hkbInternal::lua_State* m_root;
		hkbInternal::hks::StaticStringCache m_staticStringCache;
		hkbInternal::hks::DebugInstance* m_debugger;
		void* m_profiler;
		hkbInternal::hks::RuntimeProfileData m_runProfilerData;
		hkbInternal::HksCompilerSettings m_compilerSettings;
		void* m_panicFunction;
		hkbInternal::LuaPlus::LuaObject* m_luaplusObjectList;
		int m_heapAssertionFrequency;
		int m_heapAssertionCount;
		void* m_logFunction;
		hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;
	};
}}
namespace hkbInternal { namespace hks {
	struct HashTable : public hkbInternal::hks::ChunkHeader
	{
		class Node;
		unsigned int contiguousArraySize() const;
		hkbInternal::hks::Metatable* m_meta;
		unsigned int m_version;
		unsigned int m_mask;
		hkbInternal::hks::HashTable::Node* m_hashPart;
		hkbInternal::HksObject* m_arrayPart;
		unsigned int m_arraySize;
		hkbInternal::hks::HashTable::Node* m_freeNode;
		hkbInternal::hks::HashTable::Node* m_lastNode;
	};
}}
namespace hkbInternal {
	void hksi_hks_dumpstats(hkbInternal::lua_State * s);
}
namespace hkbInternal {
	char const * hksi_hks_getname(hkbInternal::lua_State * s);
}
// ref: Lua 5.1.5 (MIT), the base of Havok Script
namespace hkbInternal {
extern char str_HavokScriptVM_s[];
extern char str_Registry_Array_Size_d[];
extern char str_Globals_Hash_Size_d[];
extern char str_Intern_String_Table_d_allocated_d_used[];
extern char str_Max_memory_allocated_d_kilobytes[];
extern char str_empty_12[];
typedef void (*hksLogFn)(lua_State*, const char*, ...);
void hksi_hks_dumpstats(lua_State* s)
{
    hks::HksGlobal* g = s->m_global;
    hksLogFn log = (hksLogFn)g->m_logFunction;
    unsigned arraySize = g->m_registry.v.table->contiguousArraySize();
    unsigned globalSize = s->globals.v.table->m_mask + 1;
    unsigned stringSize = g->m_stringTable.m_mask + 1;
    unsigned scount = g->m_stringTable.m_count;
    unsigned __int64 hw = g->m_memory.m_highwatermark;
    log(s, str_HavokScriptVM_s, hksi_hks_getname(g->m_root));
    log(s, str_Registry_Array_Size_d, arraySize);
    log(s, str_Globals_Hash_Size_d, globalSize);
    log(s, str_Intern_String_Table_d_allocated_d_used, stringSize, scount);
    log(s, str_Max_memory_allocated_d_kilobytes, hw >> 10);
    log(s, str_empty_12);
}
}
}   // namespace ns_hkbInternal_hksi_hks_dumpstats

// @f4 0x141a044c0  Havok/script/vm/virtualmachine/vm-core.cpp:1058
int hkbInternal_hks_Compiler(void* pState, const void* pOptions, void* pReader, void* pReaderData, const char* pChunkName);

int hkbInternal_hksi_hks_load(void* pState, const void* pOptions, void* pReader, void* pReaderData, const char* pChunkName)
{
    return hkbInternal_hks_Compiler(pState, pOptions, pReader, pReaderData, pChunkName ? pChunkName : "?");
}

// @f4 0x141a044f0  Havok/script/vm/virtualmachine/vm-core.cpp:407
namespace ns_hkbInternal_hksi_hks_newstate {
typedef uint64_t vfunc_t(...);

namespace hkbInternal {
class HksStateSettings;
struct lua_State;
namespace hks {
enum AllocTypes {};
struct HashTable;
class MemoryManager;
class StaticStringCache;
class StringTable;
}
}
namespace hkbInternal { int hksi_lua_gc(hkbInternal::lua_State *, int, int); }
namespace hkbInternal { void hksi_hks_setname(hkbInternal::lua_State *, char const *); }
namespace hkbInternal { namespace hks { void * getMemoryNoHeader(hkbInternal::lua_State *, unsigned __int64, hkbInternal::hks::AllocTypes); }}
namespace hkbInternal { hkbInternal::lua_State * hksi_hks_newstate(hkbInternal::HksStateSettings const & settings); }
namespace hkbInternal {
namespace hks {
struct HashTable {
public:
    static hkbInternal::hks::HashTable * Create(hkbInternal::lua_State *, unsigned int, unsigned int);
};
class MemoryManager {
public:
    hkbInternal::lua_State * allocateMainState();
};
class StaticStringCache {
public:
    void initialize(hkbInternal::lua_State *);
};
class StringTable {
public:
    void init(hkbInternal::lua_State *, unsigned int);
};
}
}

extern uint8_t hkbInternal_gcDisabledPolicy;

void hkbInternal_hks_MemoryManager_init(uint8_t *, vfunc_t *, uint8_t *);

void hkbInternal_hks_GarbageCollector_initialize(uint8_t *, uint8_t *, int, int, vfunc_t *, int);

uint8_t hkbInternal_init_state_common(uint8_t *, uint8_t *);

struct Callbacks40 {
    uint64_t entries[5];
};

// src: PC_PDB_2019 0x141a044f0
hkbInternal::lua_State * hkbInternal::hksi_hks_newstate(hkbInternal::HksStateSettings const & settings)
{
    uint8_t * a1 = (uint8_t *)&settings;
    uint8_t *self;
    uint8_t *v1;
    uint8_t *v2;
    uint8_t *v3;

    self = (uint8_t *)(*(uint64_t (**)(uint64_t, uint64_t, uint64_t, uint64_t))(a1 + 8))(*(uint64_t *)(a1 + 0x10),0,0,0x5a8);
    memset(self,0,0x5a8);
    *(uint32_t *)(self + 0x590) = *(uint32_t *)(a1 + 0x70);
    *(uint64_t *)(self + 0x598) = *(uint64_t *)(a1 + 0x20);
    *(uint64_t *)(self + 0x580) = *(uint64_t *)(a1 + 0x18);
    *(Callbacks40 *)(self + 0x558) = *(Callbacks40 *)(a1 + 0x40);
    *(uint32_t *)(self + 0x1c0) = *(uint32_t *)(a1 + 0x80);
    *(uint32_t *)(self + 0x5a0) = *(uint32_t *)(a1 + 0x84);
    hkbInternal_hks_MemoryManager_init(self,*(vfunc_t **)(a1 + 8), *(uint8_t **)(a1 + 0x10));
    v1 = ((uint8_t *)(((hkbInternal::hks::MemoryManager *)(self))->allocateMainState()));
    memset(v1 + 0x10,0,0xd8);
    *(uint8_t **)(self + 0x200) = v1;
    *(uint8_t **)(v1 + 0x10) = self;
    *(uint32_t *)(v1 + 0xc0) = 2;
    *(uint32_t *)(self + 0x1c4) = 1;
    hkbInternal_hks_GarbageCollector_initialize((uint8_t *)(self + 0x58),v1,*(int *)a1,*(int *)(a1 + 4), (vfunc_t *)&hkbInternal_gcDisabledPolicy,*(int *)(a1 + 0x88));
    hkbInternal_init_state_common(v1,v1);
    ((hkbInternal::hks::StringTable *)((uint8_t *)(self + 0x1a8)))->init((hkbInternal::lua_State *)(v1), *(uint32_t *)(a1 + 0x38));
    v2 = ((uint8_t *)(hkbInternal::hks::HashTable::Create((hkbInternal::lua_State *)(v1), 0, *(uint32_t *)(a1 + 0x30))));
    *(uint8_t **)(*(int64_t *)(v1 + 0x10) + 0x1d0) = v2;
    *(uint32_t *)(*(int64_t *)(v1 + 0x10) + 0x1c8) = 5;
    v2 = ((uint8_t *)(hkbInternal::hks::HashTable::Create((hkbInternal::lua_State *)(v1), 0, 0x10)));
    *(uint8_t **)(*(int64_t *)(v1 + 0x10) + 0x1e8) = v2;
    v3 = ((uint8_t *)(hkbInternal::hks::getMemoryNoHeader((hkbInternal::lua_State *)(v1), 0x80, (hkbInternal::hks::AllocTypes)(0x13))));
    *(uint8_t **)(*(int64_t *)(v1 + 0x10) + 0x1d8) = v3;
    *(uint16_t *)(*(int64_t *)(v1 + 0x10) + 0x1e0) = 0;
    *(uint16_t *)(*(int64_t *)(v1 + 0x10) + 0x1e2) = 0x10;
    v2 = ((uint8_t *)(hkbInternal::hks::HashTable::Create((hkbInternal::lua_State *)(v1), 0, *(uint32_t *)(a1 + 0x34))));
    *(uint8_t **)(v1 + 0x78) = v2;
    *(uint32_t *)(v1 + 0x70) = 5;
    ((hkbInternal::hks::StaticStringCache *)((uint8_t *)(self + 0x208)))->initialize((hkbInternal::lua_State *)(v1));
    hkbInternal::hksi_hks_setname((hkbInternal::lua_State *)(v1), (char const *)(*(char **)(a1 + 0x28)));
    *(uint64_t *)(*(int64_t *)(v1 + 0x10) + 0x178) = *(uint64_t *)(a1 + 0x78);
    hkbInternal::hksi_lua_gc((hkbInternal::lua_State *)(v1), 1, 1);
    return (hkbInternal::lua_State *)(v1);
}
}   // namespace ns_hkbInternal_hksi_hks_newstate

// @f4 0x141a04730  Havok/script/vm/virtualmachine/vm-core.cpp:277
namespace ns_hkbInternal_hksi_hks_setname {
namespace hkbInternal {

struct HksObj {
    uint32_t t;
    void* v;
};

struct HksGC {
    uint8_t pad00[0x60];
    uint32_t mode;
};

struct HksGlobal {
    uint8_t pad00[0x58];
    HksGC gc;
    uint8_t padbc[0xec];
    uint8_t stringTable[1];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x90];
    void* name;
};

extern "C" {
void* __fastcall hkbInternal_hks_StringTable_internHashed(void* st, lua_State* s, const char* str, size_t len, uint32_t hash);
void __fastcall hkbInternal_hks_GarbageCollector_writeBarrier(HksGC* gc, lua_State* s, const HksObj* obj);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Interns a Lua state name string, assigns it, and notifies the GC write barrier if active.
// src: PC_PDB_2019 0x141a04730
void hksi_hks_setname(lua_State* s, const char* name) {
    size_t len = strlen(name);
    HksGlobal* g = s->m_global;
    void* istr = hkbInternal_hks_StringTable_internHashed(g->stringTable, s, name, len, stringHash_inline(name, len));
    s->name = istr;
    HksGC* gc = &s->m_global->gc;
    HksObj str;
    str.t = 4;
    str.v = istr;
    if (gc->mode == 1) {
        hkbInternal_hks_GarbageCollector_writeBarrier(gc, s, &str);
    }
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_hks_setname

// @f4 0x141a049f0  Havok/script/vm/virtualmachine/vm-core.cpp:301
namespace ns_hkbInternal_hksi_hks_getname {
namespace hkbInternal
{
	struct InternString
	{
		uint8_t unk00[0x14];
		char m_data[1];  // 14
	};

	struct lua_State
	{
		uint8_t unk00[0xA8];
		InternString* m_name;  // A8
	};

	const char* hksi_hks_getname(lua_State* s);

	// src: PC_PDB_2019 0x141a049f0
	const char* hksi_hks_getname(lua_State* s)
	{
		return s->m_name->m_data;
	}
}
}   // namespace ns_hkbInternal_hksi_hks_getname

// @f4 0x141a04a10  Havok/script/vm/virtualmachine/vm-core.cpp:1787
namespace ns_hkbInternal_hksi_hks_graphheap {
namespace hkbInternal {
struct lua_State;
namespace hks {
class HeapVisualizer {
public:
    HeapVisualizer(lua_State* s, const char* filename);
    virtual ~HeapVisualizer();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
}
void hksi_hks_graphheap(lua_State* s, const char* filename);
}

// src: PC_PDB_2019 0x141a04a10
void hkbInternal::hksi_hks_graphheap(lua_State* s, const char* filename) {
    hks::HeapVisualizer viz(s, filename);
}
}   // namespace ns_hkbInternal_hksi_hks_graphheap

// @f4 0x141a04a40  Havok/script/vm/virtualmachine/vm-core.cpp:1800
struct MemoryAllocationsByType
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();

    void* unk08_field;
    void* owner;
    void* buckets[0x17];
    void* buckets2[0x17];
};

extern void* hkbInternal_hks_MemoryAllocationsByType_vftable;
extern void* hkbInternal_hks_Visitor_vftable;

void hkbInternal_hks_Visitor_visit(MemoryAllocationsByType* self, void* owner);
void hkbInternal_hks_MemoryAllocationsByType_print(MemoryAllocationsByType* self, void* owner, void* visitor);
void hkbInternal_hks_Visitor_reset(MemoryAllocationsByType* self);

void hkbInternal_hksi_hks_memorystats(void* owner, void* visitor)
{
    MemoryAllocationsByType state;
    *(void**)&state = &hkbInternal_hks_MemoryAllocationsByType_vftable;
    state.unk08_field = 0;
    state.owner = owner;

    for (int i = 0; i < 0x17; ++i)
    {
        state.buckets[i] = 0;
        state.buckets2[i] = 0;
    }

    hkbInternal_hks_Visitor_visit(&state, owner);
    hkbInternal_hks_MemoryAllocationsByType_print(&state, owner, visitor);
    *(void**)&state = &hkbInternal_hks_Visitor_vftable;
    hkbInternal_hks_Visitor_reset(&state);
}

// @f4 0x141a04ad0  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:61
namespace ns_hkbInternal_hksi_lua_gethook {
struct lua_State;

struct lua_State
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* hkbInternal_hksi_lua_gethook(lua_State* s)
{
    return s->mc8;
}
}   // namespace ns_hkbInternal_hksi_lua_gethook

// @f4 0x141a04ae0  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:76
namespace ns_hkbInternal_hksi_lua_gethookcount {
struct lua_State
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned int unkd0;
    int value;
};
int hkbInternal_hksi_lua_gethookcount(const lua_State* s)
{
    return s->value;
}
}   // namespace ns_hkbInternal_hksi_lua_gethookcount

// @f4 0x141a04af0  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:91
namespace ns_hkbInternal_hksi_lua_gethookmask {
struct lua_State
{
    unsigned __int64 m_flags;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 pending;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    int value;
};
int hkbInternal_hksi_lua_gethookmask(const lua_State* s)
{
    return s->value;
}
}   // namespace ns_hkbInternal_hksi_lua_gethookmask

// @f4 0x141a04b00  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:106
namespace ns_hkbInternal_hksi_lua_sethook {
struct lua_State;

struct lua_State
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
    int md0; // +0xd0
    int md4; // +0xd4
    int md8; // +0xd8
    uint8_t paddc[0x4];
    void* me0; // +0xe0
};


int hkbInternal_hksi_lua_sethook(lua_State* s, void* f, int mask, int count)
{
    s->md4 = count;
    s->me0 = 0;
    if (f != 0)
    {
        if (mask != 0)
        {
            s->md8 = 0;
            s->mc8 = f;
            s->md0 = mask;
            return 1;
        }
    }
    s->mc8 = 0;
    s->md0 = 0;
    return 1;
}
}   // namespace ns_hkbInternal_hksi_lua_sethook

// @f4 0x141a04b50  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:752
namespace ns_hkbInternal_hksi_lua_getinfo {
namespace hkbInternal {

struct HksObject {
    uint64_t t;
    uint64_t v;
};

struct CallStackStub {
    uint8_t unk00[0x30];
};

struct ApiStackStub {
    HksObject* top;
    HksObject* base;
    uint8_t unk10[0x10];
};

struct lua_State {
    uint8_t unk00[0x18];
    CallStackStub m_callStack;
    ApiStackStub m_apistack;
    uint8_t unk68[0xe8 - 0x68];
};

struct lua_Debug {
    int event;
    const char* name;
    const char* namewhat;
    const char* what;
    const char* source;
    int currentline;
    int nups;
    int nparams;
    int ishksfunc;
    int linedefined;
    int lastlinedefined;
    char short_src[512];
    int callstack_level;
    int is_tail_call;
};

void hkss_stringCopy(char* dst, size_t size, const char* src);
int lua_getinfo_cfunction(lua_State* s, uint64_t value, lua_Debug* ar, const char* what);
int lua_getinfo_ifunction(lua_State* s, uint64_t value, lua_Debug* ar, const char* what);

namespace hks {
struct lua_State;
struct HksObject;
HksObject* getFunction(void* callStack, lua_State* s, int level);
}

extern "C" {
extern const char str_empty[];
extern const char str_tail[];
extern const char str_tail_call[];
extern const char str_tail_call_2[];
}

// src: PC_PDB_2019 0x141a04b50
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar)
{
    HksObject func;
    if (*what == '>') {
        if (static_cast<int>(s->m_apistack.top - s->m_apistack.base) < 1) {
            return 0;
        }
        HksObject* top = s->m_apistack.top - 1;
        func = *top;
        what++;
        s->m_apistack.top = top;
        ar->is_tail_call = 0;
        ar->callstack_level = -1;
    } else {
        if (ar->is_tail_call != 0) {
            ar->what = str_tail;
            ar->source = str_tail_call;
            hkss_stringCopy(ar->short_src, 512, str_tail_call_2);
            ar->namewhat = str_empty;
            ar->name = str_empty;
            int pushLines = 0;
            int pushFunc = 0;
            for (; *what; what++) {
                if (*what == 'f') {
                    pushFunc = 1;
                } else if (*what == 'L') {
                    pushLines = 1;
                }
            }
            if (pushFunc) {
                HksObject* top = s->m_apistack.top;
                HksObject* next = top + 1;
                *(uint32_t*)top = 0;
                s->m_apistack.top = next;
            }
            if (pushLines) {
                HksObject* top = s->m_apistack.top;
                HksObject* next = top + 1;
                *(uint32_t*)top = 0;
                s->m_apistack.top = next;
            }
            return 1;
        }
        func = *reinterpret_cast<HksObject*>(hks::getFunction(&s->m_callStack, reinterpret_cast<hks::lua_State*>(s), ar->callstack_level));
    }

    switch (static_cast<uint32_t>(func.t) & 0xf) {
    case 9:
        return lua_getinfo_ifunction(s, func.v, ar, what);
    case 10:
        return lua_getinfo_cfunction(s, func.v, ar, what);
    }
    return 0;
}

}
}   // namespace ns_hkbInternal_hksi_lua_getinfo

// @f4 0x141a04ce0  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:825
namespace ns_hkbInternal_hksi_lua_getlocal {
namespace hkbInternal
{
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

    struct lua_State;

    namespace hks
    {
        struct HksGlobal;

        struct ChunkHeader
        {
            ChunkHeader* m_next;
            size_t m_flags;
        };

        class CallStack
        {
        public:
            HksObject* getBase(lua_State* s, int level) const;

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
    }

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    struct lua_Debug
    {
        int event;
        const char* name;
        const char* namewhat;
        const char* what;
        const char* source;
        int currentline;
        int nups;
        int nparams;
        int ishksfunc;
        int linedefined;
        int lastlinedefined;
        char short_src[512];
        int callstack_level;
        int is_tail_call;
    };

    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    // getlocal (file-static in hks, so it has no symbol)
    const char* getlocal(lua_State* s, lua_Debug* ar, int n);

    // Pushes local n of the activation described by ar; returns its name (null if there is none).
    // src: PC_PDB_2019 0x141a04ce0
    const char* hksi_lua_getlocal(lua_State* s, lua_Debug* ar, int n)
    {
        const char* name = getlocal(s, ar, n);
        if (name)
        {
            hks_pushobject(s, *(s->m_callStack.getBase(s, ar->callstack_level) + (n - 1)));
        }
        return name;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_getlocal

// @f4 0x141a04d70  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:849
namespace ns_hkbInternal_hksi_lua_getstack {
// src: PC_PDB_2019 0x141a04d70
namespace hkbInternal {

struct lua_State;

struct lua_Debug {
	int event;
	const char* name;
	const char* namewhat;
	const char* what;
	const char* source;
	int currentline;
	int nups;
	int nparams;
	int ishksfunc;
	int linedefined;
	int lastlinedefined;
	char short_src[512];
	int callstack_level;
	int is_tail_call;
};

namespace hks {
struct CallStack {
	__int64 m_begin;
	__int64 m_pad;
	__int64 m_end;
	int getTailCallDepth(int) const;
};
}

struct lua_State {
	char pad0[16];
	void* m_global;
	hks::CallStack m_callStack;
	char pad1[0x100];
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar)
{
	ar->currentline = -1;
	ar->linedefined = -1;
	ar->lastlinedefined = -1;
	ar->namewhat = "";
	ar->name = 0;
	ar->what = 0;
	ar->source = 0;
	ar->nups = 0;
	ar->nparams = 0;
	ar->short_src[0] = 0;
	ar->callstack_level = -1;
	ar->is_tail_call = -1;

	if (level < 0)
		return 0;

	int n = (int)((s->m_callStack.m_end - s->m_callStack.m_begin) / 24);

	for (int i = n; i >= 0; --i) {
		int d = s->m_callStack.getTailCallDepth(i) + 1;
		if (level < d) {
			ar->callstack_level = i;
			ar->is_tail_call = (level > 0);
			return 1;
		}
		level -= d;
	}
	return 0;
}

}
}   // namespace ns_hkbInternal_hksi_lua_getstack

// @f4 0x141a04e70  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:903
namespace ns_hkbInternal_hksi_lua_getupvalue {
// src: PC_PDB_2019 0x141a04e70

struct TValue {
    int tt;
    int pad;
    uint64_t value;
};

struct TString {
    uint8_t unk00[0x14];
    char str[1];         // +0x14
};

struct UpVal {
    uint64_t unk00[4];
    TValue* v;           // +0x20
};

struct UpValNames {
    uint64_t unk00[3];
    int count;           // +0x18
    int pad1c;
    TString** names;     // +0x20
};

struct Proto {
    uint64_t unk00[2];
    uint16_t nups;       // +0x10
    uint16_t unk12[3];
    uint64_t unk18[6];
    UpValNames* upvalues; // +0x48
};

struct CClosure {
    uint64_t unk00[3];
    uint64_t env;        // +0x18
    int16_t nupvalues;   // +0x20
    int16_t unk22[3];
    uint64_t unk28;
    TValue upvalue[1];   // +0x30
};

struct LClosure {
    uint64_t unk00[2];
    Proto* p;            // +0x10
    uint64_t unk18[4];
    UpVal* upvals[1];    // +0x38
};

struct global_State {
    uint64_t unk00[57];
    TValue l_registry;   // +0x1c8
};

struct lua_State {
    uint64_t unk00[2];
    global_State* l_G;   // +0x10
    uint64_t unk18[6];
    TValue* top;         // +0x48
    TValue* base;        // +0x50
    uint64_t unk58[3];
    TValue l_gt;         // +0x70
    TValue env;          // +0x80
};

const char* hkbInternal_hksi_lua_getupvalue(lua_State* s, int funcindex, int n) {
    TValue* o;
    if (funcindex > -10000) {
        if (funcindex > 0) {
            o = s->base + funcindex - 1;
        } else {
            o = s->top + funcindex;
        }
    } else if (funcindex == -10000) {
        o = &s->l_G->l_registry;
    } else if (funcindex == -10002) {
        o = &s->l_gt;
    } else if (funcindex == -10001) {
        CClosure* func = reinterpret_cast<CClosure*>(s->base[-1].value);
        uint64_t env = func->env;
        o = &s->env;
        o->tt = 5;
        s->env.value = env;
    } else {
        CClosure* func = reinterpret_cast<CClosure*>(s->base[-1].value);
        o = &func->upvalue[(-10002 - funcindex) - 1];
    }

    int t = o->tt & 0xf;
    if (t == 10) {
        CClosure* c = reinterpret_cast<CClosure*>(o->value);
        if (n <= 0 || n > c->nupvalues) {
            return 0;
        }
        TValue* top = s->top;
        *top = c->upvalue[n - 1];
        s->top = top + 1;
        return "";
    }
    if (t == 9) {
        LClosure* lcl = reinterpret_cast<LClosure*>(o->value);
        Proto* p = lcl->p;
        if (n <= 0 || n > p->nups) {
            return 0;
        }
        TValue* top = s->top;
        *top = *lcl->upvals[n - 1]->v;
        s->top = top + 1;
        if (p->upvalues && p->upvalues->count) {
            return p->upvalues->names[n - 1]->str;
        }
        return "(*stripped)";
    }
    return 0;
}
}   // namespace ns_hkbInternal_hksi_lua_getupvalue

// @f4 0x141a04fd0  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:967
namespace ns_hkbInternal_hksi_lua_setlocal {
namespace hkbInternal {

struct HksObject
{
    unsigned int t;         // 0x00
    union
    {
        void* ptr;
        double n;
    } v;                    // 0x08
};

struct lua_State;
struct lua_Debug
{
    char pad00[0x240];
    int callstack_level;    // 0x240
};

namespace hks {

struct ChunkHeader { char pad[16]; };

struct ApiStack
{
    HksObject* m_top;       // 0x00
    HksObject* m_base;      // 0x08
    char pad10[0x20 - 0x10];
};

struct CallStack
{
    HksObject* getBase(lua_State* s, int level) const;
    char pad[0x30];
};

}

struct lua_State : public hks::ChunkHeader
{
    char pad10[8];
    hks::CallStack m_callStack;     // 0x18
    hks::ApiStack m_apistack;       // 0x48
};

const char* getlocal(lua_State* s, lua_Debug* ar, int n);

// src: PC_PDB_2019 0x141a04fd0
const char* hksi_lua_setlocal(lua_State* s, lua_Debug* ar, int n)
{
    HksObject* top = s->m_apistack.m_top;
    if ((int)(top - s->m_apistack.m_base) < 1)
        return 0;
    const char* name = getlocal(s, ar, n);
    if (name)
    {
        HksObject value = *(top - 1);
        s->m_apistack.m_top = top - 1;
        HksObject* base = s->m_callStack.getBase(s, ar->callstack_level);
        base[n - 1] = value;
    }
    return name;
}

}
}   // namespace ns_hkbInternal_hksi_lua_setlocal

// @f4 0x141a05080  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:996
namespace ns_hkbInternal_hksi_lua_setupvalue {
// src: PC_PDB_2019 0x141a05080

extern const char str_empty[];
extern const char str_stripped[];

namespace hkbInternal {

struct HksObject {
    uint32_t type;
    uint32_t pad;
    void* value;
};
namespace hks {
class GenericChunkHeader;
struct GarbageCollector {
    void writeBarrier(const GenericChunkHeader* chunk, const HksObject* obj);
    int state() const { return *(const int*)(this + 0x60); }
};
}
using hks::GarbageCollector;
using hks::GenericChunkHeader;

struct HksGlobal {
    char pad0[0x1c8];
    HksObject registry;
};

struct HksUpValue {
    char pad[0x20];
    HksObject* v;
};

struct NameTable {
    char pad0[0x18];
    int count;
    int pad1;
    char** names;
};

struct HksProto {
    char pad0[0x10];
    unsigned short numUpvalues;
    char pad1[0x48 - 0x12];
    NameTable* upvalueNames;
};

struct HksCClosure {
    char pad0[0x18];
    void* env;
    short numUpvalues;
    char pad1[0x30 - 0x22];
    HksObject upvalues[1];
};

struct HksLClosure {
    char pad0[0x10];
    HksProto* proto;
    void* env;
    char pad1[0x38 - 0x20];
    HksUpValue* upvalues[1];
};

struct lua_State {
    char pad0[0x10];
    HksGlobal* m_global;
    char pad1[0x48 - 0x18];
    HksObject* top;
    HksObject* base;
    char pad2[0x70 - 0x58];
    HksObject globals;
    HksObject cEnv;
};

static __forceinline HksObject* index2adr(lua_State* L, int funcindex)
{
    HksObject* obj;
    if (funcindex > -10000) {
        if (funcindex > 0) {
            obj = L->base - 1 + funcindex;
        } else {
            obj = L->top + funcindex;
        }
    } else if (funcindex == -10000) {
        obj = &L->m_global->registry;
    } else if (funcindex == -10002) {
        obj = &L->globals;
    } else if (funcindex == -10001) {
        HksCClosure* func = (HksCClosure*)L->base[-1].value;
        L->cEnv.value = func->env;
        L->cEnv.type = 5;
        obj = &L->cEnv;
    } else {
        int k = -10003 - funcindex;
        obj = ((HksCClosure*)L->base[-1].value)->upvalues + k;
    }
    return obj;
}

const char* hksi_lua_setupvalue(lua_State* s, int funcindex, int n)
{
    HksObject* obj = index2adr(s, funcindex);

    unsigned int type = obj->type & 0xf;
    if (type == 10) {
        HksCClosure* cl = (HksCClosure*)obj->value;
        if (n > 0 && n <= cl->numUpvalues) {
            HksObject* top = s->top - 1;
            cl->upvalues[n - 1] = *top;
            GarbageCollector* gc = (GarbageCollector*)((char*)s->m_global + 0x58);
            if (gc->state() == 1) {
                gc->writeBarrier((const GenericChunkHeader*)cl, top);
            }
            s->top = top;
            return str_empty;
        }
        return 0;
    }
    if (type == 9) {
        HksLClosure* cl = (HksLClosure*)obj->value;
        HksProto* proto = cl->proto;
        if (n > 0 && n <= proto->numUpvalues) {
            HksUpValue* uv = cl->upvalues[n - 1];
            HksObject value = s->top[-1];
            s->top--;
            *uv->v = value;
            GarbageCollector* gc = (GarbageCollector*)((char*)s->m_global + 0x58);
            if (gc->state() == 1) {
                gc->writeBarrier((const GenericChunkHeader*)uv, uv->v);
            }
            NameTable* names = proto->upvalueNames;
            if (names && names->count) {
                return names->names[n - 1] + 0x14;
            }
            return str_stripped;
        }
    }
    return 0;
}

}
}   // namespace ns_hkbInternal_hksi_lua_setupvalue

// @f4 0x141a05240  Havok/script/vm/virtualmachine/vm-core.cpp:1437
namespace ns_hkbInternal_hksi_hks_error {
struct lua_State {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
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
    uint64_t unk88;
    void* unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint32_t unkC0;
    int32_t unkC4;
};

struct Inner {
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    void (*unk580)(lua_State*);
};

void hkbInternal_hks_GarbageCollector_clearTableValue(void* target);
void hkbInternal_hksDefaultPanic(lua_State* context);

void hkbInternal_hksi_hks_error(lua_State* s, int errorCode)
{
    void* jmpBuf = s->unk90;
    Inner* inner = (Inner*)s->unk10;
    hkbInternal_hks_GarbageCollector_clearTableValue((char*)inner + 0x58);
    s->unkC4 = -500;
    if (jmpBuf != 0)
    {
        longjmp(*(jmp_buf*)jmpBuf, errorCode);
    }
    Inner* inner2 = (Inner*)s->unk10;
    void (*callback)(lua_State*) = inner2->unk580;
    if (callback != 0)
        callback(s);
    hkbInternal_hksDefaultPanic(s);
}
}   // namespace ns_hkbInternal_hksi_hks_error

// @f4 0x141a052c0  Havok/script/vm/virtualmachine/vm-core.cpp:1130
namespace ns_hkbInternal_hksi_hks_pushcclosure {
namespace hkbInternal
{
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

    struct lua_State;

    namespace hks
    {
        enum
        {
            TUSERDATA = 7,
            TCFUNCTION = 10
        };

        class CallStack
        {
        public:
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

        struct UserData
        {
            static UserData* Create(lua_State* s, size_t size);

            size_t m_hash;
            UserData* m_next;
            void* m_meta;
            size_t m_size;
        };

        struct cclosure
        {
            static cclosure* Create(lua_State* s, int (*function)(lua_State*), int numUpvalues, int isHksFunc, int treatClosureAsFunc);
        };

        struct HksGlobal
        {
            void* unk000;
            void* unk008;
            void* unk010;
            void* unk018;
            void* unk020;
            void* unk028;
            void* unk030;
            void* unk038;
            void* unk040;
            void* unk048;
            void* unk050;
            void* unk058;
            void* unk060;
            void* unk068;
            void* unk070;
            void* unk078;
            void* unk080;
            void* unk088;
            void* unk090;
            void* unk098;
            void* unk0a0;
            void* unk0a8;
            void* unk0b0;
            void* unk0b8;
            void* unk0c0;
            void* unk0c8;
            void* unk0d0;
            void* unk0d8;
            void* unk0e0;
            void* unk0e8;
            void* unk0f0;
            void* unk0f8;
            void* unk100;
            void* unk108;
            void* unk110;
            void* unk118;
            void* unk120;
            void* unk128;
            void* unk130;
            void* unk138;
            void* unk140;
            void* unk148;
            void* unk150;
            void* unk158;
            void* unk160;
            void* unk168;
            void* unk170;
            void* unk178;
            void* unk180;
            void* unk188;
            void* unk190;

            UserData* m_userDataList;
        };
    }

    struct lua_State
    {
        void* m_next;
        void* m_flags;
        hks::HksGlobal* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    void hksi_hks_setfname(lua_State* s, const char* name);

    // Pushes a C closure over the top n values (popping them), optionally naming it.
    // src: PC_PDB_2019 0x141a052c0
    void hksi_hks_pushcclosure(lua_State* s, int (*fn)(lua_State*), int n, const char* name, int isHksFunc, int treatClosureAsFunc)
    {
        HksObject o;
        o.t = hks::TCFUNCTION;
        o.v.ptr = hks::cclosure::Create(s, fn, n, isHksFunc, treatClosureAsFunc);
        s->m_apistack.top -= n;
        hks_pushobject(s, o);
        if (name)
        {
            hksi_hks_setfname(s, name);
        }
    }
}
}   // namespace ns_hkbInternal_hksi_hks_pushcclosure

// @f4 0x141a05350  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:1218
namespace ns_hkbInternal_hksi_hks_setfname {
namespace hkbInternal {

enum HksObjectType
{
    TANY = -2,
    TNONE = -1,
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12
};

struct lua_State;
struct HksObject;

namespace hks {

class GenericChunkHeader
{
public:
    uint64_t m_flags;
};

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

class InternString;
class StructInst;
class UpValue;
struct HashTable;
struct UserData;

class GarbageCollector
{
public:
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
    int m_phase;

    void writeBarrier(const GenericChunkHeader* parent, const HksObject* child);
};

struct HksGlobal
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
    GarbageCollector m_gc;
};

struct Method
{
    void setName(GarbageCollector& gc, const HksObject& name);
};

struct cclosure : ChunkHeader
{
    void* m_function;
    HashTable* m_env;
    int m_numUpvalues;
    int unk24;
    InternString* m_name;
};

struct HksClosure : ChunkHeader
{
    Method* m_method;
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

} // namespace hks

union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

// src: PC_PDB_2019 0x141a05350
void hksi_hks_setfname(lua_State* s, const char* name)
{
    if (name == 0)
    {
        HksObject* top = s->m_apistack.top;
        top->t = TNIL;
        s->m_apistack.top = top + 1;
    }
    else
    {
        hksi_lua_pushlstring(s, name, strlen(name));
    }

    // Q14: __restrict on the cached stack-top pointer lets the scheduler interleave
    // the stack reads from top with the stores into local str while keeping fun's
    // type word at [rsp+0x30] when top[-2].t is checked directly (inlined iscfunction).
    HksObject* __restrict top = s->m_apistack.top;
    HksObject str = top[-1];
    HksObject fun = top[-2];

    if (top - 2 >= s->m_apistack.base && ((top[-2].t & 0xf) == TCFUNCTION))
    {
        fun.v.cClosure->m_name = str.v.str;
        hks::GarbageCollector& gc = s->m_global->m_gc;
        if (gc.m_phase == 1)
        {
            gc.writeBarrier(fun.v.cClosure, &str);
        }
    }
    else
    {
        fun.v.closure->m_method->setName(s->m_global->m_gc, str);
    }

    s->m_apistack.top -= 1;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_hks_setfname

// @f4 0x141a05410  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:39
namespace ns_hkbInternal_hksi_hks_debugprint {
namespace hkbInternal
{
    struct HksObject
    {
        int t;
        int pad;
        void* v;
    };

    struct ApiStack
    {
        HksObject* top;
        HksObject* base;
    };

    struct lua_State
    {
        char pad[0x48];
        ApiStack m_apistack;
    };

    inline int ApiStackGetTop(lua_State* s)
    {
        return (int)(s->m_apistack.top - s->m_apistack.base);
    }

    inline void ApiStackSetTop(lua_State* s, int idx)
    {
        HksObject* top = s->m_apistack.top;
        if (idx >= 0)
        {
            HksObject* newTop = s->m_apistack.base + idx;
            for (; top < newTop; ++top)
                top->t = 0;
            s->m_apistack.top = newTop;
        }
        else
        {
            s->m_apistack.top = top + (idx + 1);
        }
    }

    // src: PC_PDB_2019 0x141a05410
    int hksi_hks_debugprint(lua_State* s, int num)
    {
        ApiStackSetTop(s, ApiStackGetTop(s) - num);
        return 0;
    }
}
}   // namespace ns_hkbInternal_hksi_hks_debugprint

// @f4 0x141a05470  Havok/script/vm/virtualmachine/vm-core.cpp:1813
namespace ns_hkbInternal_hksi_hks_debugbreakpoint {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

// The debug breakpoint handler is stubbed out.
// src: PC_PDB_2019 0x141a05470
int hksi_hks_debugbreakpoint(lua_State* s, const char* message)
{
    return 0;
}

}
}   // namespace ns_hkbInternal_hksi_hks_debugbreakpoint

// @f4 0x141a05480  Havok/script/vm/virtualmachine/vm-core.cpp:1839
namespace ns_hkbInternal_hksi_hks_setgcweights {
struct lua_State;
struct HksGlobal;

struct lua_State
{
    uint8_t pad0[0x10];
    HksGlobal* m10; // +0x10
};

struct HksGlobal
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void hkbInternal_hks_GarbageCollector_setWeights(void*);

void hkbInternal_hksi_hks_setgcweights(lua_State* s)
{
    hkbInternal_hks_GarbageCollector_setWeights(&s->m10->m58);
}
}   // namespace ns_hkbInternal_hksi_hks_setgcweights

// @f4 0x141a054a0  Havok/script/vm/virtualmachine/vm-core.cpp:1851
namespace ns_hkbInternal_hksi_hks_getgcweights {
struct lua_State;
struct HksGlobal;

struct lua_State
{
    uint8_t pad0[0x10];
    HksGlobal* m10; // +0x10
};

struct HksGlobal
{
    uint8_t pad0[0x64];
    unsigned char m64; // +0x64
};


void* hkbInternal_hksi_hks_getgcweights(lua_State* s)
{
    return &s->m10->m64;
}
}   // namespace ns_hkbInternal_hksi_hks_getgcweights

// @f4 0x141a054b0  Havok/script/vm/virtualmachine/vm-core_struct.cpp:55
namespace ns_hkbInternal_hksi_hks_structname {
namespace hkbInternal {
namespace hks {
struct HksString { uint8_t hdr[0x14]; char m_data[1]; };
struct StructMeta { uint8_t pad[0x18]; HksString* m_name; };
struct StructInst { uint8_t pad[0x18]; StructMeta* m_meta; };
struct HksObject {
    uint32_t t;
    uint32_t pad;
    StructInst* m_struct;
};
}
struct lua_State {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    hks::HksObject* m_top;    // 48
    hks::HksObject* m_base;   // 50
};
enum { LUA_TSTRUCT = 12 };
int hksi_lua_type(lua_State* s, int index);
int hksi_luaL_error(lua_State* s, const char* fmt, ...);
const char* hksi_hks_structname(lua_State* s, int index);
inline hks::HksObject* index2adr(lua_State* s, int index) {
    return (index > 0) ? s->m_base + index - 1 : s->m_top + index;
}
}

// src: PC_PDB_2019 0x141a054b0
const char* hkbInternal::hksi_hks_structname(lua_State* s, int index) {
    if (hksi_lua_type(s, index) != LUA_TSTRUCT)
        hksi_luaL_error(s, "Object at index %i isn't a structure", index);
    return index2adr(s, index)->m_struct->m_meta->m_name->m_data;
}
}   // namespace ns_hkbInternal_hksi_hks_structname

// @f4 0x141a05530  Havok/script/vm/virtualmachine/vm-core_struct.cpp:114
namespace ns_hkbInternal_hksi_hks_structid {
// Havok Script's Lua state and the types the index lookup reaches. Only the members this function uses are
// described, at the offsets it reaches them.
namespace hkbInternal
{
	struct HksObject
	{
		int m_type;          // 0x00: the low four bits hold the type, the rest are flags
		void* m_value;       // 0x08
	};

	struct lua_State;

	namespace hks
	{
		class InternString;
		class StructProto;

		struct ChunkHeader
		{
			ChunkHeader* m_next;     // 0x00
			ChunkHeader* m_prev;     // 0x08
		};

		// The api stack grows towards lower addresses: base is its highest slot, top the slot of index 1.
		struct ApiStack
		{
			HksObject* base;         // 0x00
			HksObject* top;          // 0x08
		};

		// A Lua closure as it sits on the stack: its environment and the start of its upvalue block.
		struct HksClosure
		{
			char m_unknown[0x18];    // 0x00: the closure's own state, not read here
			void* m_env;             // 0x18
			char m_unknown2[0x10];   // 0x20
			HksObject m_upvalues[1]; // 0x30
		};

		// The global state a lua_State points at; the registry sits deep inside it.
		struct HksGlobal
		{
			char m_unknown[0x1c8];   // 0x000: the global tables and the string internals
			HksObject m_registry;    // 0x1c8
		};

		class StructProto
		{
		public:
			char m_unknown[0x14];    // 0x00
			unsigned short m_id;     // 0x14
		};

		// The string intern a struct environment is bound to, with its prototype.
		class InternString
		{
		public:
			char m_unknown[0x18];    // 0x00
			const StructProto* m_proto; // 0x18
		};

		namespace StructUtil
		{
			const StructProto* findProto(lua_State* s, InternString* name);
		}
	}

	struct lua_State : public hks::ChunkHeader
	{
		hks::HksGlobal* m_global;    // 0x10
		char m_callStack[0x30];      // 0x18: the call stack, not touched here
		hks::ApiStack m_apistack;    // 0x48
		char m_apiRest[0x10];        // 0x58: the rest of the api stack record
		void* pending;               // 0x68
		HksObject globals;           // 0x70
		HksObject m_cEnv;            // 0x80
	};

	enum HksObjectType
	{
		TV_NIL = 0,
		TV_BOOLEAN,
		TV_NUMBER,
		TV_STRING,
		TV_STRUCT,
		TV_FUNCTION,
		TV_CFUNCTION,
		TV_LIGHTUSERDATA,
		TV_USERDATA,
		TV_VECTOR,
		TV_SLOT,
		TV_TABLE,
		TV_ENV
	};

	enum LuaPseudoIndex
	{
		LUA_REGISTRYINDEX = -10000,
		LUA_ENVIRONINDEX = -10001,
		LUA_GLOBALSINDEX = -10002
	};

	// src: PC_PDB_2019 0x141a05530
	int hksi_hks_structid(lua_State* s, int index)
	{
		HksObject* o;

		if (index > LUA_REGISTRYINDEX)
		{
			if (index > 0)
			{
				HksObject* candidate = s->m_apistack.top + index - 1;
				if (candidate < s->m_apistack.base)
					o = candidate;
				else
					return 0;
			}
			else if (index < 0)
			{
				HksObject* candidate = s->m_apistack.base + index;
				if (candidate >= s->m_apistack.top)
					o = candidate;
				else
					return 0;
			}
			else
			{
				return 0;
			}
		}
		else if (index == LUA_REGISTRYINDEX)
		{
			o = &s->m_global->m_registry;
		}
		else if (index == LUA_GLOBALSINDEX)
		{
			o = &s->globals;
		}
		else if (index == LUA_ENVIRONINDEX)
		{
			hks::HksClosure* cl = (hks::HksClosure*)(s->m_apistack.top - 1)->m_value;
			s->m_cEnv.m_value = cl->m_env;
			o = &s->m_cEnv;
			s->m_cEnv.m_type = TV_FUNCTION;
		}
		else
		{
			hks::HksClosure* cl = (hks::HksClosure*)(s->m_apistack.top - 1)->m_value;
			o = &cl->m_upvalues[LUA_GLOBALSINDEX - index - 1];
		}

		int type = o->m_type & 0xF;

		if (type == TV_STRUCT)
		{
			const hks::StructProto* proto = hks::StructUtil::findProto(s, (hks::InternString*)o->m_value);
			if (proto == 0)
				return 0;
			return proto->m_id;
		}

		if (type == TV_ENV)
		{
			const hks::InternString* env = (const hks::InternString*)o->m_value;
			return env->m_proto->m_id;
		}

		return 0;
	}
}
}   // namespace ns_hkbInternal_hksi_hks_structid

// @f4 0x141a05630  Havok/script/vm/virtualmachine/vm-core_struct.cpp:75
namespace ns_hkbInternal_hksi_hks_newstruct {
namespace hkbInternal {

struct HksGlobal {
    uint8_t pad00[0x1a8];
    uint8_t stringTable[1];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
};

extern "C" {
extern const char string_6[];
extern const char string_7[];
void* __fastcall hkbInternal_hks_StructUtil_findProtoSafe(lua_State* s, int id);
void __fastcall hkbInternal_hksi_lua_pushlstring(lua_State* s, const char* msg, uint32_t len);
void* __fastcall hkbInternal_hks_StringTable_internHashed(void* st, lua_State* s, const char* str, size_t len, uint32_t hash);
void* __fastcall hkbInternal_hks_StructUtil_findProto_InternString(lua_State* s, void* istr);
void __fastcall hkbInternal_hksi_lua_pushfstring(lua_State* s, const char* fmt, const char* name);
void __fastcall hkbInternal_hksi_lua_error(lua_State* s);
void* __fastcall hkbInternal_hksi_hks_createstruct(lua_State* s, void* proto);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Resolves a Havok script struct prototype by ID or name and creates a new struct instance.
// src: PC_PDB_2019 0x141a05630
void* hksi_hks_newstruct(lua_State* s, const char* __restrict protoName, int structId) {
    void* proto;
    if (structId > 0) {
        proto = hkbInternal_hks_StructUtil_findProtoSafe(s, structId);
        if (!proto) {
            hkbInternal_hksi_lua_pushlstring(s, string_6, 0x1e);
            hkbInternal_hksi_lua_error(s);
        }
    } else {
        size_t len = strlen(protoName);
        HksGlobal* g = s->m_global;
        void* istr = hkbInternal_hks_StringTable_internHashed(g->stringTable, s, protoName, len, stringHash_inline(protoName, len));
        proto = hkbInternal_hks_StructUtil_findProto_InternString(s, istr);
        if (!proto) {
            hkbInternal_hksi_lua_pushfstring(s, string_7, protoName);
            hkbInternal_hksi_lua_error(s);
        }
    }
    return hkbInternal_hksi_hks_createstruct(s, proto);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_hks_newstruct

// @f4 0x141a05920  Havok/script/vm/virtualmachine/vm-aux.cpp:1523
namespace ns_hkbInternal_hksi_hksL_checkstruct {
namespace hkbInternal {

struct StructPrototype;
struct HksClosure;

struct HksObject
{
    enum Kind { Table = 5, Struct = 12 };
    Kind kind;
    union
    {
        void* pointer;
        StructPrototype* prototype;
        HksClosure* closure;
    } value;
};

struct InternString
{
    void* next;
    void* allocator;
    unsigned hash;
    char characters[1];
};

struct StructType
{
    void* entries;
    void* parent;
    unsigned memberCount;
    unsigned short id;
    unsigned short flags;
    InternString* name;
};

struct StructPrototype
{
    void* next;
    void* fields;
    void* attributes;
    StructType* type;
};

struct HksClosure
{
    HksObject metadata[3];
};

struct HksGlobal
{
    unsigned char allocatorAndCollector[0x1c8];
    HksObject registry;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* limit;
    HksObject* allocation;

    HksClosure* CurrentClosure() const { return base[-1].value.closure; }
};

struct lua_State
{
    void* next;
    void* allocator;
    HksGlobal* global;
    unsigned char callStack[0x30];
    ApiStack apiStack;
    void* pending;
    HksObject globals;
    HksObject closureEnvironment;


};

void hksi_luaL_checktype(lua_State* state, int index, int kind);
const char* hksi_lua_pushfstring(lua_State* state, const char* format, ...);
int hksi_luaL_argerror(lua_State* state, int index, const char* message);

// src: PC_PDB_2019 0x141a05920
void hksi_hksL_checkstruct(lua_State* s, int narg, const char* protoName, int structId)
{
    const ptrdiff_t argument = narg;
    hksi_luaL_checktype(s, static_cast<int>(argument), HksObject::Struct);
    const int RegistryIndex = -10000;
    const int EnvironmentIndex = -10001;
    const int GlobalsIndex = -10002;
    const int FirstUpvalueIndex = -10003;

    HksObject* value;
    if (narg > RegistryIndex)
    {
        if (narg > 0)
            value = s->apiStack.base - 1 + static_cast<ptrdiff_t>(narg);
        else
            value = s->apiStack.top + narg;
    }
    else if (narg == RegistryIndex)
    {
        value = &s->global->registry;
    }
    else if (narg == GlobalsIndex)
    {
        value = &s->globals;
    }
    else if (narg == EnvironmentIndex)
    {
        void* environment = s->apiStack.CurrentClosure()->metadata[1].value.pointer;
        value = &s->closureEnvironment;
        value->kind = HksObject::Table;
        s->closureEnvironment.value.pointer = environment;
    }
    else
    {
        const int upvalue = FirstUpvalueIndex - narg;
        value = s->apiStack.CurrentClosure()->metadata + (static_cast<ptrdiff_t>(upvalue) + 3);
    }

    const StructType& type = *value->value.prototype->type;
    const InternString* actualName;
    if (structId != -1)
    {
        if (type.id == structId)
            return;
        actualName = type.name;
    }
    else
    {
        actualName = type.name;
        if (strcmp(actualName->characters, protoName) == 0)
            return;
    }

    const char* message = hksi_lua_pushfstring(s, "instance of '%s' expected, got '%s'", protoName,
        actualName->characters);
    hksi_luaL_argerror(s, narg, message);
}

}
}   // namespace ns_hkbInternal_hksi_hksL_checkstruct

// @f4 0x141a05a60  Havok/script/vm/virtualmachine/vm-core_struct.cpp:156
namespace ns_hkbInternal_hksi_hks_createstruct {
extern uint64_t hkbInternal_hks_StructUtil_newInstance_hkbScriptInternal(void);

void hkbInternal_hksi_hks_createstruct(int64_t s)
{
  uint32_t *value1;
  uint64_t hkbScriptInternal;

  hkbScriptInternal = hkbInternal_hks_StructUtil_newInstance_hkbScriptInternal();
  value1 = *(uint32_t **)(s + 0x48);
  *(uint64_t *)(value1 + 2) = hkbScriptInternal;
  *value1 = 0xc;
  *(uint32_t **)(s + 0x48) = value1 + 4;
  return;
}
}   // namespace ns_hkbInternal_hksi_hks_createstruct

// @f4 0x141a05a90  Havok/script/vm/virtualmachine/vm-core.cpp:1926
namespace ns_hkbInternal_hksi_hks_combine {
namespace hkbInternal {
struct lua_State;
namespace hks {
struct HksClosure;
class InternString;
struct HashTable;
enum AllocTypes {
    MethodAllocation = 5,
    InstructionAllocation = 10,
    ChildAllocation = 11,
    DebugAllocation = 37
};
void *getMemoryNoHeader(lua_State *, size_t, AllocTypes);
void *getMemoryNoSweep(lua_State *, size_t, AllocTypes);
class StringTable {
  public:
    InternString *internHashed(lua_State *, const char *, size_t, unsigned);
};
struct GlobalState {
    char allocatorAndCollectors[0x1a8];
    StringTable stringTable;
};
struct GCHeader {
    void *next;
    size_t markAndSize;
};
template <class T> struct Array {
    struct Header { unsigned size, reserved; } header;
    T *data;
};
struct DebugInfo {
    unsigned lineDefined, lastLineDefined;
    Array<unsigned> lineInfo;
    Array<InternString *> upvalInfo;
    InternString *source, *name;
    Array<void *> localInfo;
};
struct Method;
struct HksObject {
    enum Type { Closure = 9 } type;
    HksClosure *closure;
};
struct MethodData {
    struct Signature {
        unsigned short num_upvals, m_numRegisters;
        unsigned char num_params, m_flags;
        unsigned short reserved;
    } signature;
    Array<unsigned> instructions;
    Array<HksObject> constants;
    Array<Method *> children;
    DebugInfo *m_debug;
};
struct Method : GCHeader {
    MethodData body;
    void copyBody(const MethodData &other) {
        body.signature = other.signature;
        body.instructions.header = other.instructions.header;
        body.instructions.data = other.instructions.data;
        body.constants.header = other.constants.header;
        body.constants.data = other.constants.data;
        body.children.header = other.children.header;
        body.children.data = other.children.data;
        body.m_debug = other.m_debug;
    }
};
struct HksClosure : GCHeader {
    Method *m_method;
};
HksClosure *createHksClosure(lua_State *, Method *, HashTable *);
enum Opcode { OpCall = 2, OpReturn = 9, OpClosure = 66 };

inline unsigned mixBlock(unsigned a, unsigned &b, unsigned &c, const unsigned char *p) {
    const unsigned *w = reinterpret_cast<const unsigned *>(p);
    a += w[0];
    b += w[1];
    c += w[2];
    a -= c;
    a ^= _rotl(c, 4);
    c += b;
    b -= a;
    b ^= _rotl(a, 6);
    a += c;
    c -= b;
    c ^= _rotl(b, 8);
    b += a;
    a -= c;
    a ^= _rotl(c, 16);
    c += b;
    b -= a;
    b ^= _rotr(a, 13);
    a += c;
    c -= b;
    c ^= _rotl(b, 4);
    b += a;
    return a;
}

__forceinline unsigned hashString(const char *s, size_t length) {
    const unsigned char *p = reinterpret_cast<const unsigned char *>(s);
    unsigned a, b, c;
    a = b = c = 0x6b6f7265U + static_cast<unsigned>(length);
    size_t remaining = length < 31 ? length : 31;
    if (remaining > 12) {
        a = mixBlock(a, b, c, p);
        remaining -= 12;
        p += 12;
    }
    if (remaining > 12) {
        a = mixBlock(a, b, c, p);
        remaining -= 12;
        p += 12;
    }
    const unsigned *w = reinterpret_cast<const unsigned *>(p);
    switch (remaining) {
    case 12:
        c += w[2];
        // The full tail adds its last word before sharing the eight-byte case.
        goto TailPair;
    case 11:
        c += unsigned(p[10]) << 8;
    case 10:
        c += unsigned(p[9]) << 16;
    case 9:
        c += unsigned(p[8]) << 24;
    case 8:
    TailPair:
        b += w[1];
        a += w[0];
        break;
    case 7:
        b += unsigned(p[6]) << 8;
    case 6:
        b += unsigned(p[5]) << 16;
    case 5:
        b += unsigned(p[4]) << 24;
    case 4:
        a += w[0];
        break;
    case 3:
        a += unsigned(p[2]) << 8;
    case 2:
        a += unsigned(p[1]) << 16;
    case 1:
        a += unsigned(p[0]) << 24;
        break;
    case 0:
        return c;
    }
    c ^= b;
    c -= _rotl(b, 14);
    a ^= c;
    a -= _rotl(c, 11);
    b ^= a;
    b -= _rotr(a, 7);
    c ^= b;
    c -= _rotl(b, 16);
    a ^= c;
    a -= _rotl(c, 4);
    b ^= a;
    b -= _rotl(a, 14);
    c ^= b;
    c -= _rotr(b, 8);
    return c;
}

} // namespace hks
struct lua_State {
    hks::GCHeader header;
    hks::GlobalState *global;
    char callStack[0x30];
    hks::HksObject *top;
    char stackState[0x28];
    hks::HashTable *globals;
};

// src: PC_PDB_2019 0x141a05a90
void hksi_hks_combine(lua_State *s, int numFuncs, const char *source) {
    using namespace hks;

    Method methodOnStack;
    memset(&methodOnStack.body, 0, sizeof(methodOnStack.body));
    MethodData &method = methodOnStack.body;
    method.children.header.size = numFuncs;
    method.children.data = static_cast<Method **>(
        getMemoryNoHeader(s, method.children.header.size * sizeof(Method *), ChildAllocation));
    method.instructions.header.size = numFuncs * 2 + 1;
    method.instructions.data = static_cast<unsigned *>(getMemoryNoHeader(
        s, sizeof(unsigned) * method.instructions.header.size, InstructionAllocation));
    method.signature.m_numRegisters = 2;

    HksObject *inputs = s->top - numFuncs;
    for (int i = 0; i < numFuncs; ++i) {
        method.children.data[i] = inputs[i].closure->m_method;
        method.instructions.data[2 * i] = (unsigned(OpClosure) << 25) | (unsigned(i) << 8);
        (method.instructions.data + 2 * i)[1] = (unsigned(OpCall) << 25) | (1u << 17) | (1u << 8);
    }
    method.instructions.data[2 * numFuncs] = (unsigned(OpReturn) << 25) | (1u << 17);

    HksClosure *closure = createHksClosure(s, &methodOnStack, s->globals);
    HksObject o;
    o.type = HksObject::Closure;
    o.closure = closure;
    HksObject *slot = s->top;
    *slot = o;
    s->top = slot + 1;

    Method *stored =
        static_cast<Method *>(getMemoryNoSweep(s, sizeof(Method), MethodAllocation));
    stored->copyBody(method);
    closure->m_method = stored;

    if (source) {
        DebugInfo *info =
            static_cast<DebugInfo *>(getMemoryNoHeader(s, sizeof(DebugInfo), DebugAllocation));
        memset(info, 0, sizeof(*info));
        stored->body.m_debug = info;

        size_t length = strlen(source);
        StringTable &strings = s->global->stringTable;
        unsigned hash = hashString(source, length);
        InternString *name = strings.internHashed(s, source, length, hash);
        stored->body.m_debug->source = name;

        // The method name uses just the first nine characters of this label.
        const char *label = "(*combine*)";
        stored->body.m_debug->name =
            s->global->stringTable.internHashed(s, label, 9, hashString(label, 9));
    }
}
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_hks_combine

// @f4 0x141a05f20  Havok/script/vm/platform/string/hksstring.cpp:18
namespace ns_hkbInternal_hkss_stringCopy {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    void hkss_stringCopy(char* destination, uint64_t destinationSize, const char* source);
}

void hkbInternal::hkss_stringCopy(char* destination, uint64_t destinationSize, const char* source)
{
    strncpy_s(destination, destinationSize, source, (size_t)-1);
    destination[destinationSize - 1] = 0;
}
}   // namespace ns_hkbInternal_hkss_stringCopy

// @f4 0x141a05f50  Havok/script/vm/platform/string/hksstring.cpp:61
// addr: 0x141a05f50
// src: reasoned name

int hkbInternal_hkss_stringPrint(char* buffer, size_t fallback, const char* format, ...)
{
    va_list args;
    __va_start(&args, format);
    int result = _vsnprintf_s(buffer, fallback, (size_t)-1, format, args);
    if (result < 0)
        return (int)fallback;
    return result;
}

// @f4 0x141a05f90  Havok/script/vm/platform/string/hksstring.cpp:33
namespace ns_hkbInternal_hkss_stringPrintVector {
extern "C" int (__cdecl* imp_vsnprintf_s)(char*, size_t, size_t, const char*, va_list);

namespace hkbInternal {

// src: PC_PDB_2019 0x141a05f90
int hkss_stringPrintVector(char* __restrict destination, unsigned __int64 destinationSize, const char* format, va_list args)
{
    int written = imp_vsnprintf_s(destination, destinationSize, static_cast<size_t>(-1), format, args);
    if (written == -1) written = static_cast<int>(destinationSize) - 1;
    destination[destinationSize - 1] = 0;
    return written;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hkss_stringPrintVector

// @f4 0x141a05fd0  Havok/script/vm/virtualmachine/memory/MemoryManager.cpp:112
namespace ns_hkbInternal_hks_MemoryManager_init {
void hkbInternal_hks_MemoryManager_init(uint64_t *self,uint64_t allocator,uint64_t userdata)
{
  memset((void *)(self), (int)(0), (size_t)(0x58));
  *self = allocator;
  self[1] = userdata;
  self[3] = 0x5a8;
  self[4] = 0x5a8;
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryManager_init

// @f4 0x141a06020  Havok/script/vm/virtualmachine/memory/MemoryManager.cpp:33
namespace ns_hkbInternal_hks_MemoryManager_shutdown {
struct Node
{
    uint64_t unk00;
    Node* next;
};

struct MemoryManager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Node* listA;
    uint64_t unk38;
    Node* listB;
    uint64_t unk48;
    uint64_t unk50;
    void shutdown();
};

void hkbInternal_hks_MemoryManager_SweepChunk(MemoryManager* self, Node* node);

void MemoryManager::shutdown()
{
    unk50 = 0;

    Node* node = listA;
    while (node != 0)
    {
        Node* current = node;
        node = node->next;
        hkbInternal_hks_MemoryManager_SweepChunk(this, current);
    }

    node = listB;
    while (node != 0)
    {
        Node* current = node;
        node = node->next;
        hkbInternal_hks_MemoryManager_SweepChunk(this, current);
    }

    listA = 0;
    listB = 0;
    unk48 = 0;
}
}   // namespace ns_hkbInternal_hks_MemoryManager_shutdown

// @f4 0x141a060b0  Havok/script/vm/virtualmachine/memory/MemoryManager.cpp:120
namespace ns_hkbInternal_hks_MemoryManager_allocate {
// src: PC_PDB_2019 0x141a060b0
namespace hkbInternal {
namespace hks {
enum AllocTypes { AT_None };
struct ChunkHeader { unsigned long long m_bits; ChunkHeader* m_next; };
struct ChunkList { ChunkHeader* m_first; ChunkHeader* m_last; };
class MemoryManager {
public:
  void* m_allocator; void* m_allocatorUd; int m_chunkColor; unsigned long long m_used; unsigned long long m_high;
  ChunkList m_allocationList;
  void* allocateNoHeader(unsigned long long size, AllocTypes t);
  void* allocate(unsigned long long new_size, AllocTypes allocType);
};
void* MemoryManager::allocate(unsigned long long new_size, AllocTypes allocType)
{
  ChunkHeader* h = (ChunkHeader*)allocateNoHeader(new_size, allocType);
  if (h) {
    h->m_bits = (((new_size << 8) | (unsigned long long)(long long)allocType) << 2) | (unsigned long long)(long long)m_chunkColor;
    h->m_next = m_allocationList.m_last;
    m_allocationList.m_last = h;
    return h;
  }
  return 0;
}
}
}
}   // namespace ns_hkbInternal_hks_MemoryManager_allocate

// @f4 0x141a06130  Havok/script/vm/virtualmachine/memory/MemoryManager.cpp:163
extern uint64_t hkbInternal_hks_MemoryManager_allocateNoHeader(uint64_t, uint64_t, uint32_t);

void hkbInternal_hks_MemoryManager_allocateNonSweptMemory(int64_t self,int64_t new_size,int allocType)
{
  uint64_t *value1;

  value1 = (uint64_t *)hkbInternal_hks_MemoryManager_allocateNoHeader((uint64_t)(self), (uint64_t)(new_size), (uint32_t)(allocType));
  if (value1 != (uint64_t *)0x0) {
    *value1 = (((new_size << 8) | (int64_t)allocType) << 2) | (int64_t)*(int *)(self + 0x10);
  }
  return;
}

// @f4 0x141a06180  Havok/script/vm/virtualmachine/memory/MemoryManager.cpp:176
namespace ns_hkbInternal_hks_MemoryManager_allocateNoHeader {
struct MemoryManager
{
    void* (*read)(void* context, uint64_t offset, uint32_t flags, uint64_t size);
    void* context;
    uint64_t unk10;
    uint64_t position;
    uint64_t maxPosition;
    void allocateNoHeader(uint64_t size);
};

void MemoryManager::allocateNoHeader(uint64_t new_size)
{
    void* result = read(context, 0, 0, new_size);
    if (result != nullptr)
    {
        position += new_size;
        uint64_t pos = position;
        if (maxPosition > pos)
            pos = maxPosition;
        maxPosition = pos;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryManager_allocateNoHeader

// @f4 0x141a061d0  Havok/script/vm/virtualmachine/memory/MemoryManager.cpp:137
// src: PC_PDB_2019 0x141a061d0 (declaration types; members are read and written at byte offsets)

uint8_t* hkbInternal_hks_MemoryManager_allocateMainState(uint8_t* self)
{
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    int32_t t3;
    t0 = *(uint64_t*)(self + 0x8);
    r1 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t, uint32_t))*(uint8_t**)(self))(t0, 0, 0, 0xe8);
    t2 = *(uint8_t**)(self);
    if ((r1 != (uint64_t)0)) {
        *(uint64_t*)(self + 0x18) = (*(uint64_t*)(self + 0x18) + (uint64_t)0xe8);
        *(uint64_t*)(self + 0x20) = (*(uint64_t*)(self + 0x20) + (uint64_t)0xe8);
        t3 = *(int32_t*)(self + 0x10);
        *(uint64_t*)(self + 0x50) = r1;
        *(uint64_t*)((uint8_t*)(uint8_t*)r1) = ((uint64_t)(int64_t)t3 | (uint64_t)0x3a038);
        *(uint64_t*)((uint8_t*)(uint8_t*)r1 + 0x8) = ((uint64_t*)(self + 0x30))[0];
        *(uint64_t*)(self + 0x30) = r1;
        return (uint8_t*)r1;
    } else {
        return (uint8_t*)(uint64_t)0;
    }
}

// @f4 0x141a06230  Havok/script/vm/virtualmachine/memory/MemoryManager.cpp:202
// src: PC_PDB_2019 0x141a06230
void hkbInternal_hks_MemoryManager_initializeSweep(void* self) {
    void** head = (void**)((char*)self + 0x30);
    void* first = *head;
    *(void**)((char*)self + 0x40) = first;
    char* selfPtr = (char*)self + 0x38;
    *head = 0;
    *(void**)((char*)self + 0x48) = selfPtr;
}

// @f4 0x141a06250  Havok/script/vm/virtualmachine/memory/MemoryManager.cpp:310
namespace ns_hkbInternal_hks_MemoryManager_sweep {
namespace hkbInternal { namespace hks {

class ChunkHeader { public:
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

struct ChunkList {
    ChunkHeader* m_head;
    ChunkHeader* m_tail;
};

class MemoryManager {
public:
    void* m_allocator;
    void* m_allocatorUd;
    unsigned __int64 m_chunkColor;
    unsigned __int64 m_used;
    unsigned __int64 m_highwatermark;
    ChunkList m_allocationList;
    ChunkList m_sweepList;
    ChunkHeader* m_lastKeptChunk;
    void* m_state;

    int sweep(int workToDo, int freeChunkCost, int traverseCost, int target);
    void SweepChunk(ChunkHeader* chunk);
};

// src: PC_PDB_2019 0x141a06250
int MemoryManager::sweep(int workToDo, int freeChunkCost, int traverseCost, int target)
{
    ChunkHeader* chunk = m_lastKeptChunk->m_next;
    while (chunk) {
        ChunkHeader* next = chunk->m_next;
        if (!(chunk->m_flags & 1)) {
            m_lastKeptChunk->m_next = next;
            workToDo -= freeChunkCost;
            SweepChunk(chunk);
        } else {
            workToDo -= traverseCost;
            m_lastKeptChunk = chunk;
            chunk->m_flags &= ~1ULL;
        }
        chunk = next;
        if (workToDo < target)
            return workToDo;
    }
    m_lastKeptChunk->m_next = m_allocationList.m_tail;
    m_allocationList.m_tail = m_sweepList.m_tail;
    m_sweepList.m_tail = 0;
    m_lastKeptChunk = 0;
    return workToDo;
}

}}
}   // namespace ns_hkbInternal_hks_MemoryManager_sweep

// @f4 0x141a06300  Havok/script/vm/virtualmachine/memory/MemoryManager.cpp:210
namespace ns_hkbInternal_hks_MemoryManager_SweepChunk {
namespace hkbInternal
{
struct hksInstruction { unsigned word; };

struct HksObject
{
    unsigned type;
    union { void* pointer; float number; int boolean; } value;
};

namespace hks
{
// Field names without symbol information are inferred.
class GenericChunkHeader
{
public:
    size_t flags;
};

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

enum AllocTypes
{
    Table, HashNodes, TableArray, MethodChunk = 5, Constants, DebugData,
    Instructions = 10, ChildMethods, Thread = 14, StackValues, StackRecords
};

struct Metatable;
struct HashTable : ChunkHeader
{
    class Node;
    Metatable* metatable;
    unsigned tableFlags;
    unsigned hashMask;
    Node* nodes;
    HksObject* array;
    unsigned arrayCount;

    static size_t getHashPartBytes(unsigned count);
    static void* hashNodesToAllocation(Node* nodes, unsigned count);
};

class InternString;
struct Method : ChunkHeader
{
    template<class T> struct Array
    {
        unsigned count;
        T* data;
    };
    struct LocalInfo
    {
        InternString* name;
        int firstInstruction;
        int lastInstruction;
    };
    struct DebugInfo
    {
        int firstLine;
        int lastLine;
        Array<unsigned> lines;
        Array<InternString*> upvalueNames;
        InternString* source;
        InternString* name;
        Array<LocalInfo> locals;
    };
    static size_t sizeofDebugInfo(DebugInfo* debug)
    {
        return sizeof(*debug) + debug->lines.count * sizeof(unsigned) +
               debug->upvalueNames.count * sizeof(InternString*) +
               debug->locals.count * sizeof(LocalInfo);
    }

    unsigned short uiUnknown10; // meaning unknown
    unsigned short uiUnknown12; // meaning unknown
    unsigned char uiUnknown14; // meaning unknown
    unsigned char flags;
    Array<const hksInstruction> instructions;
    Array<HksObject> constants;
    Array<Method*> children;
    DebugInfo* debug;
};

class CallStack
{
public:
    struct ActivationRecord
    {
        HksObject* base;
        const hksInstruction* returnAddress;
        int tailCalls;
        int resultCount;
    };
    ActivationRecord* records;
    ActivationRecord* end;
    size_t capacity() const { return end - records; }
    ActivationRecord* current;
    const hksInstruction* currentInstruction;
    const hksInstruction* hookReturn;
    int hookLevel;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* limit;
    HksObject* allocation;
    size_t size() const { return limit - allocation; }
};

inline unsigned ApiStackBytes(const ApiStack& stack)
{
    if (!stack.allocation)
        return 0;
    return static_cast<unsigned>((stack.size() + 5) * sizeof(HksObject));
}
struct HksGlobal;
class MemoryManager
{
public:
    void release(void*, size_t, AllocTypes);
    void SweepChunk(ChunkHeader* objPtr);
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

namespace hks
{
// src: PC_PDB_2019 0x141a06300
void MemoryManager::SweepChunk(ChunkHeader* objPtr)
{
    const AllocTypes type = static_cast<AllocTypes>((objPtr->flags >> 2) & 255);
    const size_t size = objPtr->flags >> 10;
    switch (type)
    {
    case Table:
    {
        HashTable* table = static_cast<HashTable*>(objPtr);
        if (table->nodes)
        {
            const unsigned count = table->hashMask + 1;
            release(HashTable::hashNodesToAllocation(table->nodes, count),
                    HashTable::getHashPartBytes(count), HashNodes);
        }
        if (table->array)
            release(table->array, table->arrayCount * sizeof(HksObject), TableArray);
        break;
    }
    case MethodChunk:
    {
        Method* method = static_cast<Method*>(objPtr);
        if (method->instructions.data && !(method->flags & 8))
            release(const_cast<hksInstruction*>(method->instructions.data),
                    method->instructions.count * sizeof(hksInstruction), Instructions);
        if (method->constants.data)
            release(method->constants.data, method->constants.count * sizeof(HksObject), Constants);
        if (method->children.data)
            release(method->children.data, method->children.count * sizeof(Method*), ChildMethods);
        if (method->debug)
            release(method->debug, Method::sizeofDebugInfo(method->debug), DebugData);
        break;
    }
    case Thread:
    {
        lua_State* state = static_cast<lua_State*>(objPtr);
        if (state->m_apistack.allocation)
        {
            release(state->m_apistack.allocation, ApiStackBytes(state->m_apistack), StackValues);
        }
        if (state->m_callStack.records)
            release(state->m_callStack.records, state->m_callStack.capacity() * sizeof(CallStack::ActivationRecord), StackRecords);
        break;
    }
    }
    release(objPtr, size, type);
}
}
}
}   // namespace ns_hkbInternal_hks_MemoryManager_SweepChunk

// @f4 0x141a064d0  Havok/script/vm/virtualmachine/memory/MemoryManager.cpp:191
namespace ns_hkbInternal_hks_MemoryManager_release {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_MemoryManager_release(uint64_t *self,uint64_t unused,int64_t size)
{
  self[3] = self[3] - size;
                     ((Callback4V)(*self))((uint64_t)(self[1]), (uint64_t)(unused), (uint64_t)(size), (uint64_t)(0));
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryManager_release

// @f4 0x141a064f0  Havok/script/vm/virtualmachine/string/InternString.cpp:44
namespace ns_hkbInternal_hks_InternString_getStringMemory {
struct Object;

struct Object
{
    uint8_t pad0[0x1b];
    unsigned char m1b; // +0x1b
};

void hkbInternal_hks_getMemoryNoSweep(void*, void*, int);

void hkbInternal_hks_InternString_getStringMemory(void* s, Object* lengthnz)
{
    hkbInternal_hks_getMemoryNoSweep(s, &lengthnz->m1b, 0x1c);
}
}   // namespace ns_hkbInternal_hks_InternString_getStringMemory

// @f4 0x141a06510  Havok/script/vm/virtualmachine/string/InternString.cpp:298
namespace ns_hkbInternal_hks_StringTable_removeItem {
namespace hkbInternal {

namespace hks {

struct InternString {
    unsigned __int64 m_flags;
    unsigned __int64 m_sizeAndFlags;
};

enum AllocTypes { ALLOC_STRING = 0x1c };

class MemoryManager {
public:
    void release(void* p, size_t size, AllocTypes type);
};

struct HksGlobal {
    MemoryManager m_memoryManager;
};

}

struct lua_State {
    char header[0x10];
    hks::HksGlobal* m_global;
};

namespace hks {

class StringTable {
public:
    InternString** m_data;
    unsigned int m_count;
    unsigned int m_mask;

    unsigned int removeItem(lua_State* s, unsigned int index);

private:
    int naturalPosition(unsigned int index) const;
};

// src: PC_PDB_2019 0x141a06510
unsigned int StringTable::removeItem(lua_State* s, unsigned int index)
{
    m_count--;
    InternString* removed = m_data[index];
    s->m_global->m_memoryManager.release(removed, (removed->m_sizeAndFlags & 0x3fffffffffffffffULL) + 0x1b, ALLOC_STRING);
    m_data[index] = 0;

    if (m_data[(index + 1) & m_mask] == 0)
        return index;

    unsigned int hole = index;
    unsigned int end = index + 2;
    while (m_data[end & m_mask] != 0)
        end++;

    unsigned int cur = end - 1;
    unsigned int low = index;
    while (cur > hole) {
        unsigned int natural = naturalPosition(cur);
        unsigned int mask = m_mask;
        bool wrapped = end >= mask + 1 || natural > cur;
        unsigned int endSlot = end & mask;
        bool direct = !wrapped && natural <= hole;
        bool before = wrapped && natural <= hole && natural > endSlot;
        bool across = wrapped && natural >= index && hole < endSlot;
        if (direct || before || across) {
            unsigned int dst = hole & mask;
            unsigned int src = cur & mask;
            m_data[dst] = m_data[src];
            m_data[src] = 0;
            hole = cur;
            cur = end;
            if (dst < low) {
                if (src >= low) {
                    for (unsigned int j = dst + 1; j < low; j++) {
                        InternString* str = m_data[j];
                        if (str && !(str->m_sizeAndFlags & 0x8000000000000000ULL))
                            str->m_flags |= 1;
                    }
                    low = dst;
                }
            } else if (src < low) {
                InternString* str = m_data[dst];
                if (!(str->m_sizeAndFlags & 0x8000000000000000ULL))
                    str->m_flags |= 1;
            }
        }
        cur--;
    }
    return low;
}

}

}
}   // namespace ns_hkbInternal_hks_StringTable_removeItem

// @f4 0x141a06710  Havok/script/vm/virtualmachine/string/InternString.cpp:247
uint32_t hkbInternal_hks_StringTable_naturalPosition(int64_t *self,uint32_t index)
{
  return *(uint32_t *)(*(int64_t *)
                    (*self + (uint64_t)(*(uint32_t *)((int64_t)self + 0xc) & index) * 8) +
                  0x10) & *(uint32_t *)((int64_t)self + 0xc);
}

// @f4 0x141a06740  Havok/script/vm/virtualmachine/string/InternString.cpp:166
void hkbInternal_hks_StringTable_real_intern_inplace(void* a, void* b, void* c, void* d, void* e, uint32_t f);

void hkbInternal_hks_StringTable_internHashed(void* a, void* b, void* c, void* d, uint32_t stackArg)
{
    hkbInternal_hks_StringTable_real_intern_inplace(a, b, 0, c, d, stackArg);
}

// @f4 0x141a06770  Havok/script/vm/virtualmachine/string/InternString.cpp:172
namespace ns_hkbInternal_hks_StringTable_const_intern_inplace {
struct InternString
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};
void hkbInternal_hks_StringTable_real_intern_inplace(void*,void*,void*,void*,void*,uint32_t);

void hkbInternal_hks_StringTable_const_intern_inplace(void* self, void* s, InternString* new_str, void* length)
{
    uint32_t value = new_str->unk10;
    hkbInternal_hks_StringTable_real_intern_inplace(self, s, new_str, (void*)&new_str->unk14, length, value);
}
}   // namespace ns_hkbInternal_hks_StringTable_const_intern_inplace

// @f4 0x141a067a0  Havok/script/vm/virtualmachine/string/InternString.cpp:180
namespace ns_hkbInternal_hks_StringTable_intern_inplace {
namespace hkbInternal {
namespace hks {

struct LocalInternString {
    uint8_t pad00[8];
    size_t length;
    uint32_t hash;
    char data[1];
};

struct StringTable {
    LocalInternString* intern_inplace(void* s, LocalInternString* istr, size_t len);
};

extern "C" {
LocalInternString* __fastcall hkbInternal_hks_StringTable_real_intern_inplace(
    StringTable* self, void* s, LocalInternString* istr, const char* str, size_t len, uint32_t hash);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Computes the hash of an in-place InternString buffer and inserts it into the string table.
// src: PC_PDB_2019 0x141a067a0
LocalInternString* StringTable::intern_inplace(void* s, LocalInternString* new_str, size_t len) {
    const char* str = new_str->data;
    uint32_t h = stringHash_inline(str, len);
    new_str->length = len;
    new_str->hash = h;
    return hkbInternal_hks_StringTable_real_intern_inplace(this, s, new_str, str, len, h);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StringTable_intern_inplace

// @f4 0x141a06a10  Havok/script/vm/virtualmachine/string/InternString.cpp:216
namespace ns_hkbInternal_hks_StringTable_internPinned {
namespace hkbInternal {
namespace hks {

struct InternString {
    uint8_t pad00[8];
    uint64_t lenAndFlags;
};

struct StringTable {
    uint8_t pad00[0x10];
    void* pinnedList;

    InternString* internPinned(void* s, const char* str, size_t len);
};

extern "C" {
InternString* __fastcall hkbInternal_hks_StringTable_internHashed(StringTable* self, void* s, const char* str, size_t len, uint32_t hash);
void __fastcall hkbInternal_hks_StringPinner_pin(void* list, InternString* istr);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Interns a string and pins it in the string table if not already pinned.
// src: PC_PDB_2019 0x141a06a10
InternString* StringTable::internPinned(void* s, const char* data, size_t length) {
    uint32_t h = stringHash_inline(data, length);
    InternString* istr = hkbInternal_hks_StringTable_internHashed(this, s, data, length, h);
    if ((istr->lenAndFlags & 0x8000000000000000ULL) == 0) {
        hkbInternal_hks_StringPinner_pin(this->pinnedList, istr);
    }
    return istr;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StringTable_internPinned

// @f4 0x141a06c90  Havok/script/vm/virtualmachine/string/InternString.cpp:122
namespace ns_hkbInternal_hks_StringTable_init {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
namespace hks
{

enum AllocTypes
{
    ALLOC_TYPE_29 = 0x1d
};

class MemoryManager
{
public:
    void* allocateNoHeader(uint64_t size, AllocTypes type);
};

struct StringTable
{
    void* entries;
    uint32_t unknown008;
    uint32_t unknown00c;
    void* unknown010;
};

}

struct lua_State
{
    uint8_t unknown000[0x10];
    hks::MemoryManager* memoryManager;
};

}

void hkbInternal_hks_StringTable_init(hkbInternal::hks::StringTable* object, hkbInternal::lua_State* s, unsigned int initialSize)
{
    object->unknown008 = 0;
    object->unknown00c = initialSize - 1;
    hkbInternal::hks::MemoryManager* manager = s->memoryManager;
    uint64_t size = (uint64_t)initialSize * 8;
    void* entries = manager->allocateNoHeader(size, hkbInternal::hks::ALLOC_TYPE_29);
    object->entries = entries;
    memset(entries, 0, size);
    object->unknown010 = 0;
}
}   // namespace ns_hkbInternal_hks_StringTable_init

// @f4 0x141a06cf0  Havok/script/vm/virtualmachine/string/InternString.cpp:227
namespace ns_hkbInternal_hks_StringTable_pushPinnedStack {
namespace hkbInternal {
struct lua_State;
namespace hks {

class InternString;

class StringPinner
{
public:
    struct Node
    {
        InternString* m_strings[0x20];
        Node* m_next;
    };

    lua_State* m_state;
    StringPinner* m_prev;
    InternString** m_nextStringsPlace;
    Node m_firstNode;
    Node* m_currentNode;
};

void* tryGetMemoryNoHeader(lua_State* s, unsigned __int64 size, unsigned int tag);

class StringTable
{
public:
    InternString** m_data;
    unsigned int m_count;
    unsigned int m_mask;
    StringPinner* m_pinnedStrings;

    StringPinner* pushPinnedStack(lua_State* s);
};

// src: PC_PDB_2019 0x141a06cf0
StringPinner* StringTable::pushPinnedStack(lua_State* s)
{
    StringPinner* pinner = (StringPinner*)tryGetMemoryNoHeader(s, sizeof(StringPinner), ::hkbInternal::hks::Alloc_String_Pinner);
    if (pinner)
    {
        StringPinner* prev = m_pinnedStrings;
        pinner->m_state = s;
        pinner->m_firstNode.m_next = 0;
        pinner->m_prev = prev;
        pinner->m_currentNode = &pinner->m_firstNode;
        pinner->m_nextStringsPlace = pinner->m_firstNode.m_strings;
        m_pinnedStrings = pinner;
    }
    return pinner;
}

}
}
}   // namespace ns_hkbInternal_hks_StringTable_pushPinnedStack

// @f4 0x141a06d60  Havok/script/vm/virtualmachine/string/InternString.cpp:238
namespace ns_hkbInternal_hks_StringTable_popPinnedStack {
struct StringTable;
struct StringPinner;
struct lua_State;

struct StringTable
{
    uint8_t pad0[0x10];
    StringPinner* m10; // +0x10
    void popPinnedStack(lua_State* apArg2);
};

struct StringPinner
{
    uint8_t pad0[0x8];
    void* m_prev; // +0x8
};

struct lua_State
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkbInternal_hks_MemoryManager_release(void*, void*, int, int);
void hkbInternal_hks_StringPinner_dtor(void*, void*);

void StringTable::popPinnedStack(lua_State* s)
{
    void* value = m10->m_prev;
    hkbInternal_hks_StringPinner_dtor(m10, s);
    hkbInternal_hks_MemoryManager_release(s->m10, m10, 0x128, 0x1e);
    m10 = (StringPinner*)value;
}
}   // namespace ns_hkbInternal_hks_StringTable_popPinnedStack

// @f4 0x141a06dc0  Havok/script/vm/virtualmachine/string/InternString.cpp:88
namespace ns_hkbInternal_hks_StringTable_shutdown {
void hkbInternal_hks_MemoryManager_release(__int64, __int64, __int64, int);

void hkbInternal_hks_StringTable_shutdown(__int64 obj, __int64 s)
{
    __int64 cursor;
    __int64 count;
    __int64 value2;
    __int64 ptr;
    __int64 value3;
    unsigned int value = (unsigned int)*(int*)(obj + 0xc) + 1;
    if (value != 0) {
        cursor = 0;
        count = value;
        value2 = -9223372036854775807 - 1;
        do {
            ptr = *(__int64*)(cursor + *(__int64*)obj);
            if (ptr != 0) {
                value3 = *(__int64*)(ptr + 8);
                if ((value2 & value3) == 0) {
                    hkbInternal_hks_MemoryManager_release(*(__int64*)(s + 0x10), ptr, (value3 & 4611686018427387903) + 27, hkbInternal::hks::Alloc_String);
                }
            }
            cursor += 8;
            --count;
        } while (count != 0);
    }
    hkbInternal_hks_MemoryManager_release(*(__int64*)(s + 0x10), *(__int64*)obj, (__int64)((unsigned int)*(int*)(obj + 0xc) + 1) << 3, 29);
}
}   // namespace ns_hkbInternal_hks_StringTable_shutdown

// @f4 0x141a06e80  Havok/script/vm/virtualmachine/string/InternString.cpp:105
namespace ns_hkbInternal_hks_StringTable_profileDumpAllocations {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?profileDumpAllocations@StringTable@hks@hkbInternal@@QEBA_KPEAUlua_State@3@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal { namespace hks {
	class StringTable
	{
	public:
		unsigned __int64 profileDumpAllocations(hkbInternal::lua_State * s) const;
		hkbInternal::hks::InternString** m_data;
		unsigned int m_count;
		unsigned int m_mask;
		hkbInternal::hks::StringPinner* m_pinnedStrings;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class InternString : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		unsigned __int64 m_lengthbits;
		unsigned int m_hash;
		char m_data[30];
	};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal { namespace hks {
    unsigned __int64 StringTable::profileDumpAllocations(hkbInternal::lua_State* s) const
    {
        unsigned __int64 total = (unsigned __int64)(m_mask + 1) * 8;
        for (unsigned int i = 0; i < m_mask + 1; ++i) {
            InternString* str = m_data[i & m_mask];
            if (str) {
                unsigned __int64 bits = str->m_lengthbits;
                if ((bits & 0x8000000000000000ULL) == 0) {
                    total = total + 0x1b + (bits & 0x3fffffffffffffffULL);
                }
            }
        }
        return total;
    }
}}
}   // namespace ns_hkbInternal_hks_StringTable_profileDumpAllocations

// @f4 0x141a06f10  Havok/script/vm/virtualmachine/string/InternString.cpp:188
namespace ns_hkbInternal_hks_StringTable_real_intern_inplace {
namespace hkbInternal {
struct lua_State;
namespace hks {
struct GenericChunkHeader {
  unsigned long long m_flags;
};
struct ChunkHeader : GenericChunkHeader {
  ChunkHeader *m_next;
};
class InternString : public GenericChunkHeader {
public:
  static InternString *getStringMemory(lua_State *, size_t);
  static const unsigned long long STATIC_BIT_MASK = 1ULL << 63;
  static const unsigned long long COMPILER_BIT_MASK = 1ULL << 62;
  unsigned long long m_lengthbits;
  unsigned m_hash;
  char m_data[30];
  bool equals(const char *bytes, size_t length, unsigned hash) const {
    if (m_hash != hash || (m_lengthbits & ~(STATIC_BIT_MASK | COMPILER_BIT_MASK)) != length)
      return false;
    if (!length)
      return true;
    size_t i = 0;
    do {
      if (m_hash != hash || bytes[i] != m_data[i])
        return false;
      ++i;
    } while (i < length);
    return true;
  }
};
enum AllocTypes { StringPinnerNode = 31 };
class MemoryManager {
  void *(*m_allocator)(void *, void *, size_t, size_t);
  void *m_allocatorUd;
  int m_chunkColor;
  size_t m_used, m_highwatermark;
  ChunkHeader m_allocationList, m_sweepList;
  ChunkHeader *m_lastKeptChunk;
  lua_State *m_state;

public:
  void release(void *, size_t, AllocTypes);
};
struct GarbageCollector {
  char collectionState[0x60];
  unsigned m_phase;
  bool isSweeping() const { return m_phase >= 2 && m_phase <= 4; }
};
struct HksGlobal {
  MemoryManager m_memory;
  GarbageCollector m_collector;
};
} // namespace hks
struct lua_State : hks::ChunkHeader {
  hks::HksGlobal *m_global;
};

namespace hks {
class StringTable {
  InternString **m_data;
  unsigned m_count, m_mask;
  void grow(lua_State *s);
  InternString *real_intern_inplace(lua_State *s, InternString *new_str, const char *data,
                                    size_t length, unsigned hash);
  size_t index(unsigned hash) const { return size_t(hash) & size_t(m_mask); }
};

// src: PC_PDB_2019 0x141a06f10
InternString *StringTable::real_intern_inplace(lua_State *s, InternString *new_str,
                                               const char *data, size_t length, unsigned hash) {
  for (unsigned probe = hash; InternString *entry = m_data[index(probe)]; ++probe) {
    if (entry->equals(data, length, hash)) {
      if (s->m_global->m_collector.isSweeping() &&
          !(entry->m_lengthbits & InternString::STATIC_BIT_MASK))
        entry->m_flags |= 1;
      return entry;
    }
  }
  if (m_count + 1 > (m_mask + 1) / 2)
    grow(s);
  if (!new_str) {
    new_str = InternString::getStringMemory(s, length);
    new_str->m_lengthbits = length;
    new_str->m_hash = hash;
    memcpy(new_str->m_data, data, length);
    new_str->m_data[length] = 0;
  }
  ++m_count;
  unsigned probe = new_str->m_hash;
  while (m_data[index(probe)])
    ++probe;
  m_data[index(probe)] = new_str;
  return new_str;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StringTable_real_intern_inplace

// @f4 0x141a07080  Havok/script/vm/virtualmachine/string/InternString.cpp:254
namespace ns_hkbInternal_hks_StringTable_grow {
namespace hkbInternal {
struct lua_State;
namespace hks {
enum AllocTypes {};
class MemoryManager;
class StringTable;
}
}
namespace hkbInternal {
namespace hks {
class MemoryManager {
public:
    void * allocateNoHeader(unsigned __int64, hkbInternal::hks::AllocTypes);
    void release(void *, unsigned __int64, hkbInternal::hks::AllocTypes);
};
class StringTable {
private:
    void grow(hkbInternal::lua_State * s);
};
}
}

// src: PC_PDB_2019 0x141a07080
void hkbInternal::hks::StringTable::grow(hkbInternal::lua_State * s)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)s;
    uint64_t v1;
    int64_t *v2;
    uint64_t *v3;
    int64_t v4;
    int64_t v5;
    int64_t v6;
    uint8_t *v7;
    uint32_t v8;
    uint64_t _Var9;
    int64_t *v10;
    uint64_t v11;
    uint32_t v12;

    v2 = *(int64_t **)self;
    v12 = *(int *)(self + 0xc) + 1;
    _Var9 = (uint64_t)(v12 * 2) << 3;
    v7 = ((uint8_t *)(((hkbInternal::hks::MemoryManager *)(*(uint8_t **)(a1 + 0x10)))->allocateNoHeader(_Var9, (hkbInternal::hks::AllocTypes)(0x1d))));
    *(uint8_t **)self = v7;
    memset(v7,0,_Var9);
    *(uint32_t *)(self + 0xc) = v12 * 2 - 1;
    for (v8 = 0; v8 < *(uint32_t *)(*(int64_t *)(a1 + 0x10) + 0x18c); v8 = v8 + 1) {
        v3 = (uint64_t *)v2[(uint64_t)v8];
        if ((v3 != (uint64_t *)0x0) && ((v3[1] & 0x8000000000000000) == 0)) {
            *v3 = *v3 | 1;
        }
    }
    *(uint32_t *)(*(int64_t *)(a1 + 0x10) + 0x18c) = 0;
    if (v12 != 0) {
        v10 = v2;
        v11 = (uint64_t)v12;
        do {
            v4 = *v10;
            if (v4 != 0) {
                v8 = *(uint32_t *)(v4 + 0x10);
                v1 = *(uint32_t *)(self + 0xc);
                v5 = *(int64_t *)self;
                v6 = *(int64_t *)(v5 + (uint64_t)(v8 & v1) * 8);
                while (v6 != 0) {
                    v8 = v8 + 1;
                    v6 = *(int64_t *)(v5 + (uint64_t)(v8 & v1) * 8);
                }
                *(int64_t *)(v5 + (uint64_t)(v8 & v1) * 8) = v4;
            }
            v10 = v10 + 1;
            v11 = v11 - 1;
        } while (v11 != 0);
    }
    ((hkbInternal::hks::MemoryManager *)(*(uint8_t **)(a1 + 0x10)))->release((void *)((uint8_t *)(v2)), (uint64_t)v12 << 3, (hkbInternal::hks::AllocTypes)(0x1d));
    return;
}
}   // namespace ns_hkbInternal_hks_StringTable_grow

// @f4 0x141a071b0  Havok/script/vm/virtualmachine/string/StaticString.cpp:77
namespace ns_hkbInternal_hks_StaticStringCache_initialize {
namespace hkbInternal {

struct lua_State;

namespace hks {

class InternString
{
public:
    char pad0[8];
    uint64_t lengthAndHash;     // 0x08
    char pad10[0x38 - 0x10];
};

class StringTable
{
public:
    InternString* const_intern_inplace(lua_State* s, InternString* str, uint64_t len);
    char pad[0x10];
};

}

struct HksGlobal { char pad[0x1a8]; hks::StringTable m_stringTable; };

struct lua_State
{
    char pad0[0x10];
    HksGlobal* m_global;     // 0x10
};

struct HksObject
{
    int type;
    union { void* p; } v;
};

}

extern hkbInternal::hks::InternString hkbInternal_hks_StaticStringCache_s_strings[41];

namespace hkbInternal { namespace hks {

class StaticStringCache
{
public:
    void initialize(lua_State* s);
    HksObject m_objects[41];
};

// src: PC_PDB_2019 0x141a071b0
void StaticStringCache::initialize(lua_State* s)
{
    for (int i = 0; i < 41; ++i)
    {
        InternString* str = &hkbInternal_hks_StaticStringCache_s_strings[i];
        InternString* interned = s->m_global->m_stringTable.const_intern_inplace(s, str, str->lengthAndHash & 0x3fffffffffffffffULL);
        m_objects[i].type = 4;
        m_objects[i].v.p = interned;
    }
}

}}
}   // namespace ns_hkbInternal_hks_StaticStringCache_initialize

// @f4 0x141a07250  Havok/script/vm/virtualmachine/Metatable.cpp:28
namespace ns_hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal {
namespace hkbInternal
{
    union HksValue
    {
        void* ptr;
        float number;
        int boolean;
    };

    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State;

    namespace hks
    {
        class Metatable;
        class StructInst;
        struct HashTable;

        enum Metamethod
        {
            HKS_METAMETHOD_INDEX = 0
        };

        HksObject HKS_METATABLE_GET(const lua_State* s, StructInst* mt, Metamethod m);
        HksObject HKS_METATABLE_GET(const lua_State* s, HashTable* mt, Metamethod m);

        // Looks metamethod m up in a metatable, which is a struct prototype (tagged with bit 0) or a table.
        // src: PC_PDB_2019 0x141a07250
        HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod m)
        {
            if (reinterpret_cast<size_t>(mt) & 1)
            {
                return HKS_METATABLE_GET(s, reinterpret_cast<StructInst*>(reinterpret_cast<size_t>(mt) & ~size_t(1)), m);
            }
            return HKS_METATABLE_GET(s, reinterpret_cast<HashTable*>(mt), m);
        }
    }
}
}   // namespace ns_hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal

// @f4 0x141a072a0  Havok/script/vm/virtualmachine/Metatable.cpp:42
namespace ns_hkbInternal_hks_HKS_METATABLE_GET_HashTable {
// src: PC_PDB_2019 0x141a072a0
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
namespace hks {
struct HashTable { HksObject getByString(HksObject key) const; };
struct HksGlobal { char pad[0x208]; HksObject m_metaNames[1]; };
}
struct ChunkHeader { char pad[0x10]; };
struct lua_State : ChunkHeader { hks::HksGlobal* m_global; };
namespace hks {
HksObject HKS_METATABLE_GET(const lua_State* s, HashTable* mt, int m)
{
  HksObject* names = s->m_global->m_metaNames;
  return mt->getByString(names[m]);
}
}
}
}   // namespace ns_hkbInternal_hks_HKS_METATABLE_GET_HashTable

// @f4 0x141a07300  Havok/script/vm/virtualmachine/Metatable.cpp:48
namespace ns_hkbInternal_hks_HKS_METATABLE_GET_StructInst {
namespace hkbInternal
{
    struct HksObject;
}

extern const hkbInternal::HksObject hkbInternal_hks_NilValue;

namespace hkbInternal
{
    struct HksObject;
    union HksValue;
    struct lua_State;

    namespace hks
    {
        class InternString;
        class StructInst;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct HksClosure;

        enum Metamethod
        {
            M_MODE = 0,
            M_INDEX = 1,
            M_NEWINDEX = 2,
            M_ADD = 3,
            M_SUB = 4,
            M_MUL = 5,
            M_DIV = 6,
            M_MOD = 7,
            M_POW = 8,
            M_CONCAT = 9,
            M_LEN = 10,
            M_UNM = 11,
            M_LE = 12,
            M_EQ = 13,
            M_LT = 14,
            M_GC = 15,
            M_CALL = 0x10,
            M_VIZ = 0x11,
            M_SELF = 0x12,
            N_METAMETHODS = 0x13
        };

        class ChunkHeader
        {
        public:
            uint64_t m_flags;
            ChunkHeader* m_next;
        };

        class StructSlot
        {
        public:
            InternString* m_name;
            unsigned short m_protoIndex;
            unsigned char m_type;
            unsigned int m_specialSlot;
            unsigned char m_slotIndex;
            unsigned char m_slotPosIndex;
        };

        class StructProto
        {
        public:
            const StructSlot* findSlot(InternString* name) const
            {
                for (size_t i = 0; i < m_slotsSize; ++i)
                {
                    if (m_slots[i].m_name == name)
                        return &m_slots[i];
                }
                return 0;
            }

            size_t m_slotsSize;
            int m_hasMeta;
            int m_hasBacking;
            int m_isForward;
            unsigned short m_protoIndex;
            InternString* m_name;
            StructSlot m_slots[1];
        };
    }

    union HksValue
    {
        hks::cclosure* cClosure;
        hks::HksClosure* closure;
        hks::UserData* userData;
        hks::HashTable* table;
        hks::StructInst* tstruct;
        hks::InternString* str;
        lua_State* thread;
        void* ptr;
        float number;
        unsigned int native;
        int boolean;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    namespace hks
    {
        struct HashTable
        {
            HksObject getByString(HksObject name) const;
        };

        class StructInst : public ChunkHeader
        {
        public:
            const StructProto* getProto() const
            {
                return static_cast<const StructProto*>(m_slotStorage[1].ptr);
            }

            HashTable* getBackTable() const
            {
                return m_slotStorage[3].table;
            }

            unsigned int getValueTypePosOffset(size_t index) const
            {
                // Q14: mask the low three bits of the register index to address
                // the block's tag byte directly.
                return reinterpret_cast<const unsigned char*>(&m_slotStorage[index & ~static_cast<size_t>(7)])[index & 7] & 0xf;
            }

            HksObject getPosOffset(size_t index) const
            {
                HksObject result;
                result.t = getValueTypePosOffset(index);
                result.v = m_slotStorage[index];
                return result;
            }

            HksObject getByString(const StructProto* proto, HksObject key) const
            {
                // Q14: copy getPosOffset through a local result to match the
                // stack-slot transfer before writing the hidden return slot.
                HksObject result;
                const StructSlot* slot = proto->findSlot(key.v.str);
                if (slot)
                {
                    result = getPosOffset(slot->m_slotPosIndex);
                    return result;
                }
                HashTable* backTable = getBackTable();
                if (backTable)
                    return backTable->getByString(key);
                return hkbInternal_hks_NilValue;
            }

            HksValue m_slotStorage[2];
        };

        class StaticStringCache
        {
        public:
            HksObject getRegister(int index) const
            {
                return m_objects[index];
            }

            HksObject m_objects[41];
        };

        struct HksGlobal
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
            uint64_t unk88;
            uint64_t unk90;
            uint64_t unk98;
            uint64_t unkA0;
            uint64_t unkA8;
            uint64_t unkB0;
            uint64_t unkB8;
            uint64_t unkC0;
            uint64_t unkC8;
            uint64_t unkD0;
            uint64_t unkD8;
            uint64_t unkE0;
            uint64_t unkE8;
            uint64_t unkF0;
            uint64_t unkF8;
            uint64_t unk100;
            uint64_t unk108;
            uint64_t unk110;
            uint64_t unk118;
            uint64_t unk120;
            uint64_t unk128;
            uint64_t unk130;
            uint64_t unk138;
            uint64_t unk140;
            uint64_t unk148;
            uint64_t unk150;
            uint64_t unk158;
            uint64_t unk160;
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            uint64_t unk1D0;
            uint64_t unk1D8;
            uint64_t unk1E0;
            uint64_t unk1E8;
            uint64_t unk1F0;
            uint64_t unk1F8;
            uint64_t unk200;
            StaticStringCache m_staticStringCache;
        };

        HksObject HKS_METATABLE_GET(const lua_State* s, StructInst* mt, Metamethod m);
    }

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
    };

    // src: PC_PDB_2019 0x141a07300
    HksObject hks::HKS_METATABLE_GET(const lua_State* s, hks::StructInst* mt, hks::Metamethod m)
    {
        // Q14: bind key and proto to locals before calling getByString so
        // proto->m_slotsSize schedules before the key stack copy while keeping
        // the original register allocation.
        HksObject key = s->m_global->m_staticStringCache.getRegister(m);
        const hks::StructProto* proto = mt->getProto();
        return mt->getByString(proto, key);
    }
}
}   // namespace ns_hkbInternal_hks_HKS_METATABLE_GET_StructInst

// @f4 0x141a07420  Havok/script/vm/virtualmachine/kernel/CallStack.cpp:124
namespace ns_hkbInternal_hks_CallStack_grow {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?grow@CallStack@hks@hkbInternal@@AEAAXPEAUlua_State@3@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal { namespace hks {
	enum AllocTypes {};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		struct ActivationRecord
		{
			hkbInternal::HksObject* m_base;
			const hkbInternal::hksInstruction* m_returnAddress;
			short m_tailCallDepth;
			short m_numVarargs;
			int m_numExpectedReturns;
		};
	private:
		void grow(hkbInternal::lua_State * s);
	public:
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	struct HksCompilerSettings
	{
		enum BytecodeSharingFormat {};
		enum IntLiteralOptions {};
		int m_emitStructCode;
		const char** m_stripNames;
		int m_emitGlobalMemoization;
		int _m_isHksGlobalMemoTestingMode;
		hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
		hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
		void* m_debugMap;
	};
}
namespace hkbInternal { namespace hks {
	class ChunkList
	{
	public:
		hkbInternal::hks::ChunkHeader m_head;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights
	{
		int m_removeString;
		int m_finalizeUserdataNoMM;
		int m_finalizeUserdataGcMM;
		int m_cleanCoroutine;
		int m_removeWeak;
		int m_markObject;
		int m_traverseString;
		int m_traverseUserdata;
		int m_traverseCoroutine;
		int m_traverseWeakTable;
		int m_freeChunk;
		int m_sweepTraverse;
	};
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector
	{
	public:
		struct GreyStack;
		struct RemarkStack;
		struct ResumeStack;
		struct WeakStack;
		struct ResumeStack
		{
			hkbInternal::hks::ResumeData_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		struct GreyStack
		{
			hkbInternal::HksObject* m_storage;
			unsigned __int64 m_numEntries;
			unsigned __int64 m_numAllocated;
		};
		struct RemarkStack
		{
			hkbInternal::hks::HashTable** m_storage;
			unsigned __int64 m_numAllocated;
			unsigned __int64 m_numEntries;
		};
		struct WeakStack
		{
			hkbInternal::hks::WeakStack_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		int m_target;
		int m_stepsLeft;
		int m_stepLimit;
		hkbInternal::hks::HksGcWeights m_costs;
		int m_unit;
		_SETJMP_FLOAT128 (*m_jumpPoint)[16];
		hkbInternal::lua_State* m_mainState;
		hkbInternal::lua_State* m_finalizerState;
		hkbInternal::hks::MemoryManager* m_memory;
		int m_phase;
		hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;
		hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;
		hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;
		hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;
		int m_finalizing;
		hkbInternal::HksObject m_safeTableValue;
		hkbInternal::lua_State* m_startOfStateStackList;
		hkbInternal::lua_State* m_endOfStateStackList;
		hkbInternal::lua_State* m_currentState;
		hkbInternal::HksObject m_safeValue;
		void* m_compiler;
		void* m_bytecodeReader;
		void* m_bytecodeWriter;
		int m_pauseMultiplier;
		int m_stepMultiplier;
		bool m_stopped;
		void* m_gcPolicy;
		unsigned __int64 m_pauseTriggerMemoryUsage;
		int m_stepTriggerCountdown;
		unsigned int m_stringTableIndex;
		unsigned int m_stringTableSize;
		hkbInternal::hks::UserData* m_lastBlackUD;
		hkbInternal::hks::UserData* m_activeUD;
	};
}}
namespace hkbInternal { namespace hks {
	class MemoryManager
	{
	public:
		enum ChunkColor {};
		void release(void * unused, unsigned __int64 size, hkbInternal::hks::AllocTypes AllocType);
		void* m_allocator;
		void* m_allocatorUd;
		hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;
		unsigned __int64 m_used;
		unsigned __int64 m_highwatermark;
		hkbInternal::hks::ChunkList m_allocationList;
		hkbInternal::hks::ChunkList m_sweepList;
		hkbInternal::hks::ChunkHeader* m_lastKeptChunk;
		hkbInternal::lua_State* m_state;
	};
}}
namespace hkbInternal { namespace hks {
	struct ProtoList
	{
		hkbInternal::hks::StructProto** m_protoList;
		unsigned short m_protoSize;
		unsigned short m_protoAllocSize;
	};
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData
	{
		struct Stats;
		struct Stats
		{
			unsigned __int64 hksTime;
			unsigned __int64 callbackTime;
			unsigned __int64 gcTime;
			unsigned __int64 cFinalizerTime;
			unsigned __int64 compilerTime;
			unsigned int hkssTimeSamples;
			unsigned int callbackTimeSamples;
			unsigned int gcTimeSamples;
			unsigned int compilerTimeSamples;
			unsigned int num_newuserdata;
			unsigned int num_tablerehash;
			unsigned int num_pushstring;
			unsigned int num_pushcfunction;
			unsigned int num_newtables;
		};
		__int64 stackDepth;
		__int64 callbackDepth;
		unsigned __int64 lastTimer;
		hkbInternal::hks::RuntimeProfileData::Stats frameStats;
		unsigned __int64 gcStartTime;
		unsigned __int64 finalizerStartTime;
		unsigned __int64 compilerStartTime;
		unsigned __int64 compilerStartGCTime;
		unsigned __int64 compilerStartGCFinalizerTime;
		unsigned __int64 compilerCallbackStartTime;
		__int64 compilerDepth;
		void* outFile;
		hkbInternal::lua_State* rootState;
	};
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache
	{
	public:
		hkbInternal::HksObject m_objects[41];
	};
}}
namespace hkbInternal { namespace hks {
	class StringTable
	{
	public:
		hkbInternal::hks::InternString** m_data;
		unsigned int m_count;
		unsigned int m_mask;
		hkbInternal::hks::StringPinner* m_pinnedStrings;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal
	{
		hkbInternal::hks::MemoryManager m_memory;
		hkbInternal::hks::GarbageCollector m_collector;
		hkbInternal::hks::StringTable m_stringTable;
		hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;
		unsigned int m_tableVersionInitializer;
		hkbInternal::HksObject m_registry;
		hkbInternal::hks::ProtoList m_protoList;
		hkbInternal::hks::HashTable* m_structProtoByName;
		hkbInternal::hks::ChunkList m_userDataList;
		hkbInternal::lua_State* m_root;
		hkbInternal::hks::StaticStringCache m_staticStringCache;
		hkbInternal::hks::DebugInstance* m_debugger;
		void* m_profiler;
		hkbInternal::hks::RuntimeProfileData m_runProfilerData;
		hkbInternal::HksCompilerSettings m_compilerSettings;
		void* m_panicFunction;
		hkbInternal::LuaPlus::LuaObject* m_luaplusObjectList;
		int m_heapAssertionFrequency;
		int m_heapAssertionCount;
		void* m_logFunction;
		hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;
	};
}}
namespace hkbInternal { namespace hks {
	void * getMemoryNoHeader(hkbInternal::lua_State * s, unsigned __int64 size, hkbInternal::hks::AllocTypes allocType);
}}
// ref: Lua 5.1.5 ldo.c luaD_growstack (MIT), the base of Havok Script
void hkbInternal::hks::CallStack::grow(hkbInternal::lua_State * s)
{
    int used = (int)(m_current - m_records) + 1;
    unsigned __int64 oldBytes = m_records == 0 ? 0 : (unsigned __int64)(m_lastrecord - m_records) * sizeof(ActivationRecord);
    int newCount = used * 2;
    m_lastrecord = m_records;
    ActivationRecord* recs = (ActivationRecord*)hkbInternal::hks::getMemoryNoHeader(s, (unsigned __int64)newCount * sizeof(ActivationRecord), (hkbInternal::hks::AllocTypes)16);
    ActivationRecord* old = m_records;
    memcpy(recs, old, (__int64)used * sizeof(ActivationRecord));
    m_records = recs;
    m_lastrecord = recs + newCount;
    m_current = recs + (used - 1);
    s->m_global->m_memory.release(old, oldBytes, (hkbInternal::hks::AllocTypes)16);
}
}   // namespace ns_hkbInternal_hks_CallStack_grow

// @f4 0x141a07540  Havok/script/vm/virtualmachine/kernel/CallStack.cpp:33
namespace ns_hkbInternal_hks_CallStack_createArgTable {
namespace hkbInternal {

struct lua_State;

union HksValue
{
    void* ptr;
    float number;
};

struct HksObject
{
    unsigned int t;         // 0x00
    HksValue v;             // 0x08
};

namespace hks {

struct HksClosure;

struct HksGlobal
{
    char pad00[0x348];
    HksObject argCountKey;  // 0x348
};

struct HashTable
{
    static HashTable* Create(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    void arrayInserts(lua_State* s, unsigned int start, unsigned int count, HksObject* values);
    void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);
};

}

struct lua_State
{
    char pad00[0x10];
    hks::HksGlobal* m_global;   // 0x10
};

namespace hks {

struct ActivationRecord
{
    char pad00[0x12];
    short numArgs;              // 0x12
};

class CallStack
{
public:
    void createArgTable(lua_State* s, HksClosure* closure, HksObject* destination, HksObject* args);

    ActivationRecord* m_records;        // 0x00
    ActivationRecord* m_lastrecord;     // 0x08
    ActivationRecord* m_current;        // 0x10
};

// src: PC_PDB_2019 0x141a07540
void CallStack::createArgTable(lua_State* s, HksClosure* closure, HksObject* destination, HksObject* args)
{
    int n = m_current->numArgs;
    HashTable* table = HashTable::Create(s, n, 1);
    destination->t = 5;
    destination->v.ptr = table;
    HksObject count;
    count.t = 3;
    count.v.number = (float)n;
    table->tableInsert(s, &s->m_global->argCountKey, &count);
    table->arrayInserts(s, 1, n, args);
}

}
}
}   // namespace ns_hkbInternal_hks_CallStack_createArgTable

// @f4 0x141a075f0  Havok/script/vm/virtualmachine/kernel/CallStack.cpp:108
namespace ns_hkbInternal_hks_CallStack_init {
// src: PC_PDB_2019 0x141a075f0
struct lua_State;
struct ActivationRecord { char pad[0x18]; };
struct CallStack {
  ActivationRecord* m_records;
  ActivationRecord* m_lastrecord;
  ActivationRecord* m_current;
  const void* m_current_lua_pc;
  const void* m_x20;
  int m_y28;
    void init(lua_State* callingState);
};
void* hkbInternal_hks_getMemoryNoHeader(lua_State* L, unsigned long long size, int type);
void CallStack::init(lua_State* callingState)
{
  void* mem = hkbInternal_hks_getMemoryNoHeader(callingState, 0xc0, hkbInternal::hks::Alloc_State_CallStack);
  m_y28 = -2;
  m_records = (ActivationRecord*)mem;
  m_lastrecord = m_records + 8;
  m_current = m_records - 1;
}
}   // namespace ns_hkbInternal_hks_CallStack_init

// @f4 0x141a07640  Havok/script/vm/virtualmachine/kernel/CallStack.cpp:22
namespace ns_hkbInternal_hks_CallStack_initApiStack {
struct Object;
struct lua_State;

struct Object
{
    uint8_t pad0[0x320];
    unsigned char m320; // +0x320
};

struct lua_State
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
};

Object* hkbInternal_hks_getMemoryNoHeader(void*, uint32_t, int);
void memset_2(Object*, unsigned int, int);

void hkbInternal_hks_CallStack_initApiStack(void* apArg1, void* __restrict callingState, lua_State* newState)
{
    Object* result;
    result = (Object*)(hkbInternal_hks_getMemoryNoHeader(callingState, 0x370, hkbInternal::hks::Alloc_State_APIStack));
    memset_2(result, 0, 0x370);
    newState->m50 = result;
    newState->m48 = result;
    newState->m58 = &result->m320;
    newState->m60 = result;
}
}   // namespace ns_hkbInternal_hks_CallStack_initApiStack

// @f4 0x141a076a0  Havok/script/vm/virtualmachine/kernel/CallStack.cpp:54
namespace ns_hkbInternal_hks_CallStack_growApiStack {
namespace hkbInternal {

struct HksObject {
    uint64_t t;
    uint64_t v;
};

struct lua_State;

namespace hks {

enum AllocTypes {
    ALLOC_API_STACK = 0x0F
};

extern "C" void* hkbInternal_hks_getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);
extern "C" void hkbInternal_hks_MemoryManager_release(void* self, void* ptr, size_t size, AllocTypes type);
extern "C" void* memcpy_2(void* dst, const void* src, size_t size);
extern "C" void* memset_2(void* dst, int value, size_t size);

struct HksGlobal {
    uint8_t pad00[0x10];
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    union { HksObject* alloc_top; HksObject* volatile vol_alloc_top; };
    HksObject* bottom;
};

struct UpValue {
    uint8_t pad00[0x20];
    HksObject* m_value;
    UpValue* m_next;
};

class CallStack {
public:
    struct ActivationRecord {
        HksObject* m_base;
        uint64_t field08;
        uint64_t field10;
    };

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const void* m_current_lua_pc;
    const void* m_hook_return_addr;
    int m_hook_level;

    void growApiStack(lua_State* s, int extra);
};

}

struct lua_State {
    uint8_t pad00[0x10];
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
};

namespace hks {

// src: PC_PDB_2019 0x141a076a0
void CallStack::growApiStack(lua_State* s, int extra) {
    int newCount = static_cast<int>((s->m_apistack.alloc_top - s->m_apistack.bottom) * 2 + 5) + extra;
    size_t newBytes = static_cast<size_t>(static_cast<int64_t>(newCount)) * sizeof(HksObject);
    HksObject* newStack = static_cast<HksObject*>(hkbInternal_hks_getMemoryNoHeader(s, newBytes, ALLOC_API_STACK));

    if (s->m_apistack.top + extra <= s->m_apistack.alloc_top) {
        hkbInternal_hks_MemoryManager_release(s->m_global, newStack, newBytes, ALLOC_API_STACK);
        return;
    }

    HksObject* oldBottom = s->m_apistack.bottom;
    int baseOffset = static_cast<int>(s->m_apistack.base - oldBottom);
    int topOffset = static_cast<int>(s->m_apistack.top - oldBottom);
    unsigned int oldBytes = (oldBottom == NULL)
        ? 0
        : static_cast<unsigned int>((static_cast<int>(s->m_apistack.vol_alloc_top - oldBottom) + 5) * sizeof(HksObject));

    memcpy_2(newStack, oldBottom, oldBytes);
    memset_2(reinterpret_cast<char*>(newStack) + oldBytes, 0, newBytes - oldBytes);

    for (ptrdiff_t i = static_cast<int>(m_current - m_records); i > -1; --i) {
        m_records[i].m_base = newStack + (m_records[i].m_base - oldBottom);
    }

    for (UpValue* uv = s->pending; uv != NULL; uv = uv->m_next) {
        uv->m_value = newStack + static_cast<int>(uv->m_value - oldBottom);
    }

    s->m_apistack.bottom = newStack;
    s->m_apistack.alloc_top = newStack + (static_cast<int64_t>(newCount) - 5);
    s->m_apistack.base = newStack + baseOffset;
    s->m_apistack.top = newStack + topOffset;
    hkbInternal_hks_MemoryManager_release(s->m_global, oldBottom, oldBytes, ALLOC_API_STACK);
}

}
}
}   // namespace ns_hkbInternal_hks_CallStack_growApiStack

// @f4 0x141a07880  Havok/script/vm/virtualmachine/kernel/CallStack.cpp:147
extern void hkbInternal_hks_closePendingUpvalues(uint64_t, uint64_t);

void hkbInternal_hks_CallStack_recoverFromError(int64_t *self,uint64_t s,int level,uint64_t baseptr)
{
  hkbInternal_hks_closePendingUpvalues((uint64_t)(s), (uint64_t)(baseptr));
  self[2] = *self + (int64_t)level * 0x18;
  return;
}

// @f4 0x141a078c0  Havok/script/vm/virtualmachine/kernel/CallStack.cpp:266
namespace ns_hkbInternal_hks_CallStack_functionTailCall {
namespace hkbInternal {
struct lua_State;
struct hksInstruction;
namespace hks {
struct HksClosure;
}
struct HksObject {
  unsigned t;
  union {
    hks::HksClosure *closure;
    size_t bits;
  } v;
};

namespace hks {
struct HksClosure {
  char gcHeader[16];
  void *m_method, *m_env;
  unsigned char m_mayHaveUpvalues;
  enum MethodFlags { Vararg = 2, NeedsArgTable = 4 };
  struct MethodCache {
    unsigned char consts[8], inst[8];
    // The cache starts at an odd offset in the closure.
    unsigned char m_numRegisters[2], m_flags, num_params;
    unsigned short registers() const {
      unsigned short count;
      memcpy(&count, m_numRegisters, sizeof(count));
      return count;
    }
  } m_cache;
};
struct ApiStack {
  HksObject *top, *base, *alloc_top, *bottom;
};
class CallStack {
  struct ActivationRecord {
    HksObject *m_base;
    const hksInstruction *m_returnAddress;
    short m_tailCallDepth, m_numVarargs;
    int m_numExpectedReturns;
  };
  ActivationRecord *m_records, *m_lastrecord, *m_current;
  const hksInstruction *m_current_lua_pc, *m_hook_return_addr;
  int m_hook_level;
  __forceinline HksObject *adjustLuaParams(lua_State *, HksClosure *,
                                           HksObject *, HksObject *);
  void createArgTable(lua_State *, HksClosure *, HksObject *, HksObject *);

public:
  void growApiStack(lua_State *, int);
  void functionTailCall(lua_State *s, HksObject *function, HksObject *arg_end);
};
}
struct lua_State {
  char gcHeader[16];
  void *m_global;
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
};
namespace ktl {
template <class T> void krotate(T *, int, int);
}
namespace hks {
__forceinline HksObject *CallStack::adjustLuaParams(lua_State *s,
                                                    HksClosure *closure,
                                                    HksObject *args,
                                                    HksObject *top) {
  int numParams = closure->m_cache.num_params;
  int registers = closure->m_cache.registers();
  ptrdiff_t size = top - args;
  HksObject *required = top + registers + 1;
  if (required > s->m_apistack.alloc_top) {
    ptrdiff_t argsOffset = args - s->m_apistack.bottom;
    ptrdiff_t topOffset = top - s->m_apistack.bottom;
    growApiStack(s, int(required - s->m_apistack.top));
    args = s->m_apistack.bottom + argsOffset;
    top = s->m_apistack.bottom + topOffset;
  }
  HksObject *base = args + 1;
  if (closure->m_cache.m_flags & HksClosure::Vararg) {
    int extra = int(top - numParams - base);
    extra = extra > 0 ? extra : 0;
    if (extra) {
      m_current->m_numVarargs = short(extra);
      ktl::krotate(args, int(size), extra);
      base += extra;
    }
    if (closure->m_cache.m_flags & HksClosure::NeedsArgTable)
      createArgTable(s, closure, base + numParams, args);
    else
      base[numParams].t = 0;
  }
  s->m_apistack.base = base;
  HksObject *last = base + numParams;
  for (; top < last; ++top)
    top->t = 0;
  s->m_apistack.top = base + registers;
  return base;
}
// src: PC_PDB_2019 0x141a078c0
void CallStack::functionTailCall(lua_State *s, HksObject *function,
                                 HksObject *arg_end) {
  ActivationRecord *record = m_current;
  HksClosure *closure = function->v.closure;
  HksObject *base = s->m_apistack.base - record->m_numVarargs;
  ++record->m_tailCallDepth;
  record->m_numVarargs = 0;
  HksObject *args = base - 1;
  HksObject *top = base - 1;
  while (function != arg_end) {
    *top = *function;
    ++function;
    ++top;
  }
  s->m_apistack.base = base;
  adjustLuaParams(s, closure, args, top);
}
}
}
}   // namespace ns_hkbInternal_hks_CallStack_functionTailCall

// @f4 0x141a07a90  Havok/script/vm/virtualmachine/kernel/CallStack.cpp:164
namespace ns_hkbInternal_hks_CallStack_getBase {
uint64_t hkbInternal_hks_CallStack_getBase(int64_t *self,int64_t s,int level)
{
  if (level == (int)((*(int64_t *)(s + 0x28) - *(int64_t *)(s + 0x18)) / 0x18)) {
    return *(uint64_t *)(s + 0x50);
  }
  return *(uint64_t *)(*self + ((int64_t)level + 1) * 0x18);
}
}   // namespace ns_hkbInternal_hks_CallStack_getBase

// @f4 0x141a07ae0  Havok/script/vm/virtualmachine/kernel/CallStack.cpp:180
extern uint64_t hkbInternal_hks_CallStack_getBase(uint64_t, uint64_t, uint32_t);

int64_t hkbInternal_hks_CallStack_getTop(int64_t *self,int64_t s,int level)
{
  int64_t base;

  if (level == (int)((*(int64_t *)(s + 0x28) - *(int64_t *)(s + 0x18)) / 0x18)) {
    return *(int64_t *)(s + 0x48);
  }
  base = hkbInternal_hks_CallStack_getBase((uint64_t)(self), (uint64_t)(s), (uint32_t)(level + 1));
  return base + ((int64_t)*(short *)(*self + 0x12 + (int64_t)level * 0x18) + 1) * -0x10;
}

// @f4 0x141a07b60  Havok/script/vm/virtualmachine/kernel/CallStack.cpp:199
namespace ns_hkbInternal_hks_CallStack_getFunction {
namespace hkbInternal { namespace hks {

struct lua_State;   // src: PDB 1.10.155
struct HksObject;   // src: PDB 1.10.155

extern "C" HksObject* hkbInternal_hks_CallStack_getBase(void* self, lua_State* state, int level);

// CallStack::getFunction  // src: PDB 1.10.155
HksObject* getFunction(void* self, lua_State* s, int level)
{
    return (HksObject*)((char*)hkbInternal_hks_CallStack_getBase(self, s, level) - 16);
}

} }
}   // namespace ns_hkbInternal_hks_CallStack_getFunction

// @f4 0x141a07b80  Havok/script/vm/virtualmachine/kernel/CallStack.cpp:207
namespace ns_hkbInternal_hks_CallStack_isLua {
struct Object;

struct Object
{
    int m0; // +0x0
};

Object* hkbInternal_hks_CallStack_getFunction();

bool hkbInternal_hks_CallStack_isLua()
{
    return ((hkbInternal_hks_CallStack_getFunction()->m0 & 0xf) == 9);
}
}   // namespace ns_hkbInternal_hks_CallStack_isLua

// @f4 0x141a07ba0  Havok/script/vm/virtualmachine/kernel/CallStack.cpp:212
namespace ns_hkbInternal_hks_CallStack_getLuaFunction {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

Object* hkbInternal_hks_CallStack_getFunction();

void* hkbInternal_hks_CallStack_getLuaFunction()
{
    return hkbInternal_hks_CallStack_getFunction()->m8;
}
}   // namespace ns_hkbInternal_hks_CallStack_getLuaFunction

// @f4 0x141a07bc0  Havok/script/vm/virtualmachine/kernel/CallStack.cpp:218
namespace ns_hkbInternal_hks_CallStack_getTailCallDepth {
struct ActivationRecord
{
    uint64_t unk00;
    uint64_t unk08;
    int16_t value;
};

struct CallStack
{
    ActivationRecord* entries;
    int getTailCallDepth(int index);
};

int CallStack::getTailCallDepth(int level)
{
    return entries[level].value;
}
}   // namespace ns_hkbInternal_hks_CallStack_getTailCallDepth

// @f4 0x141a07be0  Havok/script/vm/virtualmachine/kernel/CallStack.cpp:224
namespace ns_hkbInternal_hks_CallStack_getPC {
extern uint64_t hkbInternal_hks_CallStack_isLua(uint64_t, uint64_t, uint32_t);
extern uint64_t hkbInternal_hks_CallStack_getLuaFunction(uint64_t, uint64_t, uint32_t);

int64_t hkbInternal_hks_CallStack_getPC(int64_t *self,int64_t s,int level)
{
  int64_t value1;
  char isLua;
  int64_t luaFunction;

  isLua = (char)hkbInternal_hks_CallStack_isLua((uint64_t)(self), (uint64_t)(s), (uint32_t)(level));
  if ((isLua != '\0') && (level != -1)) {
    if (level == (int)self[5]) {
      return self[4];
    }
    if (level == (int)((self[2] - *self) / 0x18)) {
      return self[3];
    }
    value1 = *(int64_t *)(*self + 0x20 + (int64_t)level * 0x18);
    if (value1 != 0) {
      luaFunction = hkbInternal_hks_CallStack_getLuaFunction((uint64_t)(s + 0x18), (uint64_t)(s), (uint32_t)(level));
      if (value1 == *(int64_t *)(*(int64_t *)(luaFunction + 0x10) + 0x20)) {
        return value1;
      }
      return value1 + -4;
    }
  }
  return 0;
}
}   // namespace ns_hkbInternal_hks_CallStack_getPC

// @f4 0x141a07cd0  Havok/script/vm/virtualmachine/kernel/CallStack.cpp:294
namespace ns_hkbInternal_hks_CallStack_containsAnyLua {
struct CallStack
{
    void* begin;
    void* unk08;
    void* end;
    bool containsAnyLua(void* item);
};

bool hkbInternal_hks_CallStack_isLua(CallStack* container, void* item, uint32_t index);

bool CallStack::containsAnyLua(void* s)
{
    int64_t count = ((char*)end - (char*)begin) / 24;
    int index = (int)count;
    if (index >= 0)
    {
        do
        {
            if (hkbInternal_hks_CallStack_isLua(this, s, (uint32_t)index))
                return true;
            --index;
        } while (index >= 0);
    }
    return false;
}
}   // namespace ns_hkbInternal_hks_CallStack_containsAnyLua

// @f4 0x141a07d50  Havok/script/vm/virtualmachine/kernel/UpValue.cpp:19
namespace ns_hkbInternal_hks_UpValue_close {
namespace hkbInternal
{
    union HksValue
    {
        void* ptr;
        float number;
        int boolean;
    };

    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State;

    namespace hks
    {
        class GenericChunkHeader
        {
        public:
            GenericChunkHeader* m_next;
            size_t m_flags;
        };

        struct HksGcWeights
        {
            int m_weight0;
            int m_weight1;
            int m_weight2;
            int m_weight3;
            int m_weight4;
            int m_weight5;
            int m_weight6;
            int m_weight7;
            int m_weight8;
            int m_weight9;
            int m_weight10;
            int m_weight11;
        };

        class MemoryManager;

        class GarbageCollector
        {
        public:
            enum Phase
            {
                PHASE_MARK = 1
            };

            void writeBarrier(const GenericChunkHeader* chunk, const HksObject* value);

            int m_target;
            int m_stepsLeft;
            int m_stepLimit;
            HksGcWeights m_costs;
            int m_unit;
            void* m_jumpPoint;
            lua_State* m_mainState;
            lua_State* m_finalizerState;
            MemoryManager* m_memory;
            int m_phase;
        };

        struct HksGlobal
        {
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
            GarbageCollector m_collector;
        };

        class UpValue : public GenericChunkHeader
        {
        public:
            void close(lua_State* s);

            HksObject m_storage;
            HksObject* loc;
            UpValue* m_next;
        };
    }

    struct lua_State : public hks::GenericChunkHeader
    {
        hks::HksGlobal* m_global;
    };

    // Closes the upvalue: copies the value it points at into its own storage and points at that.
    // src: PC_PDB_2019 0x141a07d50
    void hks::UpValue::close(lua_State* s)
    {
        m_storage = *loc;
        loc = &m_storage;
        GarbageCollector& gc = s->m_global->m_collector;
        if (gc.m_phase == GarbageCollector::PHASE_MARK)
        {
            gc.writeBarrier(this, &m_storage);
        }
    }
}
}   // namespace ns_hkbInternal_hks_UpValue_close

// @f4 0x141a07d90  Havok/script/vm/virtualmachine/kernel/UpValue.cpp:39
namespace ns_hkbInternal_hks_closePendingUpvalues {
struct UpValue
{
    uint64_t m_flags;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t m_storage_v;
    uint64_t loc;
    UpValue* m_next;
};

struct lua_State
{
    uint8_t unk00[0x68];
    UpValue* head;
};

void hkbInternal_hks_UpValue_close(UpValue* node, lua_State* tree);

void hkbInternal_hks_closePendingUpvalues(lua_State* s, uint64_t lfp)
{
    UpValue* node = s->head;
    UpValue* prev = node;
    while (node != 0)
    {
        if (node->loc >= lfp)
        {
            hkbInternal_hks_UpValue_close(node, s);
            UpValue* head = s->head;
            if (node == head)
            {
                prev = head->m_next;
                s->head = prev;
            }
            else
            {
                prev->m_next = node->m_next;
            }
        }
        else
        {
            prev = node;
        }
        node = node->m_next;
    }
}
}   // namespace ns_hkbInternal_hks_closePendingUpvalues

// @f4 0x141a07e10  Havok/script/vm/virtualmachine/UserData.cpp:21
namespace ns_hkbInternal_hks_UserData_Create {
// hkbInternal::hks::UserData::Create  [0x141a07e10, 87 B]


struct lua_State;
struct hkEnvironment;

struct HashTable;

void* hkbInternal_hks_getMemoryNoSweep(lua_State* aplState, unsigned long long auiValue, int aiType);

namespace hkbInternal
{
	namespace hks
	{
		HashTable* GetCurrentCallingEvironment(lua_State* aplState);

		class UserData
		{
		public:
			void* m_pUnk000;        // +0x00
			UserData* m_pNext;      // +0x08
			HashTable* m_pEnv;  // +0x10
			void* m_pUnk018;        // +0x18

			static UserData* Create(lua_State* aplState, unsigned long long auiValue);
		};
	}
}

namespace hkbInternal
{
	namespace hks
	{
		UserData* UserData::Create(lua_State* s, unsigned long long size_bytes)
		{
			UserData* pData = (UserData*)hkbInternal_hks_getMemoryNoSweep(s, size_bytes + 0x20, ::hkbInternal::hks::Alloc_UserData);
			pData->m_pUnk018 = 0;
			pData->m_pEnv = GetCurrentCallingEvironment(s);
			UserData** ppHead = (UserData**)(*(char**)((char*)s + 0x10) + 0x1f8);
			pData->m_pNext = *ppHead;
			*ppHead = pData;
			return pData;
		}
	}
}
}   // namespace ns_hkbInternal_hks_UserData_Create

// @f4 0x141a07e70  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1829
extern void hkbInternal_hks_closePendingUpvalues(uint64_t, uint64_t);
extern void hkbInternal_hks_RemoveLuaPlusReferencesToCoroutine(uint64_t);

void hkbInternal_hks_GarbageCollector_processAllCoroutines(int64_t self)
{
  uint8_t *value1;
  int value2;
  uint8_t *value3;

  value3 = (uint8_t *)(*(int64_t *)(self + 0x48) + 0xb0);
  for (value1 = *(uint8_t **)value3; value1 != (uint8_t *)0x0; value1 = *(uint8_t **)(value1 + 0xb0)) {
    if ((*value1 & 1) == 0) {
      hkbInternal_hks_closePendingUpvalues((uint64_t)(value1), (uint64_t)(*(uint64_t *)(value1 + 0x60)));
      hkbInternal_hks_RemoveLuaPlusReferencesToCoroutine((uint64_t)(value1));
      *(uint64_t *)value3 = *(uint64_t *)(value1 + 0xb0);
      value2 = *(int *)(self + 0x18);
    }
    else {
      value2 = *(int *)(self + 0x2c);
      value3 = value1 + 0xb0;
    }
    *(int *)(self + 4) = *(int *)(self + 4) - value2;
  }
  return;
}

// @f4 0x141a07ef0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1407
namespace ns_hkbInternal_hks_GarbageCollector_cleanWeakTables {
// src: PC_PDB_2019 0x141a07ef0
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct HashTable;
        struct MemoryManager;
        struct cclosure;
    }

    union HksValue
    {
        hks::cclosure* cClosure;
        hks::HashTable* table;
        void* ptr;
        unsigned int native;
        float number;
        int boolean;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    namespace hks
    {
        struct cclosure
        {
            unsigned int m_flags;
        };

        struct HksGcWeights
        {
            int m_removeString;
            int m_finalizeUserdataNoMM;
            int m_finalizeUserdataGcMM;
            int m_cleanCoroutine;
            int m_removeWeak;
            int m_markObject;
            int m_traverseString;
            int m_traverseUserdata;
            int m_traverseCoroutine;
            int m_traverseWeakTable;
            int m_freeChunk;
            int m_sweepTraverse;
        };

        struct WeakStack_Entry
        {
            int m_weakness;
            HashTable* m_table;
        };

        struct GarbageCollector
        {
            struct ResumeStack
            {
                void* m_storage;
                int m_numEntries;
                unsigned int m_numAllocated;
            };

            struct GreyStack
            {
                hkbInternal::HksObject* m_storage;
                unsigned __int64 m_numEntries;
                unsigned __int64 m_numAllocated;
            };

            struct RemarkStack
            {
                HashTable** m_storage;
                unsigned __int64 m_numAllocated;
                unsigned __int64 m_numEntries;
            };

            struct WeakStack
            {
                WeakStack_Entry* m_storage;
                int m_numEntries;
                unsigned int m_numAllocated;
            };

            int m_target;
            int m_stepsLeft;
            int m_stepLimit;
            HksGcWeights m_costs;
            int m_unit;
            void* m_jumpPoint;
            hkbInternal::lua_State* m_mainState;
            hkbInternal::lua_State* m_finalizerState;
            MemoryManager* m_memory;
            int m_phase;
            ResumeStack m_resumeStack;
            GreyStack m_greyStack;
            RemarkStack m_remarkStack;
            WeakStack m_weakStack;

            void Resume();   // keeps the layout visible; not defined here

        private:
            void cleanWeakTables();
        };

        hkbInternal::HksObject* hkbInternal_hks_HashTable_getNext(HashTable* table, hkbInternal::HksObject* value, hkbInternal::HksObject* key);
        void hkbInternal_hks_HashTable_tableInsert(HashTable* table, hkbInternal::lua_State* state, const hkbInternal::HksObject* key, const hkbInternal::HksObject* value);
    }
}

extern hkbInternal::HksObject hkbInternal_hks_NilValue;

// src: reasoned
static inline bool isNilObject(hkbInternal::HksObject object)
{
    return (object.t & 0xF) == 0;
}


// src: PC_PDB_2019 0x141a07ef0
void hkbInternal::hks::GarbageCollector::cleanWeakTables()
{
    hkbInternal::HksObject key;
    hkbInternal::HksObject nilValue = hkbInternal_hks_NilValue;

    for (int i = 0; i < m_weakStack.m_numEntries; ++i)
    {
        WeakStack_Entry& weakTable = m_weakStack.m_storage[i];
        HashTable* table = weakTable.m_table;
        int weakness = weakTable.m_weakness;

        key = hkbInternal_hks_NilValue;

        hkbInternal::HksObject value;
        hkbInternal::HksObject entry = *hkbInternal_hks_HashTable_getNext(table, &value, &key);
        while (!isNilObject(entry))
        {
            unsigned int type = key.t & 0xF;
            if (((type - 5) & 0xFFFFFFF8) == 0 && type != 11 && (weakness & 2) != 0 && (key.v.cClosure->m_flags & 1) == 0)
            {
                hkbInternal_hks_HashTable_tableInsert(table, m_mainState, &key, &nilValue);
                m_stepsLeft -= m_costs.m_removeWeak;
            }

            type = entry.t & 0xF;
            if (((type - 5) & 0xFFFFFFF8) == 0 && type != 11 && (weakness & 1) != 0 && (entry.v.cClosure->m_flags & 1) == 0)
            {
                hkbInternal_hks_HashTable_tableInsert(table, m_mainState, &key, &nilValue);
                m_stepsLeft -= m_costs.m_removeWeak;
            }

            hkbInternal::HksObject next;
            entry = *hkbInternal_hks_HashTable_getNext(table, &next, &key);
        }

        m_stepsLeft -= m_costs.m_traverseWeakTable;
    }

    m_weakStack.m_numEntries = 0;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_cleanWeakTables

// @f4 0x141a080b0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1515
namespace ns_hkbInternal_hks_GarbageCollector_processInternList {
namespace hkbInternal {

struct HksObject
{
    unsigned int t;
    union { void* ptr; double n; } v;
};

namespace hks {

struct VisitData_Header;
struct StringEntry
{
    unsigned __int64 m_flags;       // 0x00
    unsigned __int64 m_header;      // 0x08

    bool IsFlagged() const { return ((unsigned int)m_flags & 1) != 0; }
    bool IsMarkedBit() const { return (m_header >> 62) & 1; }
};

struct StringTable;
}

struct lua_State;

namespace hks {

struct StringTable
{
    StringEntry** m_table;          // 0x00
    char pad08[4];
    unsigned int m_mask;            // 0x0c
    unsigned int removeItem(lua_State* L, unsigned int index);
};

}

struct GlobalState
{
    char pad00[0x1a8];
    hks::StringTable m_stringTable; // 0x1a8
};

struct lua_State
{
    char pad00[0x10];
    GlobalState* m_global;          // 0x10
};

namespace hks {

struct HksGcWeights
{
    int w0;                         // 0x0c
    char pad[0x18 - 4];
    int w6;                         // 0x24
    char pad2[0x30 - 0x18 - 4];
};

class GarbageCollector
{
public:
    void processInternList();
private:
    __declspec(noreturn) void yield(VisitData_Header* h);

    int m_target;                   // 0x00
    int m_stepsLeft;                // 0x04
    int m_stepLimit;                // 0x08
    HksGcWeights m_costs;           // 0x0c
    int m_unit;                     // 0x3c
    char pad40[8];
    lua_State* m_mainState;         // 0x48
    char pad50[0x134 - 0x50];
    unsigned int m_stringTableIndex;// 0x134
    unsigned int m_stringTableSize; // 0x138
};

// src: PC_PDB_2019 0x141a080b0
void GarbageCollector::processInternList()
{
    lua_State* L = m_mainState;
    StringTable& table = L->m_global->m_stringTable;
    unsigned int size = table.m_mask + 1;
    if (size != m_stringTableSize)
    {
        m_stringTableSize = size;
        m_stringTableIndex = 0;
    }
    unsigned int index = m_stringTableIndex;
    int stepsLeft = m_stepsLeft;
    while (index < size)
    {
        StringEntry* e = table.m_table[table.m_mask & index];
        if (!e || (e->m_header & 0x8000000000000000ULL))
        {
            index++;
            continue;
        }
        if (!e->IsFlagged() && !e->IsMarkedBit())
        {
            index = table.removeItem(L, index);
            stepsLeft -= m_costs.w0;
        }
        else
        {
            e->m_flags &= ~1ULL;
            index++;
        }
        stepsLeft -= m_costs.w6;
        m_stringTableIndex = index;
        if (stepsLeft < m_target)
            yield(0);
    }
    m_stepsLeft = stepsLeft;
    m_stringTableIndex = 0;
}

}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_processInternList

// @f4 0x141a081b0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1578
namespace ns_hkbInternal_hks_GarbageCollector_finalize {
namespace hkbInternal {

struct HksObject
{
    unsigned int t;         // 0x00
    union
    {
        void* ptr;
        double n;
    } v;                    // 0x08
};

struct lua_State;

namespace hks {

struct Metatable;
enum Metamethod { MM_GC = 15 };

struct ChunkHeader { char pad[16]; };

struct UserData : public ChunkHeader
{
    void* m_env;            // 0x10
    Metatable* m_meta;      // 0x18
    char m_data[8];         // 0x20
};

struct ApiStack
{
    HksObject* m_top;       // 0x00
    char pad08[0x20 - 8];
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);

struct HksGcWeights
{
    int w0;
    int w1;
    int w2;
    char pad[48 - 12];
};

class GarbageCollector
{
public:
    int finalize(lua_State* s, UserData* ud);

    int m_target;           // 0x00
    int m_stepsLeft;        // 0x04
    int m_stepLimit;        // 0x08
    HksGcWeights m_costs;   // 0x0c
    int m_unit;             // 0x3c
    char pad40[8];          // 0x40
    lua_State* m_mainState; // 0x48
};

}

struct lua_State : public hks::ChunkHeader
{
    char pad10[8];
    char pad18[0x48 - 0x18];
    hks::ApiStack m_apistack;   // 0x48
};

void hksi_lua_call(lua_State* s, int nargs, int nresults);

inline bool isNil(HksObject o) { return (o.t & 0xf) == 0; }

// src: PC_PDB_2019 0x141a081b0
int hks::GarbageCollector::finalize(lua_State* s, UserData* ud)
{
    if (ud->m_meta)
    {
        HksObject gc = HKS_METATABLE_GET(m_mainState, ud->m_meta, MM_GC);
        if (!isNil(gc))
        {
            HksObject* top = s->m_apistack.m_top;
            top[0] = gc;
            HksObject self;
            self.t = 7;
            self.v.ptr = ud;
            top[1] = self;
            s->m_apistack.m_top = top + 2;
            hksi_lua_call(s, 1, 0);
            return m_costs.w2;
        }
    }
    return m_costs.w1;
}

}
}   // namespace ns_hkbInternal_hks_GarbageCollector_finalize

// @f4 0x141a08260  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1457
namespace ns_hkbInternal_hks_GarbageCollector_markMethod {
// src: PC_PDB_2019 0x141a08260  hkbInternal::hks::GarbageCollector::markMethod
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned int pad; void* v; };
namespace hks {
class InternString;
struct LocalName { InternString* name; unsigned __int64 range; };
struct DebugInfo {
    char pad0[0x18];
    unsigned int nUpvals;
    InternString** upvals;
    InternString* source;
    InternString* name;
    unsigned int nLocals;
    LocalName* locals;
};
class Method;
class GarbageCollector {
public:
    static int markMethod(Method* m);
private:
    static int markInternString(InternString* s);
};
class Method {
public:
    unsigned __int64 flags;
    char pad0[0x28 - 8];
    unsigned int nConst;
    HksObject* consts;
    unsigned int nChildren;
    Method** children;
    DebugInfo* debug;
};
int GarbageCollector::markMethod(Method* m)
{
    m->flags |= 1;
    int r = 1;
    unsigned int i;
    if (m->debug) {
        if (m->debug->source) { markInternString(m->debug->source); r = 2; }
        if (m->debug->name) { markInternString(m->debug->name); ++r; }
        for (i = 0; i < m->debug->nLocals; ++i)
            markInternString(m->debug->locals[i].name);
        r += m->debug->nLocals;
        for (i = 0; i < m->debug->nUpvals; ++i)
            markInternString(m->debug->upvals[i]);
        r += m->debug->nUpvals;
    }
    for (i = 0; i < m->nConst; ++i) {
        HksObject* o = &m->consts[i];
        if ((o->t & 0xf) == 4) {
            markInternString((InternString*)o->v);
            ++r;
        }
    }
    for (i = 0; i < m->nChildren; ++i)
        r += markMethod(m->children[i]);
    return r;
}
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markMethod

// @f4 0x141a08390  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1358
namespace ns_hkbInternal_hks_GarbageCollector_markGreyStack {
struct HksObject {
    uint64_t first;
    uint64_t* flags;
};

struct GarbageCollector {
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
    HksObject* items;
    uint64_t itemCount;
    uint64_t unk88;
    uint64_t** sorted;
    uint64_t unk98;
    uint64_t sortedCount;
    void markGreyStack(uint64_t depthCount);
};

extern "C" int hkbInternal_hks_remarkStackCompare(const void* a, const void* b);
extern "C" void (__cdecl *imp_qsort)(void* base, size_t count, size_t size, int (__cdecl *compare)(const void*, const void*));

void hkbInternal_hks_GarbageCollector_markTObject(GarbageCollector* self, HksObject* entry, int index, uint64_t param);
void hkbInternal_hks_GarbageCollector_markTable_extend(GarbageCollector* self, uint64_t* key, int index, uint64_t param);

void GarbageCollector::markGreyStack(uint64_t depthCount)
{
    if (items != nullptr)
    {
        HksObject* item = items + itemCount - 1;
        while (item >= items)
        {
            HksObject localVar;
            localVar.first = item->first;
            uint64_t* flags = item->flags;
            *flags &= ~1ULL;
            --itemCount;
            localVar.flags = flags;
            --item;
            hkbInternal_hks_GarbageCollector_markTObject(this, &localVar, 0, depthCount - 1);
        }
    }

    if (sorted != nullptr && unk98 > 0)
    {
        imp_qsort(sorted, sortedCount, 8, hkbInternal_hks_remarkStackCompare);
        uint64_t** p = sorted + sortedCount - 1;
        while (p >= sorted)
        {
            uint64_t* key = *p;
            do
            {
                --sortedCount;
                --p;
            } while (p >= sorted && *p == key);
            *key &= ~1ULL;
            hkbInternal_hks_GarbageCollector_markTable_extend(this, key, 0, depthCount - 1);
        }
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markGreyStack

// @f4 0x141a084c0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:687
namespace ns_hkbInternal_hks_GarbageCollector_markInternString {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
namespace hks
{
struct InternString
{
    uint64_t unknown000;
    uint64_t unknown008;
};
}
}

int hkbInternal_hks_GarbageCollector_markInternString(hkbInternal::hks::InternString* str)
{
    if ((str->unknown008 & 0x8000000000000000ull) == 0)
    {
        uint32_t wasUnmarked = ~(uint32_t)str->unknown000 & 1;
        str->unknown000 |= 1;
        return wasUnmarked;
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markInternString

// @f4 0x141a084f0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:711
namespace ns_hkbInternal_hks_GarbageCollector_markUserdata_extend {
namespace hkbInternal {
namespace hks {

struct HashTable;
struct Metatable;

struct ChunkHeader {
    union {
        uint64_t m_flags;
        struct {
            uint8_t m_marked : 1;
        };
    };
    uint64_t m_unk08;
};

struct UserData : ChunkHeader {
    HashTable* m_env;
    Metatable* m_meta;
    char m_data[8];
};

struct VisitData_Header {
    VisitData_Header* m_prev;
};

struct VisitData_Userdata : VisitData_Header {
    int m_type;
    UserData* m_userdata;
};

struct HksGcWeights {
    int m_weights[12];
};

class GarbageCollector {
public:
    void checkDepth(unsigned __int64 depthCount, VisitData_Header* visitData);

private:
    void markUserdata_extend(UserData* data, VisitData_Header* prev, unsigned __int64 depthCount);
    void markUserdata_common(UserData* data, VisitData_Userdata* visitData, unsigned __int64 depthCount);
    void markTable_extend(HashTable* table, VisitData_Header* prev, unsigned __int64 depthCount);
    __declspec(noreturn) void yield(VisitData_Header* visitData);

    int m_target;
    int m_stepsLeft;
    int m_stepLimit;
    HksGcWeights m_costs;
    int m_unit;
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a084f0
void hkbInternal::hks::GarbageCollector::markUserdata_extend(UserData* data, VisitData_Header* prev, unsigned __int64 depthCount)
{
    if (!data->m_marked) {
        data->m_flags |= 1;
        m_stepsLeft -= m_costs.m_weights[5];
        VisitData_Userdata visitData;
        visitData.m_prev = prev;
        visitData.m_type = 7;
        visitData.m_userdata = data;
        if (data->m_env != NULL) {
            markTable_extend(data->m_env, &visitData, depthCount - 1);
        }
        if (m_stepsLeft < m_target) {
            yield(&visitData);
        }
        checkDepth(depthCount, &visitData);
        markUserdata_common(data, &visitData, depthCount);
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markUserdata_extend

// @f4 0x141a08590  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:741
namespace ns_hkbInternal_hks_GarbageCollector_markUserdata_common {
// src: PC_PDB_2019 0x141a08590

namespace hkbInternal
{
namespace hks
{
    struct HashTable;
    class StructInst;
    struct Metatable;
    struct VisitData_Header;
    struct VisitData_Userdata;

    // The allocation header every collectable userdata block starts with.
    struct ChunkHeader
    {
        uint64_t m_flags;   // 0x00
        uint64_t m_size;    // 0x08
    };

    // A userdata block: the header, its environment table, its metatable and the payload.
    struct UserData : ChunkHeader
    {
        HashTable* m_env;    // 0x10
        Metatable* m_meta;   // 0x18
        char m_data[8];      // 0x20
    };

    class GarbageCollector
    {
    private:
        void markUserdata_common(UserData* data, VisitData_Userdata* visitData, unsigned __int64 depthCount);
        void markTable_extend(HashTable* table, VisitData_Header* visitData, unsigned __int64 depthCount);
        void markStruct_extend(StructInst* inst, VisitData_Header* visitData, unsigned __int64 depthCount);
    };

    // Marks one userdata. The metatable pointer carries a tag in its low bit: a set bit means the
    // userdata's metatable is a struct instance, a clear bit means it is a hash table.
    void GarbageCollector::markUserdata_common(UserData* data, VisitData_Userdata* visitData, unsigned __int64 depthCount)
    {
        Metatable* meta = data->m_meta;
        if (!meta)
            return;

        --depthCount;

        if ((uintptr_t)meta & 1)
            markStruct_extend((StructInst*)((uintptr_t)meta & ~(uintptr_t)1), (VisitData_Header*)visitData, depthCount);
        else
            markTable_extend((HashTable*)meta, (VisitData_Header*)visitData, depthCount);
    }
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markUserdata_common

// @f4 0x141a085c0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:526
namespace ns_hkbInternal_hks_GarbageCollector_markState_extend {
struct lua_State {
    union { uintptr_t markBits; unsigned char markByte; };
    char stackAndGlobals[0x60];
    void* pending;
    char environment[0x38];
    void* name;
    void* owner;
    lua_State* next;
};
struct VisitData_Header { VisitData_Header* previous; };
struct StateVisit : VisitData_Header {
    int type;
    lua_State* state;
    int stage;
    void* pending;
};
void hkbInternal_hks_GarbageCollector_markInternString(void* name);
struct GarbageCollector {
    int target, stepsLeft;
    char costTable[0x18];
    int stateCost;
    char collectorState[0xac];
    lua_State* head;
    lua_State* tail;
    void hkbInternal_hks_GarbageCollector_checkDepth(size_t depth, VisitData_Header*);
    void hkbInternal_hks_GarbageCollector_markState_common(lua_State*, StateVisit*, size_t);
    __declspec(noreturn) void hkbInternal_hks_GarbageCollector_yield(VisitData_Header*);
    void hkbInternal_hks_GarbageCollector_markState_extend(lua_State*, VisitData_Header*, size_t);
};
void GarbageCollector::hkbInternal_hks_GarbageCollector_markState_extend(lua_State* s, VisitData_Header* prev, size_t depthCount) {
    if (s->markByte & 1)
        return;
    s->markBits |= 1;
    StateVisit visitData;
    visitData.previous = prev;
    visitData.type = 8;
    visitData.state = s;
    visitData.stage = 0;
    visitData.pending = s->pending;
    stepsLeft -= stateCost;
    if (s->name) {
        hkbInternal_hks_GarbageCollector_markInternString(s->name);
        stepsLeft -= stateCost;
    }
    s->next = 0;
    if (head)
        tail->next = s;
    else
        head = s;
    tail = s;
    if (stepsLeft < target)
        hkbInternal_hks_GarbageCollector_yield(&visitData);
    hkbInternal_hks_GarbageCollector_checkDepth(depthCount, &visitData);
    hkbInternal_hks_GarbageCollector_markState_common(s, &visitData, depthCount);
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markState_extend

// @f4 0x141a086b0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:581
namespace ns_hkbInternal_hks_GarbageCollector_markState_common {
typedef uint64_t code_t(...);


void hkbInternal_hks_GarbageCollector_markState_extend(int *a1,uint64_t * __restrict a2,uint64_t a3,int64_t a4);
void hkbInternal_hks_GarbageCollector_markTable_extend(uint64_t, uint64_t, uint64_t, uint64_t);
void hkbInternal_hks_GarbageCollector_markTObject(int *a1, uint32_t *a2, uint64_t, uint64_t);

void hkbInternal_hks_GarbageCollector_markState_common(int64_t self,int64_t s,int64_t visitData,uint64_t depthCount)
{
  uint64_t *pu1;

  switch(*(int *)(0x18 + visitData)) {
  case 0:
    pu1 = *(uint64_t **)(visitData + 0x20);
    while (pu1 != (uint64_t *)0x0) {
      *pu1 = *pu1 | 1;
      *(int *)(self + 4) = *(int *)(self + 4) - *(int32_t *)(self + 0x20);
      hkbInternal_hks_GarbageCollector_markTObject((int *)(self),(uint32_t *)(pu1[4]),visitData,-2 + depthCount);
      pu1 = (uint64_t *)pu1[5];
      *(uint64_t **)(0x20 + visitData) = pu1;
    }
    *(uint32_t *)(visitData + 0x18) = 1;
  case 1:
    *(int32_t *)(visitData + 0x18) = 2;
    hkbInternal_hks_GarbageCollector_markTable_extend(self,*(uint64_t *)(s + 0x78),visitData,depthCount + -1);
switchD_caseD_2:
    if (*(uint64_t *)(*(int64_t *)(s + 0x10) + 0x200) == s) {
      *(uint32_t *)(visitData + 0x18) = 3;
      hkbInternal_hks_GarbageCollector_markTable_extend(self,*(uint64_t *)(*(int64_t *)(0x10 + s) + 0x1d0u),visitData, depthCount + -1);
switchD_caseD_3:
      *(uint32_t *)(visitData + 0x18) = 4;
      hkbInternal_hks_GarbageCollector_markTable_extend(self,*(uint64_t *)(*(int64_t *)(0x10 + s) + 0x1e8),visitData, depthCount + -1);
      goto switchD_caseD_4;
    }
    break;
  case 2:
    goto switchD_caseD_2;
  case 3:
    goto switchD_caseD_3;
  case 4:
switchD_caseD_4:
    *(uint32_t *)(0x18 + visitData) = 5;
  case 5:
    if (*(int64_t *)(self + 0x50) != 0) {
      hkbInternal_hks_GarbageCollector_markState_extend((int *)(self),(uint64_t *)(*(int64_t *)(self + 0x50)),visitData,depthCount);
    }
    break;
  default:
    break;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markState_common

// @f4 0x141a087f0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:674
namespace ns_hkbInternal_hks_GarbageCollector_markStructProto {
struct StructSlot {
    void* target;
    void* unk08;
    void* unk10;
};

struct StructProto {
    uint64_t count;
    uint64_t unk08;
    uint64_t unk10;
    void* first;
    StructSlot items[1];
};

void hkbInternal_hks_GarbageCollector_markInternString(void* target);

void hkbInternal_hks_GarbageCollector_markStructProto(void* unused, StructProto* proto)
{
    hkbInternal_hks_GarbageCollector_markInternString(proto->first);
    for (uint64_t i = 0; i < proto->count; ++i) {
        uint8_t index = (uint8_t)i;
        hkbInternal_hks_GarbageCollector_markInternString(proto->items[index].target);
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markStructProto

// @f4 0x141a08840  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:860
namespace ns_hkbInternal_hks_GarbageCollector_markCClosure_extend {
struct GarbageCollector {
    int m_target;
    int m_stepsLeft;
    uint8_t unk08[0x18];
    int unk20;
};

struct cclosure {
    union {
        uint64_t flags;
        uint8_t mark;
    };
    uint8_t unk08[0x18];
    int16_t unk20;
};

struct VisitData_CClosure {
    void* prev;
    uint32_t unk08;
    cclosure* cc;
    int32_t unk18;
};

void hkbInternal_hks_GarbageCollector_checkDepth(GarbageCollector* collector, uint64_t depthCount, VisitData_CClosure* visitData);
void hkbInternal_hks_GarbageCollector_markCClosure_common(GarbageCollector* collector, cclosure* cc, VisitData_CClosure* visitData, uint64_t depthCount);
__declspec(noreturn) void hkbInternal_hks_GarbageCollector_yield(GarbageCollector* collector, VisitData_CClosure* visitData);

// src: PC_PDB_2019 0x141a08840
void hkbInternal_hks_GarbageCollector_markCClosure_extend(GarbageCollector* collector, cclosure* cc, void* prev, uint64_t depthCount)
{
    if (cc->mark & 1)
        return;

    cc->flags |= 1;

    int16_t count = cc->unk20;
    VisitData_CClosure visitData;
    (&visitData.prev)[0] = prev;
    visitData.unk18 = count;
    int stepsLeft = collector->m_stepsLeft;
    (&visitData.unk08)[0] = 10;
    stepsLeft -= collector->unk20;
    (&visitData.cc)[0] = cc;

    if (stepsLeft < collector->m_target) {
        hkbInternal_hks_GarbageCollector_yield(collector, &visitData);
    } else {
        collector->m_stepsLeft = stepsLeft;
        hkbInternal_hks_GarbageCollector_checkDepth(collector, depthCount, &visitData);
        hkbInternal_hks_GarbageCollector_markCClosure_common(collector, cc, &visitData, depthCount);
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markCClosure_extend

// @f4 0x141a088d0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:887
namespace ns_hkbInternal_hks_GarbageCollector_markCClosure_common {
struct VisitData_CClosure;
struct cclosure;

struct VisitData_CClosure
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct cclosure
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    void* m28; // +0x28
};

void hkbInternal_hks_GarbageCollector_markInternString(void*);
void hkbInternal_hks_GarbageCollector_markTable_extend(void*, void*, VisitData_CClosure*, void*);
void hkbInternal_hks_GarbageCollector_markTObject(void*, void*, VisitData_CClosure*, void*);

void hkbInternal_hks_GarbageCollector_markCClosure_common(void* apArg1, cclosure* cc, VisitData_CClosure* visitData, void* depthCount)
{
    int value5 = visitData->m18;
    if (visitData->m18 != 0)
    {
        int value = visitData->m18;
        int value2 = visitData->m18 - 1;
        int cur = value;
        int cur2 = value2;
        do
        {
            visitData->m18 = cur2;
            hkbInternal_hks_GarbageCollector_markTObject(apArg1, (uint8_t*)cc + (((__int64)cur2 + 3) << 4), visitData, (uint8_t*)depthCount - 1);
            cur = cur - 1;
            cur2 = cur2 - 1;
        } while ((cur) != 0);
        value5 = cur;
    }
    if (cc->m28 != 0)
    {
        hkbInternal_hks_GarbageCollector_markInternString(cc->m28);
    }
    if (cc->m18 != 0)
    {
        hkbInternal_hks_GarbageCollector_markTable_extend(apArg1, cc->m18, visitData, (uint8_t*)depthCount - 1);
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markCClosure_common

// @f4 0x141a08980  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1073
namespace ns_hkbInternal_hks_GarbageCollector_markTable_extend {
namespace hkbInternal
{
struct lua_State;

// src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes: the type tag and the value)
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
// src: reasoned name (the low four bits of the tag are the basic type; 4 = string)
enum
{
    TSTRING = 4
};

// src: reasoned name (metamethod index; 0 = __mode)
enum Metamethod
{
    HKS_METAMETHOD_MODE = 0
};

struct Metatable;
class StructInst;

// src: PC_PDB_2019 (hkbInternal::hks::InternString; the length keeps two flag bits on top)
struct InternString
{
    void* m_next;                         // 00
    unsigned __int64 m_lengthbits;        // 08
    unsigned int m_hash;                  // 10
    char m_data[1];                       // 14

    unsigned __int64 getLength() const { return m_lengthbits & 0x3FFFFFFFFFFFFFFFull; }
    const char* getData() const { return m_data; }
};

// src: PC_PDB_2019 (hkbInternal::hks::ChunkHeader)
struct ChunkHeader
{
    unsigned __int64 m_flags;             // 00: bit 0 = marked
    ChunkHeader* m_next;                  // 08
};

// src: PC_PDB_2019 (hkbInternal::hks::HashTable, 0x48; only the metatable is read here)
struct HashTable : public ChunkHeader
{
    Metatable* m_meta;                    // 10
};

// src: PC_PDB_2019 (hkbInternal::hks::VisitData_Header, 8 bytes)
struct VisitData_Header
{
    VisitData_Header* m_prev;             // 00
};

// src: reasoned name (resume point of a table walk: kind, table, array index, hash index and the weak mode bits)
struct ResumeData_Table
{
    int m_type;                           // 08
    HashTable* m_table;                   // 10
    unsigned int m_arrayIndex;            // 18
    unsigned int m_hashIndex;             // 1c
    int m_weakMode;                       // 20: bit 0 weak values, bit 1 weak keys
};

// src: PC_PDB_2019 (hkbInternal::hks::VisitData_Table, 0x28)
struct VisitData_Table
{
    VisitData_Header h2;
    ResumeData_Table m_data;
};

// src: PC_PDB_2019 (hkbInternal::hks::HksGcWeights)
struct HksGcWeights
{
    int m_removeString;
    int m_finalizeUserdataNoMM;
    int m_finalizeUserdataGcMM;
    int m_cleanCoroutine;
    int m_removeWeak;
    int m_markObject;
    int m_traverseString;
    int m_traverseUserdata;
    int m_traverseCoroutine;
    int m_traverseWeakTable;
    int m_freeChunk;
    int m_sweepTraverse;
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* meta, Metamethod method);

class GarbageCollector
{
public:
    void checkDepth(unsigned __int64 depthCount, VisitData_Header* prev);

private:
    void markTable_extend(HashTable* t, VisitData_Header* prev, unsigned __int64 depthCount);
    void markTable_common(HashTable* t, VisitData_Table* visitData, unsigned __int64 depthCount);
    void markWeakTable(HashTable* t, VisitData_Table* visitData, unsigned __int64 depthCount);
    void markStruct_extend(StructInst* s, VisitData_Header* prev, unsigned __int64 depthCount);
    void pushWeakTable(HashTable* t, int weakMode);
    __declspec(noreturn) void yield(VisitData_Header* resume);   // jumps back to m_jumpPoint

    int m_target;                         // 00
    int m_stepsLeft;                      // 04
    int m_stepLimit;                      // 08
    HksGcWeights m_costs;                 // 0C
    int m_unit;                           // 3C
    void* m_jumpPoint;                    // 40
    lua_State* m_mainState;               // 48
};

// src: reasoned name (basic type of a value, read from a copy)
// Q14: both accessors take the object by value: the game copies all 16 bytes (movups) and reads the tag and the
// pointer from that copy.
inline unsigned int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

// src: reasoned name (the string a value holds)
inline const InternString* getString(HksObject obj)
{
    return (const InternString*)obj.v.ptr;
}

// src: PC_PDB_2019 0x141a08980
void GarbageCollector::markTable_extend(HashTable* t, VisitData_Header* prev, unsigned __int64 depthCount)
{
    if (t->m_flags & 1)
        return;

    int weakMode = 0;
    if (t->m_meta)
    {
        const HksObject mode = HKS_METATABLE_GET(m_mainState, t->m_meta, HKS_METAMETHOD_MODE);
        if (getBasicType(mode) == TSTRING)
        {
            const InternString* str = getString(mode);
            const unsigned __int64 len = str->getLength();
            const char* p = str->getData();
            for (unsigned __int64 i = 0; i < len; ++i)
            {
                if (p[i] == 'k')
                    weakMode |= 2;
                else if (p[i] == 'v')
                    weakMode |= 1;
            }
        }
    }

    VisitData_Table visitData;
    visitData.h2.m_prev = prev;
    visitData.m_data.m_type = 5;
    visitData.m_data.m_table = t;
    visitData.m_data.m_arrayIndex = 0;
    visitData.m_data.m_hashIndex = 0;
    visitData.m_data.m_weakMode = weakMode;

    if (weakMode)
        pushWeakTable(t, weakMode);
    t->m_flags |= 1;

    Metatable* meta = t->m_meta;
    if (meta)
    {
        if ((unsigned __int64)meta & 1)
            markStruct_extend((StructInst*)((unsigned __int64)meta & ~1ull), &visitData.h2, depthCount - 1);
        else
            markTable_extend((HashTable*)meta, &visitData.h2, depthCount - 1);
    }

    const int stepsLeft = m_stepsLeft - m_costs.m_markObject;
    if (stepsLeft < m_target)
        yield(&visitData.h2);
    m_stepsLeft = stepsLeft;

    checkDepth(depthCount, &visitData.h2);
    if (weakMode)
        markWeakTable(t, &visitData, depthCount - 1);
    else
        markTable_common(t, &visitData, depthCount);
}
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markTable_extend

// @f4 0x141a08ae0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1128
namespace ns_hkbInternal_hks_GarbageCollector_markTable_common {
namespace hkbInternal {

struct HksObject {
    unsigned int m_type;
    unsigned int m_pad;
    unsigned __int64 m_value;
};

namespace hks {

struct Metatable;
struct VisitData_Header {
    unsigned __int64 m_flags;
};

struct ResumeData_Table {
    unsigned __int64 m_field0;
    unsigned __int64 m_field8;
    unsigned int m_arrayIndex;
    unsigned int m_hashIndex;
    unsigned __int64 m_field24;
};

struct VisitData_Table {
    VisitData_Header h2;
    ResumeData_Table m_data;
};

struct Node;

struct HashTable {
    unsigned __int64 m_chunk0;
    unsigned __int64 m_chunk8;
    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    unsigned int m_pad48;
    Node* m_freeNode;
    Node* m_lastNode;
};

struct Node {
    HksObject m_value;
    HksObject m_key;
};

inline unsigned int objectType(HksObject obj) { return obj.m_type & 0xF; }

class GarbageCollector {
    void markTRegister(HksObject value, VisitData_Header* visitData, unsigned __int64 depthCount);

    // src: PC_PDB_2019 0x141a08ae0
    void markTable_common(HashTable* t, VisitData_Table* visitData, unsigned __int64 depthCount);
};

void GarbageCollector::markTable_common(HashTable* t, VisitData_Table* visitData, unsigned __int64 depthCount)
{
    unsigned int arrayIndex = visitData->m_data.m_arrayIndex;
    unsigned int arraySize = t->m_arraySize;

    while (arrayIndex < arraySize) {
        HksObject* array = t->m_arrayPart;
        markTRegister(array[arrayIndex], &visitData->h2, depthCount - 1);
        visitData->m_data.m_arrayIndex = ++arrayIndex;
    }

    unsigned int hashIndex = visitData->m_data.m_hashIndex;
    unsigned int hashEnd = t->m_mask + 1;
    Node* nodes = t->m_hashPart;

    while (hashIndex < hashEnd) {
        Node& node = nodes[hashIndex];
        if (objectType(node.m_key) != 0) {
            markTRegister(node.m_value, &visitData->h2, depthCount - 1);
            markTRegister(node.m_key, &visitData->h2, depthCount - 1);
        }
        ++hashIndex;
        visitData->m_data.m_hashIndex = hashIndex;
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_GarbageCollector_markTable_common

// @f4 0x141a08bf0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1007
namespace ns_hkbInternal_hks_GarbageCollector_markWeakTable {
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
    } v;
};

namespace hks
{
// src: reasoned name (the low four bits of the tag are the basic type; 4 = string)
enum
{
    TNIL = 0,
    TSTRING = 4
};

// src: reasoned name (basic type of a value, read from a copy)
// Q14: the object is taken by value: the game copies all 16 bytes (movups) before reading the tag.
inline unsigned int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

// src: PC_PDB_2019 (hkbInternal::hks::ChunkHeader; not read here)
struct ChunkHeader
{
    void* m_next;
    unsigned __int64 m_flags;
};

struct Metatable;

// src: PC_PDB_2019 (hkbInternal::hks::HashTable, 0x48)
struct HashTable : ChunkHeader
{
    // src: reasoned name (a hash node: key, then value)
    struct Node
    {
        HksObject m_key;
        HksObject m_value;
    };

    Metatable* m_meta;          // 0x10
    unsigned int m_version;     // 0x18
    unsigned int m_mask;        // 0x1c
    Node* m_hashPart;           // 0x20
    HksObject* m_arrayPart;     // 0x28
    unsigned int m_arraySize;   // 0x30
    Node* m_freeNode;           // 0x38
    Node* m_lastNode;           // 0x40
};

// src: PC_PDB_2019 (hkbInternal::hks::VisitData_Header, 8 bytes; not read here)
struct VisitData_Header
{
    unsigned __int64 m_header;
};

// src: reasoned name (resume point of a table walk: array index, hash index and the weak mode bits)
struct ResumeData_Table
{
    unsigned __int64 m_unk00;
    unsigned __int64 m_unk08;
    unsigned int m_arrayIndex;  // 0x10
    unsigned int m_hashIndex;   // 0x14
    unsigned int m_weakMode;    // 0x18: bit 0 weak values, bit 1 weak keys
    unsigned int m_pad1c;
};

// src: PC_PDB_2019 (hkbInternal::hks::VisitData_Table, 0x28)
struct VisitData_Table
{
    VisitData_Header h2;
    ResumeData_Table m_data;
};

class GarbageCollector
{
private:
    void markWeakTable(HashTable* h, VisitData_Table* visitData, unsigned __int64 depthCount);
    void markTRegister(HksObject obj, VisitData_Header* visitData, unsigned __int64 depthCount);
};

// src: PC_PDB_2019 0x141a08bf0
void GarbageCollector::markWeakTable(HashTable* h, VisitData_Table* visitData, unsigned __int64 depthCount)
{
    // Q14: keys' flag declared before the values' flag (the order sets the game's register choice).
    const int markKeys = !((visitData->m_data.m_weakMode >> 1) & 1);
    const int markValues = !(visitData->m_data.m_weakMode & 1);

    unsigned int arrayIndex = visitData->m_data.m_arrayIndex;
    const unsigned int arraySize = h->m_arraySize;
    while (arrayIndex < arraySize)
    {
        HksObject* obj = &h->m_arrayPart[arrayIndex];   // Q14: one array-part load per entry, as the game
        if (markValues || getBasicType(*obj) == TSTRING)
            markTRegister(*obj, &visitData->h2, depthCount - 1);
        ++arrayIndex;
        visitData->m_data.m_arrayIndex = arrayIndex;
    }

    const unsigned int hashSize = h->m_mask + 1;
    unsigned int hashIndex = visitData->m_data.m_hashIndex;
    HashTable::Node* nodes = h->m_hashPart;
    while (hashIndex < hashSize)
    {
        HashTable::Node* n = &nodes[hashIndex];
        if (getBasicType(n->m_value) != TNIL)
        {
            if (markKeys || getBasicType(n->m_key) == TSTRING)
                markTRegister(n->m_key, &visitData->h2, depthCount - 1);
            if (markValues || getBasicType(n->m_value) == TSTRING)
                markTRegister(n->m_value, &visitData->h2, depthCount - 1);
        }
        ++hashIndex;
        visitData->m_data.m_hashIndex = hashIndex;
    }
}
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markWeakTable

// @f4 0x141a08d50  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:936
namespace ns_hkbInternal_hks_GarbageCollector_markStruct_extend {
struct GarbageCollector
{
    int limit;
    int position;
    int m_stepLimit;
    int m_costs_m_removeString;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int start;
    void markStruct_extend(uint64_t* state, void* item, void* arg);
};

struct VisitData_StructInst
{
    void* item;
    uint32_t unk08;
    uint64_t* state;
    uint32_t unk18;
};

struct FlagByte
{
    uint8_t flag;
};

extern "C" void hkbInternal_hks_GarbageCollector_checkDepth(GarbageCollector* writer, void* arg, VisitData_StructInst* record);
extern "C" void hkbInternal_hks_GarbageCollector_markStruct_common(GarbageCollector* writer, uint64_t* state, VisitData_StructInst* record, void* arg);
extern "C" __declspec(noreturn) void hkbInternal_hks_GarbageCollector_yield(GarbageCollector* writer, VisitData_StructInst* record);

void GarbageCollector::markStruct_extend(uint64_t* t, void* prev, void* depthCount)
{
    if ((((FlagByte*)t)->flag & 1) == 0)
    {
        *t |= 1;
        int available = position - start;
        VisitData_StructInst visitData = { prev, 12, t, 0 };
        if (available >= limit)
        {
            position = available;
            hkbInternal_hks_GarbageCollector_checkDepth(this, depthCount, &visitData);
            hkbInternal_hks_GarbageCollector_markStruct_common(this, t, &visitData, depthCount);
        }
        else
        {
            hkbInternal_hks_GarbageCollector_yield(this, &visitData);
        }
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markStruct_extend

// @f4 0x141a08de0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:958
namespace ns_hkbInternal_hks_GarbageCollector_markStruct_common {
// src: PC_PDB_2019 0x141a08de0 (function name, parameter names)

namespace hkbInternal
{

enum HksObjectType
{
    TANY = -2,
    TNONE = -1,
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12,
    NUM_TYPE_OBJECTS = 14
};

struct lua_State;

namespace hks
{

class InternString;
struct HashTable;
struct HksClosure;
struct UserData;
struct cclosure;
class StructInst;
class StructProto;
class StructSlot;

} // namespace hks

// src: PDB 1.10.155 (union, the size, 0x8)
union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x10)
struct HksObject
{
    unsigned int t;
    unsigned int unknown004;
    HksValue v;
};

namespace hks
{

enum StructSlotType
{
    HKS_SLOT_NORMAL = 0,
    HKS_SLOT_META = 1,
    HKS_SLOT_BACKING = 2,
    HKS_SLOT_PADDING = 3
};

// src: PDB 1.10.155 (class, member, the size, 0x8)
class GenericChunkHeader
{
public:
    unsigned __int64 m_flags;
};

// src: PDB 1.10.155 (class, base, member, the size, 0x10)
class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x18)
class StructSlot
{
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned char unknown00b;
    StructSlotType m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
    unsigned char unknown012[6];
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x38)
class StructProto
{
public:
    StructSlot* getSlotMaleable(unsigned int index);

    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    unsigned short unknown016;
    InternString* m_name;
    StructSlot m_slots[1];
};

// src: PDB 1.10.155 (class, base, members at their offsets, the size, 0x20)
class StructInst : public ChunkHeader
{
public:
    const StructProto* getProto() const { return reinterpret_cast<const StructProto*>(m_slotStorage[1].ptr); }
    HksObjectType getValueTypePosOffset(const unsigned int offset) const
    {
        unsigned __int64 slot = offset & 7;
        unsigned __int64 index = static_cast<unsigned __int64>(offset) & 0xfffffffffffffff8ULL;
        return static_cast<HksObjectType>(reinterpret_cast<const unsigned char*>(m_slotStorage + index)[slot]);
    }
    HksValue getValuePosOffset(const unsigned int offset) const { return m_slotStorage[offset]; }

    HksValue m_slotStorage[2];
};

// src: PDB 1.10.155 (struct, member, the size, 0x8)
struct VisitData_Header
{
    VisitData_Header* m_prev;
};

// src: PDB 1.10.155 (struct, member, the size, 0x4)
struct ResumeData_Header
{
    HksObjectType m_type;
    unsigned int unknown004;
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x18)
struct ResumeData_StructInst
{
    ResumeData_Header h;
    StructInst* m_struct;
    unsigned int m_slotIndex;
    unsigned int unknown014;
};

// src: PDB 1.10.155 (struct, base member and data member, the size, 0x20)
struct VisitData_StructInst
{
    VisitData_Header h2;
    ResumeData_StructInst m_data;
};

// src: PDB 1.10.155 (class, the size, 0x150)
class GarbageCollector
{
private:
    void markTRegister(HksObject obj, VisitData_Header* prev, unsigned __int64 depthCount);
    void markStruct_extend(StructInst* t, VisitData_Header* prev, unsigned __int64 depthCount);
    void markTable_extend(HashTable* t, VisitData_Header* prev, unsigned __int64 depthCount);
    void markStruct_common(StructInst* t, VisitData_StructInst* visitData, unsigned __int64 depthCount);

    unsigned char unknown000[0x150];
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a08de0
void hkbInternal::hks::GarbageCollector::markStruct_common(StructInst* t, VisitData_StructInst* visitData,
                                                           unsigned __int64 depthCount)
{
    const StructProto* proto = t->getProto();
    unsigned __int64 slotsSize = proto->m_slotsSize;
    unsigned int slotIndex = visitData->m_data.m_slotIndex;
    while (slotIndex < slotsSize)
    {
        const StructSlot* slot = &proto->m_slots[slotIndex];
        if (slot->m_specialSlot == HKS_SLOT_NORMAL)
        {
            if (t->getValueTypePosOffset(slot->m_slotPosIndex) != TNIL)
            {
                HksObject obj;
                obj.t = t->getValueTypePosOffset(slot->m_slotPosIndex) & 0xf;
                obj.v = t->getValuePosOffset(slot->m_slotPosIndex);
                markTRegister(obj, &visitData->h2, depthCount - 1);
            }
        }
        else if (slot->m_specialSlot == HKS_SLOT_META)
        {
            void* ptr = t->m_slotStorage[2].ptr;
            if (ptr)
            {
                if (reinterpret_cast<unsigned __int64>(ptr) & 1)
                    markStruct_extend(reinterpret_cast<StructInst*>(reinterpret_cast<unsigned __int64>(ptr) & ~1ULL),
                                      &visitData->h2, depthCount - 1);
                else
                    markTable_extend(static_cast<HashTable*>(ptr), &visitData->h2, depthCount - 1);
            }
        }
        else if (slot->m_specialSlot == HKS_SLOT_BACKING)
        {
            HashTable* table = t->m_slotStorage[slot->m_slotPosIndex].table;
            if (table)
                markTable_extend(table, &visitData->h2, depthCount - 1);
        }
        visitData->m_data.m_slotIndex = ++slotIndex;
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markStruct_common

// @f4 0x141a08f20  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:772
namespace ns_hkbInternal_hks_GarbageCollector_markClosure_extend {
namespace hkbInternal {

struct lua_State;

namespace hks {

struct ChunkHeader
{
    uint64_t m_flags;       // 0x00
    uint64_t m_extra;       // 0x08
    bool isMarked() const { return (m_flags & 1) != 0; }
    void mark() { m_flags |= 1; }
};

struct HksClosure : public ChunkHeader
{
    char pad10[64 - 16];
};

struct VisitData_Header
{
    VisitData_Header* m_prev;       // 0x00
};

struct VisitData_Closure : public VisitData_Header
{
    int m_type;                     // 0x08
    HksClosure* m_closure;          // 0x10
    int m_state;                    // 0x18
};

struct HksGcWeights
{
    int w0;
    int w1;
    int w2;
    int w3;
    int w4;
    int w5;
    char pad[48 - 24];
};

class GarbageCollector
{
public:
    void checkDepth(uint64_t depthCount, VisitData_Header* visitData);

    int m_target;           // 0x00
    int m_stepsLeft;        // 0x04
    int m_stepLimit;        // 0x08
    HksGcWeights m_costs;   // 0x0c
    char pad3c[336 - 0x3c];

private:
    void markClosure_common(HksClosure* c, VisitData_Closure* visitData, uint64_t depthCount);
    void markClosure_extend(HksClosure* c, VisitData_Header* prev, uint64_t depthCount);
    __declspec(noreturn) void yield(VisitData_Header* visitData);
};

// src: PC_PDB_2019 0x141a08f20
void GarbageCollector::markClosure_extend(HksClosure* c, VisitData_Header* prev, uint64_t depthCount)
{
    if (!c->isMarked())
    {
        c->mark();
        VisitData_Closure visitData;
        visitData.m_prev = prev;
        visitData.m_type = 9;
        visitData.m_closure = c;
        visitData.m_state = -2;
        int stepsLeft = m_stepsLeft - m_costs.w5;
        if (stepsLeft < m_target)
            yield(&visitData);
        m_stepsLeft = stepsLeft;
        checkDepth(depthCount, &visitData);
        markClosure_common(c, &visitData, depthCount);
    }
}

}}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markClosure_extend

// @f4 0x141a09090  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1263
namespace ns_hkbInternal_hks_GarbageCollector_pushGreyStack {
// src: PC_PDB_2019 0x141a09090  hkbInternal::hks::GarbageCollector::pushGreyStack
namespace hkbInternal {
namespace hks {
class MemoryManager;
}
struct lua_State {
    char pad[0x10];
    hks::MemoryManager* m_mem;
};
struct HksObject {
    unsigned __int64 t;
    unsigned __int64 v;
};
namespace hks {
enum AllocTypes { ALLOC0 };
class MemoryManager {
public:
    void* allocateNoHeader(size_t size, AllocTypes type);
    void release(void* p, size_t size, AllocTypes type);
};
int OutOfMemoryError(lua_State* L, size_t size);

class GarbageCollector {
public:
    void pushGreyStack(const HksObject* obj);
    char pad0[0x48];
    lua_State* m_mainState;
    char pad1[0x58 - 0x50];
    MemoryManager* m_memory;
    char pad2[0x78 - 0x60];
    HksObject* m_grey;
    size_t m_greyCount;
    size_t m_greyCap;
};

void GarbageCollector::pushGreyStack(const HksObject* obj)
{
    if (m_greyCount == m_greyCap) {
        size_t newCap = 0x20;
        if (m_greyCap) newCap = m_greyCap * 2;
        HksObject* old = m_grey;
        size_t bytes = newCap << 4;
        void* p = m_memory->allocateNoHeader(bytes, (AllocTypes)0x19);
        m_grey = (HksObject*)p;
        if (!m_grey) {
            do {
                OutOfMemoryError(m_mainState, bytes);
                p = m_memory->allocateNoHeader(bytes, (AllocTypes)0x19);
                m_grey = (HksObject*)p;
            } while (!m_grey);
        }
        if (old) {
            memcpy(m_grey, old, m_greyCount << 4);
            m_mainState->m_mem->release(old, m_greyCap << 4, (AllocTypes)0x19);
        }
        m_greyCap = newCap;
    }
    m_grey[m_greyCount] = *obj;
    ++m_greyCount;
}
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_pushGreyStack

// @f4 0x141a091b0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1307
namespace ns_hkbInternal_hks_GarbageCollector_pushTableRehashStack {
// Havok Script garbage collector: pushes a table onto the rehash stack, doubling the stack when full.

namespace hkbInternal
{
    namespace hks
    {
        struct HashTable;

        enum AllocTypes
        {
            kAllocGCStack = 0x1A
        };

        class MemoryManager
        {
        public:
            // src: PC_PDB_2019 0x141a06180
            void* allocateNoHeader(size_t size, AllocTypes type);
            // src: PC_PDB_2019 0x141a064d0
            void release(void* memory, size_t size, AllocTypes type);
        };
    }

    struct lua_State
    {
        uint64_t unk00;
        uint64_t unk08;
        hks::MemoryManager* memoryManager;
    };

    namespace hks
    {
        // src: PC_PDB_2019 0x141a1b330
        int OutOfMemoryError(lua_State* state, size_t size);

        class GarbageCollector
        {
        private:
            // src: PC_PDB_2019 0x141a091b0
            void pushTableRehashStack(HashTable* table);

            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            lua_State* state;
            uint64_t unk50;
            MemoryManager* memoryManager;
            uint64_t unk60;
            uint64_t unk68;
            uint64_t unk70;
            uint64_t unk78;
            uint64_t unk80;
            uint64_t unk88;
            HashTable** rehashStack;
            size_t rehashCapacity;
            size_t rehashCount;
        };

        // src: PC_PDB_2019 0x141a091b0
        void GarbageCollector::pushTableRehashStack(HashTable* table)
        {
            if (rehashCount == rehashCapacity)
            {
                size_t newCapacity = 8;
                if (rehashCapacity)
                    newCapacity = rehashCapacity * 2;

                HashTable** oldStack = rehashStack;
                size_t newSize = newCapacity * sizeof(HashTable*);
                while ((rehashStack = (HashTable**)memoryManager->allocateNoHeader(newSize, kAllocGCStack)) == 0)
                    OutOfMemoryError(state, newSize);

                if (oldStack)
                {
                    memcpy(rehashStack, oldStack, rehashCount * sizeof(HashTable*));
                    state->memoryManager->release(oldStack, rehashCapacity * sizeof(HashTable*), kAllocGCStack);
                }
                rehashCapacity = newCapacity;
            }
            rehashStack[rehashCount] = table;
            ++rehashCount;
        }
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_pushTableRehashStack

// @f4 0x141a092d0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1157
namespace ns_hkbInternal_hks_GarbageCollector_pushWeakTable {
namespace hkbInternal {

namespace hks {
enum AllocTypes { HKS_MEMCAT_WEAKSTACK = 24 };   // type name from the callee symbol; enumerator named here, value from the call

struct HashTable;

// The memory manager of a Lua runtime.
class MemoryManager {
public:
    void* allocateNoHeader(unsigned __int64 size, AllocTypes type);
    void release(void* p, unsigned __int64 size, AllocTypes type);
};

// The state shared by every thread of a Lua runtime; its memory manager comes first.
struct HksGlobal {
    MemoryManager m_memory;
};
}

struct lua_State {
    char unk000[0x10];
    hks::HksGlobal* m_global;
};

namespace hks {

int OutOfMemoryError(lua_State* L, unsigned __int64 size);

// The collector of a Lua runtime (layout from the pack's PDB types; only the members this function uses are named).
// src: PC_PDB_2019
class GarbageCollector {
public:
    // One weak table waiting for the collector, with its weakness mode.
    struct WeakEntry {
        int m_weakness;
        HashTable* m_table;
    };

    // A growable array of weak tables.
    struct WeakStack {
        WeakEntry* m_entries;
        int m_size;
        int m_capacity;
    };

private:
    void pushWeakTable(HashTable* t, int weakness);

    char unk000[0x48];
    lua_State* m_mainState;
    lua_State* m_finalizerState;
    MemoryManager* m_memory;
    char unk060[0x48];
    WeakStack m_weakStack;
    char unk0b8[0x98];
};

// Pushes a weak table onto the weak stack, doubling the stack (out of the collector's memory) when it is full.
// src: PC_PDB_2019 0x141a092d0
void GarbageCollector::pushWeakTable(HashTable* t, int weakness)
{
    int index = m_weakStack.m_size;
    int capacity = m_weakStack.m_capacity;
    m_weakStack.m_size = index + 1;
    if (index + 1 > capacity) {
        unsigned __int64 newBytes = (__int64)(capacity * 2) * sizeof(WeakEntry);
        WeakEntry* entries = static_cast<WeakEntry*>(m_memory->allocateNoHeader(newBytes, HKS_MEMCAT_WEAKSTACK));
        while (entries == 0) {
            OutOfMemoryError(m_mainState, newBytes);
            entries = static_cast<WeakEntry*>(m_memory->allocateNoHeader(newBytes, HKS_MEMCAT_WEAKSTACK));
        }
        memcpy(entries, m_weakStack.m_entries, (__int64)index * sizeof(WeakEntry));
        m_mainState->m_global->m_memory.release(m_weakStack.m_entries, (__int64)capacity * sizeof(WeakEntry), HKS_MEMCAT_WEAKSTACK);
        m_weakStack.m_entries = entries;
        m_weakStack.m_capacity = capacity * 2;
    }
    WeakEntry* entry = &m_weakStack.m_entries[index];
    entry->m_table = t;
    entry->m_weakness = weakness;
}

}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_pushWeakTable

// @f4 0x141a093f0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:445
namespace ns_hkbInternal_hks_GarbageCollector_markTObject {
// src: PDB 1.10.155 GarbageCollector::markTObject

namespace hkbInternal {

struct lua_State;

namespace hks {

struct VisitData_Header;
struct HashTable;
struct UserData;
struct HksClosure;
struct cclosure;
class InternString;
class StructInst;
struct TObject;

class GarbageCollector
{
public:
    void markTObject(TObject* object, VisitData_Header* data, unsigned __int64 work);

private:
    static int markInternString(InternString* string);

    void markState_extend(lua_State* state, VisitData_Header* data, unsigned __int64 work);
    void markTable_extend(HashTable* table, VisitData_Header* data, unsigned __int64 work);
    void markUserdata_extend(UserData* userdata, VisitData_Header* data, unsigned __int64 work);
    void markClosure_extend(HksClosure* closure, VisitData_Header* data, unsigned __int64 work);
    void markCClosure_extend(cclosure* closure, VisitData_Header* data, unsigned __int64 work);
    void markStruct_extend(StructInst* instance, VisitData_Header* data, unsigned __int64 work);
    __declspec(noreturn) void yield(VisitData_Header* data);

    int32_t m_yieldThreshold;  // +0x00
    int32_t m_workRemaining;   // +0x04
    uint8_t m_padding[0x18];   // +0x08
    int32_t m_stringCost;      // +0x20
};

struct TObject
{
    int32_t type;   // +0x00
    uint32_t unk04; // +0x04
    void* data;     // +0x08
};

void GarbageCollector::markTObject(TObject* obj, VisitData_Header* prev, unsigned __int64 depthCount)
{
    switch (obj->type & 0xF)
    {
    case 4:
        if (!markInternString(static_cast<InternString*>(obj->data)))
            return;

        {
            int32_t remaining = m_workRemaining - m_stringCost;

            if (remaining < m_yieldThreshold)
                yield(prev);
            else
                m_workRemaining = remaining;
        }
        return;
    case 8:
        markState_extend(static_cast<lua_State*>(obj->data), prev, depthCount);
        return;
    case 5:
        markTable_extend(static_cast<HashTable*>(obj->data), prev, depthCount);
        return;
    case 7:
        markUserdata_extend(static_cast<UserData*>(obj->data), prev, depthCount);
        return;
    case 9:
        markClosure_extend(static_cast<HksClosure*>(obj->data), prev, depthCount);
        return;
    case 10:
        markCClosure_extend(static_cast<cclosure*>(obj->data), prev, depthCount);
        return;
    case 12:
        markStruct_extend(static_cast<StructInst*>(obj->data), prev, depthCount);
        return;
    case 6:
    case 11:
        break;
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_GarbageCollector_markTObject

// @f4 0x141a09520  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:404
namespace ns_hkbInternal_hks_GarbageCollector_markTRegister {
namespace hkbInternal
{
struct lua_State;

// src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes: the type tag and the value)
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
// src: reasoned name (the low four bits of the tag are the basic type)
enum
{
    TSTRING = 4,
    TTABLE = 5,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TSTRUCT = 12
};

struct UserData;
struct HksClosure;
struct cclosure;
class StructInst;
class InternString;
struct HashTable;

// src: PC_PDB_2019 (hkbInternal::hks::VisitData_Header, 8 bytes)
struct VisitData_Header
{
    VisitData_Header* m_prev;             // 00
};

// src: PC_PDB_2019 (hkbInternal::hks::HksGcWeights)
struct HksGcWeights
{
    int m_removeString;
    int m_finalizeUserdataNoMM;
    int m_finalizeUserdataGcMM;
    int m_cleanCoroutine;
    int m_removeWeak;
    int m_markObject;
    int m_traverseString;
    int m_traverseUserdata;
    int m_traverseCoroutine;
    int m_traverseWeakTable;
    int m_freeChunk;
    int m_sweepTraverse;
};

class GarbageCollector
{
private:
    static int markInternString(InternString* s);
    void markTRegister(HksObject obj, VisitData_Header* prev, unsigned __int64 depthCount);
    void markUserdata_extend(UserData* u, VisitData_Header* prev, unsigned __int64 depthCount);
    void markState_extend(lua_State* s, VisitData_Header* prev, unsigned __int64 depthCount);
    void markCClosure_extend(cclosure* c, VisitData_Header* prev, unsigned __int64 depthCount);
    void markTable_extend(HashTable* t, VisitData_Header* prev, unsigned __int64 depthCount);
    void markStruct_extend(StructInst* s, VisitData_Header* prev, unsigned __int64 depthCount);
    void markClosure_extend(HksClosure* c, VisitData_Header* prev, unsigned __int64 depthCount);
    __declspec(noreturn) void yield(VisitData_Header* resume);   // jumps back to m_jumpPoint

    int m_target;                         // 00
    int m_stepsLeft;                      // 04
    int m_stepLimit;                      // 08
    HksGcWeights m_costs;                 // 0C
};

// src: reasoned name (basic type of a value, read from a copy; an int, so the switch index is sign-extended as in the game)
// Q14: the accessors take the object by value: the game copies all 16 bytes (movups) and reads the tag and the
// pointer from that copy, as in the verified markTable_extend 0x141a08980.
inline int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

// src: reasoned name (the collectable object a value points to)
inline void* getPointer(HksObject obj)
{
    return obj.v.ptr;
}

// src: PC_PDB_2019 0x141a09520
void GarbageCollector::markTRegister(HksObject obj, VisitData_Header* prev, unsigned __int64 depthCount)
{
    switch (getBasicType(obj))
    {
    case TSTRING:
        if (markInternString(static_cast<InternString*>(getPointer(obj))))
        {
            const int stepsLeft = m_stepsLeft - m_costs.m_markObject;
            if (stepsLeft < m_target)
                yield(prev);
            m_stepsLeft = stepsLeft;
        }
        break;
    case TTHREAD:
        markState_extend(static_cast<hkbInternal::lua_State*>(getPointer(obj)), prev, depthCount);
        break;
    case TTABLE:
        markTable_extend(static_cast<HashTable*>(getPointer(obj)), prev, depthCount);
        break;
    case TUSERDATA:
        markUserdata_extend(static_cast<UserData*>(getPointer(obj)), prev, depthCount);
        break;
    case TIFUNCTION:
        markClosure_extend(static_cast<HksClosure*>(getPointer(obj)), prev, depthCount);
        break;
    case TCFUNCTION:
        markCClosure_extend(static_cast<cclosure*>(getPointer(obj)), prev, depthCount);
        break;
    case TSTRUCT:
        markStruct_extend(static_cast<StructInst*>(getPointer(obj)), prev, depthCount);
        break;
    }
}
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markTRegister

// @f4 0x141a096a0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1860
namespace ns_hkbInternal_hks_GarbageCollector_markStateStacks {
struct GarbageCollector;
struct Object2;

struct GarbageCollector
{
    uint8_t pad0[0xd0];
    void* md0;
    uint8_t padd8[0x8];
    void* me0;
    void markStateStacks(unsigned __int64 apArg2);
};

struct Object2
{
    unsigned char m0;
    uint8_t pad1[0x47];
    void* m48;
    uint8_t pad50[0x8];
    void* m58;
    void* m60;
    uint8_t pad68[0x50];
    void* mb8;
};

struct Slot
{
    uint8_t pad0[0x10];
};

void hkbInternal_hks_GarbageCollector_markTObject(GarbageCollector*, void*, int, unsigned __int64);

void GarbageCollector::markStateStacks(unsigned __int64 depthCount)
{
    if (md0 != 0)
    {
        void* value = md0;
        Object2* cur = (Object2*)value;
        do
        {
            me0 = cur;
            if ((cur->m0 & 1) != 0)
            {
                if (cur->m48 != 0)
                {
                    __int64 count = ((Slot*)((uint8_t*)cur->m58 + 0x50) - (Slot*)cur->m48) - 1;
                    memset(cur->m48, 0, count * sizeof(Slot));
                }
                void* value5 = cur->m60;
                if (cur->m60 < (void*)(*(void**)&cur->m48))
                {
                    void* value3 = cur->m60;
                    void* cur2 = value3;
                    do
                    {
                        hkbInternal_hks_GarbageCollector_markTObject(this, cur2, 0, depthCount - 1);
                        cur2 = (uint8_t*)cur2 + 0x10;
                    } while (((void*)(cur2)) < (void*)(*(void**)&cur->m48));
                    value5 = cur2;
                }
            }
            cur = (Object2*)cur->mb8;
        } while (cur != 0);
        me0 = cur;
        return;
    }
    me0 = 0;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markStateStacks

// @f4 0x141a09780  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1918
namespace ns_hkbInternal_hks_GarbageCollector_increment {
namespace hkbInternal {
namespace hks { struct HksGlobal; }
struct lua_State { void *chunk[2]; hks::HksGlobal *m_global; };
struct HksObject { unsigned t; void *v; };

namespace hks {
struct Method;
struct HashTable;
struct UserData;
struct HksClosure;
struct cclosure;
class StructInst;
class StructProto;
struct UpValue;
enum GC_Call_Type : int;
struct ResumeData_Header { int m_type; };
struct ResumeData_State { ResumeData_Header h; lua_State *m_state; int m_phase; UpValue *m_pending; };
struct ResumeData_Table { ResumeData_Header h; HashTable *m_table; unsigned m_arrayIndex, m_hashIndex; int m_weakness; };
struct ResumeData_Userdata { ResumeData_Header h; UserData *m_data; };
struct ResumeData_Closure { ResumeData_Header h; HksClosure *m_closure; int m_index; };
struct ResumeData_CClosure { ResumeData_Header h; cclosure *m_cclosure; int m_upvalueIndex; };
struct ResumeData_StructInst { ResumeData_Header h; StructInst *m_struct; unsigned m_slotIndex; };
union ResumeData_Entry {
    ResumeData_State State;
    ResumeData_Table Table;
    ResumeData_Userdata Userdata;
    ResumeData_Closure Closure;
    ResumeData_CClosure CClosure;
    ResumeData_StructInst Struct;
};
struct VisitData_Header { VisitData_Header *m_prev; };
struct VisitData_State { VisitData_Header h2; ResumeData_State m_data; };
struct VisitData_Table { VisitData_Header h2; ResumeData_Table m_data; };
struct VisitData_Userdata { VisitData_Header h2; ResumeData_Userdata m_data; };
struct VisitData_Closure { VisitData_Header h2; ResumeData_Closure m_data; };
struct VisitData_CClosure { VisitData_Header h2; ResumeData_CClosure m_data; };
struct VisitData_StructInst { VisitData_Header h2; ResumeData_StructInst m_data; };
struct CodeGenerator {
    void *compilerBase[2];
    lua_State *m_state;
    CodeGenerator *m_next;
    void markMethods(void (*mark)(lua_State *, Method *));
};
class BytecodeReader {
public:
    lua_State *m_state;
    BytecodeReader *m_next;
    Method *getReadMethod();
};
class BytecodeWriter;
// The returned pointer is the table passed to markTable_extend.
extern HashTable *hkbInternal_hks_BytecodeWriter_getGcTable(BytecodeWriter *);
extern BytecodeWriter *hkbInternal_hks_BytecodeWriter_getGcPrev(BytecodeWriter *);
extern void methodAndChildrenMarker(lua_State *, Method *);
struct LuaObject { void *owner; HksObject value; LuaObject *next; };
struct HksGlobal {
    char runtimeAndRegistry[472];
    StructProto **m_protoList;
    unsigned short m_protoSize, m_protoAllocSize;
    HashTable *m_structProtoByName;
    struct { size_t flags; UserData *m_next; } m_userDataList;
    char stateAndCompiler[1416 - 512];
    LuaObject *m_luaplusObjectList;
};
class MemoryManager {
public:
    void *m_allocator, *m_allocatorUd;
    int m_chunkColor;
    size_t m_used;
    void initializeSweep();
    int sweep(int, int, int, int);
};
class GarbageCollector {
    int m_target, m_stepsLeft, m_stepLimit;
    struct { int markCosts[10], m_freeChunk, m_sweepTraverse; } m_costs;
    int m_unit;
    jmp_buf *m_jumpPoint;
    lua_State *m_mainState, *m_finalizerState;
    MemoryManager *m_memory;
    int m_phase;
    struct { ResumeData_Entry *m_storage; int m_numEntries; unsigned m_numAllocated; } m_resumeStack;
    char markingStacks[72];
    HksObject m_safeTableValue;
    lua_State *m_startOfStateStackList, *m_endOfStateStackList, *m_currentState;
    HksObject m_safeValue;
    CodeGenerator *m_compiler;
    BytecodeReader *m_bytecodeReader;
    BytecodeWriter *m_bytecodeWriter;
    int m_pauseMultiplier, m_stepMultiplier;
    bool m_stopped;
    void *m_gcPolicy;
    size_t m_pauseTriggerMemoryUsage;
    int m_stepTriggerCountdown;
    unsigned m_stringTableIndex, m_stringTableSize;
    UserData *m_lastBlackUD, *m_activeUD;

    void markState_extend(lua_State *, VisitData_Header *, size_t);
    void markState_common(lua_State *, VisitData_State *, size_t);
    void markWeakTable(HashTable *, VisitData_Table *, size_t);
    void markTable_common(HashTable *, VisitData_Table *, size_t);
    void markUserdata_common(UserData *, VisitData_Userdata *, size_t);
    void markClosure_common(HksClosure *, VisitData_Closure *, size_t);
    void markCClosure_common(cclosure *, VisitData_CClosure *, size_t);
    void markStruct_common(StructInst *, VisitData_StructInst *, size_t);
    void markGreyStack(size_t);
    void markTObject(HksObject *, VisitData_Header *, size_t);
    void markStateStacks(size_t);
    void markTable_extend(HashTable *, VisitData_Header *, size_t);
    void markStructProto(const StructProto *);
    void processAllCoroutines();
    void cleanWeakTables();
    void finalizeUserdata(lua_State *);
    void processInternList();
    __declspec(noreturn) void yield(VisitData_Header *);
    int increment(lua_State *, GC_Call_Type, int);
};

// src: PC_PDB_2019 0x141a09780
int GarbageCollector::increment(lua_State *callingState, GC_Call_Type callType, int size)
{
    if (m_jumpPoint)
        return 0;
    jmp_buf jumpBuffer;
    m_jumpPoint = &jumpBuffer;
    int result = 0;
    do {
        if (setjmp(jumpBuffer)) {
            m_stepsLeft = m_stepLimit;
        } else {
            switch (m_phase) {
            case 0:
                m_resumeStack.m_numEntries = 0;
                m_startOfStateStackList = 0;
                m_endOfStateStackList = 0;
                m_currentState = 0;
                m_phase = 1;
                markState_extend(m_mainState, 0, 300);
            case 1:
                while (m_resumeStack.m_numEntries > 0) {
                    ResumeData_Entry &entry = m_resumeStack.m_storage[--m_resumeStack.m_numEntries];
                    switch (entry.State.h.m_type) {
                    case 8: {
                        lua_State *state = entry.State.m_state;
                        VisitData_State visit = {0, entry.State};
                        markState_common(state, &visit, 300);
                        break;
                    }
                    case 5: {
                        VisitData_Table visit = {0, entry.Table};
                        if (entry.Table.m_weakness)
                            markWeakTable(entry.Table.m_table, &visit, 299);
                        else
                            markTable_common(entry.Table.m_table, &visit, 300);
                        break;
                    }
                    case 7: {
                        VisitData_Userdata visit = {0, entry.Userdata};
                        markUserdata_common(visit.m_data.m_data, &visit, 300);
                        break;
                    }
                    case 9: {
                        VisitData_Closure visit = {0, entry.Closure};
                        markClosure_common(entry.Closure.m_closure, &visit, 300);
                        break;
                    }
                    case 10: {
                        VisitData_CClosure visit = {0, entry.CClosure};
                        markCClosure_common(entry.CClosure.m_cclosure, &visit, 300);
                        break;
                    }
                    case 12: {
                        VisitData_StructInst visit = {0, entry.Struct};
                        markStruct_common(entry.Struct.m_struct, &visit, 300);
                        break;
                    }
                    }
                }
                markGreyStack(300);
                if (m_safeTableValue.t & 15)
                    markTObject(&m_safeTableValue, 0, 300);
                if (m_safeValue.t & 15)
                    markTObject(&m_safeValue, 0, 300);
                for (LuaObject *obj = m_mainState->m_global->m_luaplusObjectList; obj; obj = obj->next)
                    markTObject(&obj->value, 0, 300);
                markStateStacks(300);
                for (CodeGenerator *gen = m_compiler; gen; gen = gen->m_next)
                    gen->markMethods(methodAndChildrenMarker);
                for (BytecodeReader *r = m_bytecodeReader; r; r = r->m_next)
                    if (Method *method = r->getReadMethod())
                        methodAndChildrenMarker(0, method);
                for (BytecodeWriter *w = m_bytecodeWriter; w; w = hkbInternal_hks_BytecodeWriter_getGcPrev(w))
                    markTable_extend(hkbInternal_hks_BytecodeWriter_getGcTable(w), 0, 300);
                for (size_t i = 0; i < m_mainState->m_global->m_protoSize; ++i)
                    markStructProto(m_mainState->m_global->m_protoList[i]);
                m_memory->m_chunkColor = 1;
                m_phase = 2;
            case 2:
                processAllCoroutines();
                cleanWeakTables();
                m_phase = 3;
                m_lastBlackUD = reinterpret_cast<UserData *>(&m_mainState->m_global->m_userDataList);
                m_activeUD = m_mainState->m_global->m_userDataList.m_next;
            case 3:
                finalizeUserdata(callingState);
                m_phase = 4;
            case 4:
                processInternList();
                m_memory->m_chunkColor = 0;
                m_memory->initializeSweep();
                m_phase = 5;
            case 5:
                m_stepsLeft = m_memory->sweep(m_stepsLeft, m_costs.m_freeChunk, m_costs.m_sweepTraverse, m_target);
                if (m_stepsLeft < m_target)
                    yield(0);
                m_phase = 6;
            case 6:
                double pause = static_cast<double>(m_pauseMultiplier);
                pause *= 0.01;
                double used = static_cast<double>(m_memory->m_used);
                m_pauseTriggerMemoryUsage = static_cast<size_t>(used * pause);
                m_phase = 0;
            }
            result = 1;
        }
    } while (!result && m_target == INT_MIN);
    m_jumpPoint = 0;
    return result;
}
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_increment

// @f4 0x141a09cf0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1638
namespace ns_hkbInternal_hks_GarbageCollector_createFinalizerState {
struct Context {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t counter;
};

struct lua_State {
    uint64_t m_flags;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t m_callStack_m_records;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pending;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    void* unkA8;
};

struct GarbageCollector {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Context* context;
    lua_State* object;
    void createFinalizerState();
};

extern "C" uint8_t hkbInternal_hks_StaticStringCache_s_strings_22_m_flags;
extern "C" uint8_t str_GarbageCollector_luaWrapper_finalizeUser;
extern "C" uint8_t hkbInternal_hks_GarbageCollector_luaWrapper_finalizeUserdata_address;

lua_State* hkbInternal_hksi_lua_newthread(Context* context);
void hkbInternal_hksi_hks_pushnamedcclosure(lua_State* object, void* callback, int arg, void* name, int flags);

void GarbageCollector::createFinalizerState()
{
    lua_State* object = hkbInternal_hksi_lua_newthread(context);
    this->object = object;
    object->unkA8 = &hkbInternal_hks_StaticStringCache_s_strings_22_m_flags;
    hkbInternal_hksi_hks_pushnamedcclosure(this->object, &hkbInternal_hks_GarbageCollector_luaWrapper_finalizeUserdata_address, 0, &str_GarbageCollector_luaWrapper_finalizeUser, 0);
    context->counter += (uint64_t)-16;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_createFinalizerState

// @f4 0x141a09d50  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1669
namespace ns_hkbInternal_hks_GarbageCollector_finalizeUserdata {
// src: PC_PDB_2019 0x141a09d50

namespace hkbInternal {

struct HksObject {
    unsigned int type;
    unsigned int aux;
    unsigned __int64 value;
};

struct lua_State {
    char pad0[0x10];
    void* m_global;
    char pad1[0x48 - 0x18];
    HksObject* m_top;
    HksObject* m_base;
};

namespace hks {

struct State;

enum AllocTypes { ALLOC_USERDATA = 0x1b };

class MemoryManager {
public:
    void release(void* ptr, unsigned __int64 size, AllocTypes type);
};

struct UserData {
    unsigned __int64 header;
    UserData* next;
};

struct VisitData_Header;

void swap_state_contents(State* a, State* b);

class GarbageCollector {
private:
    void finalizeUserdata(lua_State* callingState);
    void createFinalizerState();
    __declspec(noreturn) void yield(VisitData_Header* visit);

    char pad0[0x48];
    lua_State* m_mainState;
    lua_State* m_finalizerState;
    char pad1[0xb8 - 0x58];
    int m_finalizing;
    char pad3[0x148 - 0xbc];
    UserData* m_activeUD;
};

}

int hksi_lua_pcall(lua_State* L, int nargs, int nresults, int errfunc);
float hks_obj_tonumber(lua_State* L, const HksObject* obj);

}

using namespace hkbInternal;
using namespace hkbInternal::hks;

static __forceinline void PushCopyOfTop(lua_State* L)
{
    HksObject* top = L->m_top;
    top[0] = top[-1];
    L->m_top = top + 1;
}

static __forceinline void ClearToLimit(lua_State* L)
{
    HksObject* limit = L->m_base + 1;
    for (HksObject* p = L->m_top; p < limit; ++p)
        p->type = 0;
    L->m_top = limit;
}

void GarbageCollector::finalizeUserdata(lua_State* callingState)
{
    m_finalizing = 1;
    if (!m_finalizerState)
        createFinalizerState();
    swap_state_contents(reinterpret_cast<State*>(callingState), reinterpret_cast<State*>(m_finalizerState));
    PushCopyOfTop(callingState);
    int err = hksi_lua_pcall(callingState, 0, 1, 0);
    while (err != 0) {
        UserData* next = m_activeUD->next;
        ClearToLimit(callingState);
        MemoryManager* memory = static_cast<MemoryManager*>(m_mainState->m_global);
        memory->release(m_activeUD, m_activeUD->header >> 10, ALLOC_USERDATA);
        m_activeUD = next;
        PushCopyOfTop(callingState);
        err = hksi_lua_pcall(callingState, 0, 1, 0);
    }
    int result = 0;
    if (callingState->m_base + 1 >= callingState->m_top)
        result = 0;
    else
        result = static_cast<int>(hks_obj_tonumber(callingState, callingState->m_base + 1));
    ClearToLimit(callingState);
    swap_state_contents(reinterpret_cast<State*>(callingState), reinterpret_cast<State*>(m_finalizerState));
    m_finalizing = 0;
    if (result)
        return;
    yield(0);
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_finalizeUserdata

// @f4 0x141a09ee0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1654
namespace ns_hkbInternal_hks_GarbageCollector_luaWrapper_finalizeUserdata {
struct lua_State;
struct HksGlobal;

struct lua_State
{
    uint8_t pad0[0x10];
    HksGlobal* m10; // +0x10
};

struct HksGlobal
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    uint8_t pad59[0x3f];
    void* m98; // +0x98
};

void hkbInternal_hks_GarbageCollector_finalizeUserdataWorker(void*, void*);
void hkbInternal_hks_GarbageCollector_finalizeALLUserdataWorker(void*, void*);

int hkbInternal_hks_GarbageCollector_luaWrapper_finalizeUserdata(lua_State* s)
{
    if ((unsigned __int64)s->m10->m98 != -1)
    {
        hkbInternal_hks_GarbageCollector_finalizeUserdataWorker(&s->m10->m58, s);
        return 1;
    }
    hkbInternal_hks_GarbageCollector_finalizeALLUserdataWorker(&s->m10->m58, s);
    return 1;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_luaWrapper_finalizeUserdata

// @f4 0x141a09f30  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1749
namespace ns_hkbInternal_hks_GarbageCollector_finalizeUserdataWorker {
// src: PC_PDB_2019 0x141a09f30

namespace hkbInternal {

struct lua_State;

namespace hks {

struct UserData {
    unsigned __int64 m_header;
    void* m_payload;
};

struct GlobalHolder {
    char pad[0x10];
    void* releaseTarget;
};

struct GarbageCollector {
    int m_target;
    int m_stepsLeft;
    char pad0[0x20];
    int m_stepLimit2;
    char pad1[0x1c];
    void* m_holder;
    char pad2[0xf0];
    void* m_lastBlackUD;
    void* m_activeUD;

private:
    void finalizeUserdataWorker(lua_State*);
};

} // namespace hks

struct lua_State {
    char pad0[0x10];
    void* m_global;
    char pad1[0x30];
    void* m_finalizerStack;
    char pad2[0x08];
    int m_status;
};

} // namespace hkbInternal

extern "C" {
    int hkbInternal_hks_GarbageCollector_finalize(hkbInternal::hks::GarbageCollector*, hkbInternal::lua_State*, hkbInternal::hks::UserData*);
    void hkbInternal_hks_MemoryManager_release(void*, hkbInternal::hks::UserData*, unsigned __int64, unsigned int);
}

void hkbInternal::hks::GarbageCollector::finalizeUserdataWorker(lua_State* callingState)
{
    UserData* ud = (UserData*)m_activeUD;
    void* stack;
    if (!ud) goto tail;

    for (;;)
    {
        void* next = ud->m_payload;
        int stepsLeft;
        if ((ud->m_header & 1) == 0)
        {
            UserData* last = (UserData*)m_lastBlackUD;
            last->m_payload = next;
            m_activeUD = ud;
            int steps = hkbInternal_hks_GarbageCollector_finalize(this, callingState, ud);
            GlobalHolder* holder = (GlobalHolder*)m_holder;
            next = ud->m_payload;
            unsigned __int64 size = ud->m_header >> 10;
            hkbInternal_hks_MemoryManager_release(holder->releaseTarget, ud, size, 0x1b);
            stepsLeft = m_stepsLeft - steps;
        }
        else
        {
            m_lastBlackUD = ud;
            ud->m_header &= ~1ull;
            stepsLeft = m_stepsLeft - m_stepLimit2;
        }
        m_activeUD = next;
        if (stepsLeft < m_target) goto finish;
        m_stepsLeft = stepsLeft;
        ud = (UserData*)next;
        if (next) continue;
        goto tail;

    finish:
        stack = callingState->m_finalizerStack;
        *(unsigned int*)((char*)stack + 8) = 0;
        goto common;
    }

tail:
    m_lastBlackUD = (void*)((char*)callingState->m_global + 0x1f0);
    stack = callingState->m_finalizerStack;
    *(float*)((char*)stack + 8) = 1.0f;

common:
    *(unsigned int*)stack = 3;
    callingState->m_finalizerStack = (void*)((char*)stack + 0x10);
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_finalizeUserdataWorker

// @f4 0x141a0a040  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1725
namespace ns_hkbInternal_hks_GarbageCollector_finalizeALLUserdataWorker {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct UserData
        {
            void* field0;
            UserData* field8;
        };

        enum AllocTypes : unsigned int
        {
            ALLOC_USERDATA = 0x1b
        };

        struct HksGlobal
        {
            int field0;
            float field4;
            float field8;
        };

        class GarbageCollector
        {
        public:
            void finalizeALLUserdataWorker(lua_State* callingState);

        private:
            uint8_t pad0[0xb8];
            int m_finalizing;
            uint8_t padBC[0x8c];
            void* m_memory;
            uint8_t pad148[8];
            UserData* m_activeUD;
        };
    }

    struct lua_State
    {
        uint8_t pad0[0x48];
        hks::HksGlobal* m_global;
    };
}

extern "C" int hkbInternal_hks_GarbageCollector_finalize(hkbInternal::hks::GarbageCollector* collector, hkbInternal::lua_State* state, hkbInternal::hks::UserData* userData);
extern "C" void hkbInternal_hks_MemoryManager_release(void* memory, void* ptr, uint64_t size, unsigned int type);

// src: PC_PDB_2019 0x141a0a040
void hkbInternal::hks::GarbageCollector::finalizeALLUserdataWorker(hkbInternal::lua_State* callingState)
{
    UserData* current = *(UserData**)((uint8_t*)this + 0x148);
    hkbInternal::lua_State* state = callingState;
    GarbageCollector* collector = this;
    m_finalizing = 1;
    while (current != 0)
    {
        UserData* next = current->field8;
        *(UserData**)((uint8_t*)this + 0x148) = current;
        hkbInternal_hks_GarbageCollector_finalize(collector, state, current);
        void* memory = *(void**)((uint8_t*)this + 0x48);
        void* manager = *(void**)((uint8_t*)memory + 0x10);
        uint64_t size = (uint64_t)current->field0 >> 10;
        hkbInternal_hks_MemoryManager_release(manager, current, size, ::hkbInternal::hks::Alloc_UserData);
        current = next;
    }
    m_finalizing = 0;
    HksGlobal* global = state->m_global;
    global->field8 = 1.0f;
    global->field0 = 3;
    state->m_global = (HksGlobal*)((uint8_t*)global + 0x10);
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_finalizeALLUserdataWorker

// @f4 0x141a0a0f0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:220
namespace ns_hkbInternal_hks_GarbageCollector_initVisitStack {
struct Stream;

void* hkbInternal_hks_MemoryManager_allocateNoHeader(Stream* allocator, uint64_t size, uint32_t type);
int hkbInternal_hks_OutOfMemoryError(void* state, uint64_t size);

struct GarbageCollector
{
    uint8_t unk00[0x48];
    void* unk48;
    uint8_t unk50[0x8];
    Stream* unk58;
    uint8_t unk60[0x8];
    void* buffer;
    uint32_t unk70;
    uint32_t unk74;
    void initVisitStack();
};

// src: PC_PDB_2019 0x141a0a0f0
void GarbageCollector::initVisitStack()
{
    void* buffer;
    for (;;)
    {
        buffer = hkbInternal_hks_MemoryManager_allocateNoHeader(unk58, 0x400, hkbInternal::hks::Alloc_GC_VisitStack);
        this->buffer = buffer;
        if (buffer != 0)
            break;
        hkbInternal_hks_OutOfMemoryError(unk48, 0x400);
    }
    memset(this->buffer, 0, 0x400);
    unk70 = 0;
    unk74 = 0x20;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_initVisitStack

// @f4 0x141a0a180  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:242
namespace ns_hkbInternal_hks_GarbageCollector_initWeakStack {
// src: PC_PDB_2019 0x141a0a180 (declaration types; members are read and written at byte offsets)

int32_t hkbInternal_hks_OutOfMemoryError(uint8_t*, uint64_t);
uint8_t* hkbInternal_hks_MemoryManager_allocateNoHeader(uint8_t*, uint64_t, int32_t);
void memset_2(uint64_t, uint32_t, uint64_t);

void hkbInternal_hks_GarbageCollector_initWeakStack(uint8_t* self, int32_t initNumAllocated)
{
    uint8_t* v0;
    uint64_t t0;
    uint8_t* allocateNoHeader;
    uint64_t t2;
    uint8_t* allocateNoHeader2;
    t0 = *(uint64_t*)(self + 0x58);
    allocateNoHeader = hkbInternal_hks_MemoryManager_allocateNoHeader((uint8_t*)t0, ((uint64_t)(int64_t)initNumAllocated << (uint8_t)0x4), 0x18);
    *(uint64_t*)(self + 0xa8) = (uint64_t)allocateNoHeader;
    if (((uint64_t)allocateNoHeader == (uint64_t)0)) {
        do {
            hkbInternal_hks_OutOfMemoryError((uint8_t*)*(uint64_t*)(self + 0x48), ((uint64_t)(int64_t)initNumAllocated << (uint8_t)0x4));
            t2 = *(uint64_t*)(self + 0x58);
            allocateNoHeader2 = hkbInternal_hks_MemoryManager_allocateNoHeader((uint8_t*)t2, ((uint64_t)(int64_t)initNumAllocated << (uint8_t)0x4), 0x18);
            *(uint64_t*)(self + 0xa8) = (uint64_t)allocateNoHeader2;
        } while (((uint64_t)allocateNoHeader2 == (uint64_t)0));
        v0 = allocateNoHeader2;
    } else {
        v0 = allocateNoHeader;
    }
    memset_2(*(uint64_t*)(self + 0xa8), 0, ((uint64_t)(int64_t)initNumAllocated << (uint8_t)0x4));
    *(uint32_t*)(self + 0xb4) = (uint32_t)initNumAllocated;
    *(uint32_t*)(self + 0xb0) = 0;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_initWeakStack

// @f4 0x141a0a230  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1597
namespace ns_hkbInternal_hks_GarbageCollector_shutdown {
// src: PC_PDB_2019 0x141a0a230

extern "C" void hkbInternal_hks_MemoryManager_release(void* memory, void* data, unsigned __int64 size, int allocType);
extern "C" void hkbInternal_hks_GarbageCollector_finalizeUserdata(void* collector, void* state);

namespace hkbInternal {

struct GlobalState;
struct _SETJMP_FLOAT128;

// One tracked user data block: its allocated size and the next block of the list.
struct UserData
{
    unsigned __int64 m_size;  // 0x00
    UserData*        m_next;  // 0x08
};

struct lua_State
{
    lua_State*   m_nextState;    // 0x00
    lua_State*   m_prevState;    // 0x08
    GlobalState* m_globalState;  // 0x10
};

// The shared state of a script context; the list of live user data blocks
// starts with a sentinel object at its end.
struct GlobalState
{
    unsigned char m_shared[0x1F0];  // 0x000
    UserData      m_udHead;         // 0x1F0
};

struct HksObject
{
    void* m_object;  // 0x00
    int   m_type;    // 0x08
    int   m_meta;    // 0x0C
};

namespace hks {

// Allocation categories of the collector's work lists.
enum AllocTypes
{
    ALLOC_RESUME_STACK = 23,
    ALLOC_WEAK_STACK   = 24,
    ALLOC_GREY_STACK   = 25,
    ALLOC_REMARK_STACK = 26
};

struct HksGcWeights
{
    unsigned int m_weight[12];  // 0x00
};

struct ResumeEntry
{
    lua_State* m_state;        // 0x00
    HksObject  m_value;        // 0x08
    int        m_stepCount;    // 0x18
    int        m_resumeCount;  // 0x1C
};

struct WeakEntry
{
    UserData* m_userData;  // 0x00
    int       m_kind;      // 0x08
    int       m_flags;     // 0x0C
};

struct GreyEntry
{
    UserData* m_userData;  // 0x00
    int       m_state;     // 0x08
    int       m_flags;     // 0x0C
};

struct ResumeStack
{
    ResumeEntry* m_data;      // 0x00
    unsigned int m_size;      // 0x08
    unsigned int m_capacity;  // 0x0C
};

struct WeakStack
{
    WeakEntry* m_data;      // 0x00
    unsigned int m_size;      // 0x08
    unsigned int m_capacity;  // 0x0C
};

struct GreyStack
{
    GreyEntry*        m_data;      // 0x00
    unsigned __int64  m_size;      // 0x08
    unsigned __int64  m_capacity;  // 0x10
};

struct RemarkStack
{
    UserData**        m_data;      // 0x00
    unsigned __int64  m_size;      // 0x08
    unsigned __int64  m_capacity;  // 0x10
};

class GarbageCollector
{
public:
    void shutdown();

private:
    int          m_target;                        // 0x000
    int          m_stepsLeft;                     // 0x004
    int          m_stepLimit;                     // 0x008
    HksGcWeights m_costs;                         // 0x00C
    int          m_unit;                          // 0x03C
    _SETJMP_FLOAT128* m_jumpPoint;                // 0x040
    lua_State*   m_mainState;                     // 0x048
    lua_State*   m_finalizerState;                // 0x050
    void*        m_memory;                        // 0x058
    int          m_phase;                         // 0x060
    ResumeStack  m_resumeStack;                   // 0x068
    GreyStack    m_greyStack;                     // 0x078
    RemarkStack  m_remarkStack;                   // 0x090
    WeakStack    m_weakStack;                     // 0x0A8
    int          m_finalizing;                    // 0x0B8
    HksObject    m_safeTableValue;                // 0x0C0
    lua_State*   m_startOfStateStackList;         // 0x0D0
    lua_State*   m_endOfStateStackList;           // 0x0D8
    lua_State*   m_currentState;                  // 0x0E0
    HksObject    m_safeValue;                     // 0x0E8
    void*        m_compiler;                      // 0x0F8
    void*        m_bytecodeReader;                // 0x100
    void*        m_bytecodeWriter;                // 0x108
    int          m_pauseMultiplier;               // 0x110
    int          m_stepMultiplier;                // 0x114
    bool         m_stopped;                       // 0x118
    void*        m_gcPolicy;                      // 0x120
    unsigned __int64 m_pauseTriggerMemoryUsage;   // 0x128
    int          m_stepTriggerCountdown;          // 0x130
    unsigned int m_stringTableIndex;              // 0x134
    unsigned int m_stringTableSize;               // 0x138
    UserData*    m_lastBlackUD;                   // 0x140
    UserData*    m_activeUD;                      // 0x148
};

void GarbageCollector::shutdown()
{
    m_jumpPoint = (_SETJMP_FLOAT128*)-1;
    m_stepsLeft = 1;
    m_target = (int)0x80000000u;

    m_lastBlackUD = &m_mainState->m_globalState->m_udHead;
    m_activeUD = m_mainState->m_globalState->m_udHead.m_next;

    hkbInternal_hks_GarbageCollector_finalizeUserdata(this, m_mainState);

    m_mainState->m_globalState->m_udHead.m_next = 0;
    m_finalizerState = 0;

    if (m_greyStack.m_data)
        hkbInternal_hks_MemoryManager_release(m_mainState->m_globalState, m_greyStack.m_data,
                      m_greyStack.m_capacity * sizeof(GreyEntry), ALLOC_GREY_STACK);

    if (m_remarkStack.m_data)
        hkbInternal_hks_MemoryManager_release(m_mainState->m_globalState, m_remarkStack.m_data,
                      m_remarkStack.m_size * sizeof(UserData*), ALLOC_REMARK_STACK);

    if (m_resumeStack.m_data)
        hkbInternal_hks_MemoryManager_release(m_mainState->m_globalState, m_resumeStack.m_data,
                      m_resumeStack.m_capacity * sizeof(ResumeEntry), ALLOC_RESUME_STACK);

    if (m_weakStack.m_data)
        hkbInternal_hks_MemoryManager_release(m_mainState->m_globalState, m_weakStack.m_data,
                      m_weakStack.m_capacity * sizeof(WeakEntry), ALLOC_WEAK_STACK);
}

}}
}   // namespace ns_hkbInternal_hks_GarbageCollector_shutdown

// @f4 0x141a0a340  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1233
void hkbInternal_hks_GarbageCollector_saveTableValue(int64_t self,uint64_t *value)
{
  if (*(int64_t *)(self + 0x40) == 0) {
    *(uint64_t *)(self + 0xc0) = *value;
    *(uint64_t *)(self + 200) = value[1];
  }
  return;
}

// @f4 0x141a0a370  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:2292
int64_t hkbInternal_hks_GarbageCollector_getAllocatedSize(int64_t self)
{
  return (*(int64_t *)(self + 0x98) +
         ((uint64_t)*(uint32_t *)(self + 0xb4) + (uint64_t)*(uint32_t *)(self + 0x74) * 2 +
         *(int64_t *)(self + 0x88)) * 2) * 8;
}

// @f4 0x141a0a3a0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:2273
namespace ns_hkbInternal_hks_GarbageCollector_profileDumpAllocations {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::GarbageCollector), 336 bytes
class GarbageCollector {
public:
    void profileDumpAllocations() const;
};

}
}

// Allocation profiling is not compiled in.
// src: PC_PDB_2019 0x141a0a3a0
void hkbInternal::hks::GarbageCollector::profileDumpAllocations() const
{
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_profileDumpAllocations

// @f4 0x141a0a3b0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1244
namespace ns_hkbInternal_hks_GarbageCollector_clearTableValue {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
namespace hks
{
struct GarbageCollector
{
    uint8_t unknown000[0x40];
    void* jumpPoint;
    uint8_t unknown048[0x78];
    uint32_t safeTableValue;
};
}
}

void hkbInternal_hks_GarbageCollector_clearTableValue(hkbInternal::hks::GarbageCollector* object)
{
    if (object->jumpPoint == 0)
        object->safeTableValue = 0;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_clearTableValue

// @f4 0x141a0a3d0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1252
namespace ns_hkbInternal_hks_GarbageCollector_saveValue {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {
namespace hks {

struct HashTable;

class GarbageCollector
{
public:
    uint8_t unknown000[0xe8];
    uint32_t unknown0e8;
    uint8_t unknown0ec[0x4];
    const HashTable* unknown0f0;
};

class HksObject
{
public:
    uint32_t type;
    uint8_t unknown004[0x4];
    void* value;
};

}
}

void hkbInternal_hks_GarbageCollector_saveValue(hkbInternal::hks::GarbageCollector* object, const hkbInternal::hks::HashTable* value)
{
    object->unknown0f0 = value;
    object->unknown0e8 = 5;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_saveValue

// @f4 0x141a0a3f0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1258
namespace ns_hkbInternal_hks_GarbageCollector_clearValue {
struct GarbageCollector
{
    uint8_t unk000[0xe8];
    uint32_t unk0e8;
    void clearValue();
};

void GarbageCollector::clearValue()
{
    unk0e8 = 0;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_clearValue

// @f4 0x141a0a410  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:308
namespace ns_hkbInternal_hks_GarbageCollector_checkStep {
struct LocalObject;

struct GarbageCollector {
    uint8_t unk00[4];
    uint32_t unk04;
    uint8_t unk08[0x34];
    uint32_t unk3c;
    uint8_t unk40[8];
    void* unk48;
    uint8_t unk50[8];
    struct Object* unk58;
    uint8_t unk60[0xb4];
    uint32_t unk114;
    uint8_t unk118;
    uint8_t unk119[7];
    int (__fastcall* unk120)(void*);
    uint64_t unk128;
    int32_t unk130;
    void checkStep(void* data, uint32_t amount);
};

struct Object {
    uint8_t unk00[0x18];
    uint64_t unk18;
};
int hkbInternal_hks_GarbageCollector_increment(LocalObject*,void*,int,int);

void GarbageCollector::checkStep(void* callingState, uint32_t numAllocs)
{
    unk130 -= numAllocs;
    Object* buffer = unk58;
    if (buffer->unk18 > unk128)
    {
        if (unk130 <= 0)
        {
            if (unk118 == 0)
            {
                int (__fastcall* callback)(void*) = unk120;
                unk130 = 0x13d;
                if (callback == 0 || callback(unk48) == 0)
                {
                    unk04 = unk114 * unk3c * 0x13d;
                    hkbInternal_hks_GarbageCollector_increment((LocalObject*)this, callingState, hkbInternal::hks::GC_CALL_AUTOMATED, 0);
                }
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_checkStep

// @f4 0x141a0a4a0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:2216
namespace ns_hkbInternal_hks_GarbageCollector_writeBarrier {
namespace hkbInternal {

struct ChunkBits
{
    union
    {
        uint64_t m_flags;   // 0x00
        uint8_t m_flagsLow;
    };
    uint64_t m_extra;       // 0x08
};

struct HksObject
{
    uint32_t t;             // 0x00
    ChunkBits* p;           // 0x08
};

namespace hks {

struct GenericChunkHeader
{
    uint64_t m_flags;
};

class GarbageCollector
{
public:
    void writeBarrier(const GenericChunkHeader* to, const HksObject* from);
private:
    void pushGreyStack(const HksObject* obj);
};

// src: PC_PDB_2019 0x141a0a4a0
void GarbageCollector::writeBarrier(const GenericChunkHeader* to, const HksObject* from)
{
    uint32_t type = from->t & 0xf;
    if ((type >= 4 && type <= 10) || type == 12)
    {
        if (to->m_flags & 1)
        {
            if (type == 4 && (from->p->m_extra & 0x8000000000000000ULL))
                return;
            ChunkBits* chunk = from->p;
            if (!(chunk->m_flagsLow & 1))
            {
                chunk->m_flags |= 1;
                if (type != 4)
                    pushGreyStack(from);
            }
        }
    }
}

}}
}   // namespace ns_hkbInternal_hks_GarbageCollector_writeBarrier

// @f4 0x141a0a500  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:2250
void hkbInternal_hks_GarbageCollector_pushTableRehashStack(void* a, void* b);

void hkbInternal_hks_GarbageCollector_tableRehashBarrier(void* a, uint8_t* flags)
{
    if (*flags & 1)
        hkbInternal_hks_GarbageCollector_pushTableRehashStack(a, flags);
}

// @f4 0x141a0a520  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:383
namespace ns_hkbInternal_hks_GarbageCollector_setStepMul {
struct GarbageCollector
{
    int32_t unk00;
    int32_t unk04;
    int32_t unk08;
    uint8_t unk0c[0x30];
    int32_t unk3c;
    uint8_t unk40[0xd4];
    int32_t unk114;
    int32_t setStepMul(int32_t count);
};

int32_t GarbageCollector::setStepMul(int32_t mul)
{
    int32_t previous = unk114;

    if (mul > 0)
    {
        int32_t stride = unk3c;
        unk114 = mul;
        unk00 = 1;
        int32_t total = stride * mul;
        unk08 = total;
        unk04 = total;
    }
    else
    {
        int32_t stride = unk3c;
        unk114 = 1;
        unk00 = (int32_t)0x80000000;
        unk08 = stride;
        unk04 = stride;
    }

    return previous;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_setStepMul

// @f4 0x141a0a570  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:363
namespace ns_hkbInternal_hks_GarbageCollector_stepNonIncremental {
struct GarbageCollector
{
    int flags;
    uint8_t unk04[0x44];
    void* unk48;
    uint8_t unk50[0xd0];
    int (*callback)(void*);
    int stepNonIncremental(void* arg, int count);
};

int hkbInternal_hks_GarbageCollector_increment(GarbageCollector* object, void* arg, int count, int flags);

int GarbageCollector::stepNonIncremental(void* callingState, int callType)
{
    if (callback != 0)
    {
        if (callback(unk48))
            return 0;
    }

    int savedFlags = flags;
    flags = 0x80000000;
    int result = hkbInternal_hks_GarbageCollector_increment(this, callingState, callType, -1);
    flags = savedFlags;
    return result;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_stepNonIncremental

// @f4 0x141a0a5f0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:338
namespace ns_hkbInternal_hks_GarbageCollector_stepIncremental {
// src: PC_PDB_2019 0x141a0a5f0

namespace hkbInternal
{

struct lua_State;

namespace hks
{

enum GC_Call_Type
{
    GC_CALL_NONE = 0
};

class MemoryManager;

// One cost weight per garbage collection step.
class HksGcWeights
{
public:
    int m_weight[12];
};

// A stack of states visited by one collection phase.
template <int N>
class StateStack
{
public:
    lua_State* m_states[N];
};

// A script value: the type tag followed by the value itself.
class HksObject
{
public:
    unsigned int m_type;
    union
    {
        void* p;
        double n;
        bool b;
    } m_value;
};

class GarbageCollector
{
public:
    int stepIncremental(lua_State* callingState, GC_Call_Type callType, int size);

private:
    int increment(lua_State* callingState, GC_Call_Type callType, int size);

public:
    int m_target;                              // 0x00
    int m_stepsLeft;                           // 0x04
    int m_stepLimit;                           // 0x08
    HksGcWeights m_costs;                      // 0x0c
    int m_unit;                                // 0x3c
    void* m_jumpPoint;                         // 0x40
    lua_State* m_mainState;                    // 0x48
    lua_State* m_finalizerState;               // 0x50
    MemoryManager* m_memory;                   // 0x58
    int m_phase;                               // 0x60
    StateStack<2> m_resumeStack;               // 0x68
    StateStack<3> m_greyStack;                 // 0x78
    StateStack<3> m_remarkStack;               // 0x90
    StateStack<2> m_weakStack;                 // 0xa8
    int m_finalizing;                          // 0xb8
    HksObject m_safeTableValue;                // 0xc0
    lua_State* m_startOfStateStackList;        // 0xd0
    lua_State* m_endOfStateStackList;          // 0xd8
    lua_State* m_currentState;                 // 0xe0
    HksObject m_safeValue;                     // 0xe8
    void* m_compiler;                          // 0xf8
    void* m_bytecodeReader;                    // 0x100
    void* m_bytecodeWriter;                    // 0x108
    int m_pauseMultiplier;                     // 0x110
    int m_stepMultiplier;                      // 0x114
    bool m_stopped;                            // 0x118
    int (*m_gcPolicy)(lua_State*);             // 0x120
};

int GarbageCollector::stepIncremental(lua_State* callingState, GC_Call_Type callType, int size)
{
    if (m_gcPolicy && m_gcPolicy(m_mainState))
        return 0;

    if (size)
        m_stepLimit = m_unit * size;

    int previousTarget = m_target;
    m_stepsLeft = m_stepLimit;
    m_target = 1;

    int result = increment(callingState, callType, size);
    m_target = previousTarget;
    return result;
}

} // namespace hks

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_GarbageCollector_stepIncremental

// @f4 0x141a0a680  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:281
namespace ns_hkbInternal_hks_GarbageCollector_initialize {
// Resets the garbage collector and sets up its weights, thresholds and work stacks for a new state.

namespace hkbInternal
{
    namespace hks
    {
        // src: reasoned name
        struct GlobalState
        {
            uint64_t unk000;
            uint64_t unk008;
            uint64_t unk010;
            uint64_t unk018;
            uint64_t unk020;
            uint64_t unk028;
            uint64_t unk030;
            uint64_t unk038;
            uint64_t unk040;
            uint64_t unk048;
            uint64_t unk050;
            uint64_t unk058;
            uint64_t unk060;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            uint64_t unk110;
            uint64_t unk118;
            uint64_t unk120;
            uint64_t unk128;
            uint64_t unk130;
            uint64_t unk138;
            uint64_t unk140;
            uint64_t unk148;
            uint64_t unk150;
            uint64_t unk158;
            uint64_t unk160;
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            uint64_t unk1D0;
            uint64_t unk1D8;
            uint64_t unk1E0;
            uint64_t unk1E8;
            uint64_t unk1F0;
        };
    }

    struct lua_State
    {
        uint64_t unk000;
        uint64_t unk008;
        hks::GlobalState* global;
    };

    namespace hks
    {
        class HksGcWeights
        {
        public:
            void initialize();
            int calculateScale();

            int unk00;
            int unk04;
            int unk08;
            int unk0C;
            int unk10;
            int unk14;
            int unk18;
            int unk1C;
            int unk20;
            int unk24;
            int unk28;
            int unk2C;
        };

        class GarbageCollector
        {
        public:
            void initialize(lua_State* s, int pauseValue, int stepSize, int (*callback)(lua_State*), int weakStackSize);

        private:
            void initVisitStack();
            void initWeakStack(int size);

            uint32_t mode;
            int threshold;
            int debt;
            HksGcWeights weights;
            int scale;
            uint64_t unk040;
            lua_State* state;
            uint64_t unk050;
            GlobalState* global;
            int phase;
            int unk064;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            int pauseValue;
            int stepSize;
            bool enabled;
            int (*callback)(lua_State*);
            uint64_t unk128;
            int unk130;
            int unk134;
            uint64_t unk138;
            uint64_t* globalEntry;
            uint64_t unk148;
        };

        // src: PC_PDB_2019 0x141a0a680
        void GarbageCollector::initialize(lua_State* s, int pause, int stepMultiplier, int (*gcPolicy)(lua_State*), int weakStackSize)
        {
            memset(this, 0, sizeof(*this));
            weights.initialize();
            scale = weights.calculateScale();
            mode = stepMultiplier > 0 ? 1 : 0x80000000;
            state = s;
            global = s->global;
            enabled = true;
            threshold = scale * stepMultiplier;
            debt = scale * stepMultiplier;
            this->callback = gcPolicy;
            phase = 6;
            this->pauseValue = pause;
            this->stepSize = stepMultiplier;
            unk130 = 0x13d;
            globalEntry = &s->global->unk1F0;
            initVisitStack();
            initWeakStack(weakStackSize);
        }
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_initialize

// @f4 0x141a0a770  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:2262
namespace ns_hkbInternal_hks_GarbageCollector_checkDepth {
// src: PC_PDB_2019 0x141a0a770

namespace hkbInternal
{
namespace hks
{

struct VisitData_Header
{
};

// The collector hands its depth to the visitor; only what this check touches is declared here.
class GarbageCollector
{
public:
    void checkDepth(unsigned __int64 depth, VisitData_Header* data);

private:
    __declspec(noreturn) void yield(VisitData_Header* data);

    unsigned char m_unk000[0x100];  // 0x000
};

void GarbageCollector::checkDepth(unsigned __int64 depthCount, VisitData_Header* endOfVisitDataList)
{
    if (depthCount > 300)
        yield(endOfVisitDataList);
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_GarbageCollector_checkDepth

// @f4 0x141a0a7a0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:2301
namespace ns_hkbInternal_hks_GarbageCollector_setWeights {
namespace hkbInternal
{
	namespace hks
	{
		struct HksGcWeights
		{
			int calculateScale();

			int m_initialTimeMs;
			int m_maxTimeMs;
			int m_incrementalWorkUnits;
			int m_workUnitsPerMs;
			int m_maxWorkUnits;
			int m_stepMultiplier;
			int m_pauseMultiplier;
			int m_stringWeight;
			int m_userdataWeight;
			int m_tableWeight;
			int m_closureWeight;
			int m_otherWeight;
		};

		class GarbageCollector
		{
		public:
			void setWeights(const HksGcWeights& weights);

			uint8_t unk00[0xC];
			HksGcWeights m_weights;  // 0C
			int m_scale;             // 3C
		};

		// src: PC_PDB_2019 0x141a0a7a0
		void GarbageCollector::setWeights(const HksGcWeights& weights)
		{
			m_weights = weights;
			m_scale = m_weights.calculateScale();
		}
	}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_setWeights

// @f4 0x141a0a810  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:86
namespace ns_hkbInternal_hks_GarbageCollector_yield {
namespace hkbInternal
{
namespace hks
{
class MemoryManager;

enum AllocTypes
{
    ALLOC_RESUME_STACK = 23  // guessed name; only the value is known
};

class MemoryManager
{
public:
    void* allocateNoHeader(size_t size, AllocTypes type);
    void release(void* memory, size_t size, AllocTypes type);
};

struct HksGlobal
{
    MemoryManager memory;  // field name inferred: the global's memory manager is its first member
};
}

union HksValue
{
    void* ptr;  // other members not used here
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{
struct GenericChunkHeader
{
    uintptr_t flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* next;
};

struct UpValue;
struct CallSite;
struct InternString;

// Layouts not used here (sizes from the lua_State offsets).
struct CallStack
{
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
};

struct ApiStack
{
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
    hks::CallSite* m_callsites;
    int m_numberOfCCalls;
    void* m_context;
    hks::InternString* m_name;
    lua_State* m_next;
    lua_State* m_nextStateStack;
};

namespace hks
{
int OutOfMemoryError(lua_State* s, size_t size);

struct VisitData_Header
{
    VisitData_Header* m_prev;
};

// A resumable visit step: 32 bytes kept after the list header (field meanings unknown).
struct ResumeEntry
{
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
};

struct ResumeVisitData : VisitData_Header
{
    ResumeEntry entry;
};

class GarbageCollector
{
public:
    struct ResumeStack
    {
        ResumeEntry* data;  // guessed names
        int size;
        int capacity;
    };

    int m_target;
    int m_stepsLeft;
    int m_stepLimit;
    int uiUnknown0C;  // HksGcWeights m_costs, not used here
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    int uiUnknown38;
    int m_unit;
    jmp_buf* m_jumpPoint;
    lua_State* m_mainState;
    lua_State* m_finalizerState;
    MemoryManager* m_memory;
    int m_phase;
    ResumeStack m_resumeStack;
    uint64_t uiUnknown78;  // m_greyStack (24 bytes), layout unknown
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
    uint64_t uiUnknown90;  // m_remarkStack (24 bytes), layout unknown
    uint64_t uiUnknown98;
    uint64_t uiUnknownA0;
    uint64_t uiUnknownA8;  // m_weakStack (16 bytes), layout unknown
    uint64_t uiUnknownB0;
    int m_finalizing;
    HksObject m_safeTableValue;
    lua_State* m_startOfStateStackList;
    lua_State* m_endOfStateStackList;
    lua_State* m_currentState;

private:
    void yield(VisitData_Header* endOfVisitDataList);
};

// src: PC_PDB_2019 0x141a0a810
void GarbageCollector::yield(VisitData_Header* endOfVisitDataList)
{
    // Rotate the state stack list so the current state comes first.
    lua_State* current = m_currentState;
    if (current)
    {
        if (current != m_endOfStateStackList)
        {
            lua_State* start = m_startOfStateStackList;
            m_startOfStateStackList = current->m_nextStateStack;
            current->m_nextStateStack = 0;
            m_endOfStateStackList->m_nextStateStack = start;
            m_endOfStateStackList = m_currentState;
        }
        m_currentState = 0;
    }

    if (endOfVisitDataList)
    {
        // Reverse the visit list and count it.
        int count = 0;
        VisitData_Header* first = 0;
        VisitData_Header* node = endOfVisitDataList;
        do
        {
            VisitData_Header* prev = node->m_prev;
            node->m_prev = first;
            first = node;
            node = prev;
            ++count;
        } while (node);

        const int oldSize = m_resumeStack.size;
        const int oldCapacity = m_resumeStack.capacity;
        const int newSize = oldSize + count;
        m_resumeStack.size = newSize;
        if (newSize > oldCapacity)
        {
            const int newCapacity = newSize + 8;
            const size_t bytes = newCapacity * sizeof(ResumeEntry);
            void* data = m_memory->allocateNoHeader(bytes, ALLOC_RESUME_STACK);
            while (!data)
            {
                OutOfMemoryError(m_mainState, bytes);
                data = m_memory->allocateNoHeader(bytes, ALLOC_RESUME_STACK);
            }
            memcpy(data, m_resumeStack.data, oldSize * sizeof(ResumeEntry));
            m_mainState->m_global->memory.release(m_resumeStack.data, oldCapacity * sizeof(ResumeEntry), ALLOC_RESUME_STACK);
            m_resumeStack.data = static_cast<ResumeEntry*>(data);
            m_resumeStack.capacity = newCapacity;
        }

        ResumeEntry* entry = m_resumeStack.data + oldSize;
        VisitData_Header* visit = first;
        do
        {
            *entry++ = static_cast<ResumeVisitData*>(visit)->entry;
            visit = visit->m_prev;
        } while (visit);
    }

    longjmp(*m_jumpPoint, 1);
}
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_yield

// @f4 0x141a0a9d0  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:563
namespace ns_hkbInternal_hks_fillInShortSource {
extern "C" char str_string[];
extern "C" char str_empty_63[];
extern "C" char str_s_s_13[];
extern "C" char str_empty_64[];
extern "C" char str_empty_30[];
extern "C" size_t (*imp_strcspn)(const char*, const char*);

extern "C" void hkbInternal_hkss_stringCopy(char* dest, uint64_t count, const char* src);
extern "C" int hkbInternal_hkss_stringPrint(char* dest, uint64_t count, const char* format, ...);

// src: PC_PDB_2019 0x141a0a9d0
void hkbInternal_hks_fillInShortSource(char* dest, uint64_t destSize, const char* sourcename)
{
    if (!sourcename)
    {
        hkbInternal_hkss_stringPrint(dest, destSize, str_s_s_13, str_string, str_empty_63);
        return;
    }

    if (sourcename[0] == '@')
    {
        uint64_t nameLength = strlen(sourcename);
        if (nameLength > destSize - 7)
        {
            hkbInternal_hkss_stringCopy(dest, 4, str_empty_30);
            hkbInternal_hkss_stringCopy(dest + 3, destSize - 3, sourcename + 8 + (nameLength - destSize));
        }
        else
        {
            hkbInternal_hkss_stringCopy(dest, destSize, sourcename + 1);
        }
    }
    else if (sourcename[0] == '=')
    {
        uint64_t nameLength = strlen(sourcename);
        if (nameLength > destSize)
            nameLength = destSize;
        hkbInternal_hkss_stringCopy(dest, nameLength, sourcename + 1);
    }
    else
    {
        hkbInternal_hkss_stringCopy(dest, 10, str_string);
        uint64_t split = imp_strcspn(sourcename, str_empty_64);
        if (split > destSize - 17)
        {
            split = destSize - 14;
            hkbInternal_hkss_stringCopy(dest + 9, split + 1, sourcename);
            hkbInternal_hkss_stringCopy(dest + 6 + split, 4, str_empty_30);
        }
        else
        {
            uint64_t nameLength = strlen(sourcename);
            if (split < nameLength)
            {
                hkbInternal_hkss_stringCopy(dest + 9, split + 1, sourcename);
                hkbInternal_hkss_stringCopy(dest + 9 + split, 4, str_empty_30);
                split += 3;
            }
            else
            {
                hkbInternal_hkss_stringCopy(dest + 9, split + 1, sourcename);
            }
        }
        hkbInternal_hkss_stringCopy(dest + 9 + split, 3, str_empty_63);
    }
}
}   // namespace ns_hkbInternal_hks_fillInShortSource

// @f4 0x141a0ac20  Havok/script/vm/virtualmachine/HksObject.cpp:77
namespace ns_hkbInternal_hks_obj_isnumber {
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
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3,
            TSTRING = 4,
            TTABLE = 5
        };

        inline int typeOf(const HksObject* o) { return o->t & 0xf; }

        class HashTable
        {
        public:
            HksObject getValue(const HksObject* key) const;
            HksObject getNext(HksObject* key);
        };

        class StructInst
        {
        public:
            HksObject getValue(const HksObject* key) const;
            HksObject getNext(HksObject* key) const;
        };

        class InternString
        {
        public:
            enum
            {
                LENGTH_MASK_HI = 0x3fffffff
            };

            size_t getLength() const { return m_lengthbits & ((size_t(LENGTH_MASK_HI) << 32) | 0xffffffff); }

            InternString* m_next;
            size_t m_lengthbits;
            unsigned int m_hash;
            char m_data[1];
        };

        int stringToNumber(const char* str, size_t length, float& result);
    }

    // 0 on success: n = the object's value as a number (numbers, and strings that parse as one).
    inline int hks_tonumber(const HksObject* x, float& n)
    {
        const int type = hks::typeOf(x);
        if (type == hks::TNUMBER)
        {
            n = x->v.number;
            return 0;
        }
        if (type == hks::TSTRING)
        {
            const hks::InternString* str = static_cast<const hks::InternString*>(x->v.ptr);
            if (hks::stringToNumber(str->m_data, str->getLength(), n))
            {
                return 0;
            }
        }
        return 1;
    }

    // True for numbers and strings convertible to numbers.
    // src: PC_PDB_2019 0x141a0ac20
    int hks_obj_isnumber(lua_State* s, const HksObject* x)
    {
        float n;
        return hks_tonumber(x, n) == 0;
    }
}
}   // namespace ns_hkbInternal_hks_obj_isnumber

// @f4 0x141a0ac90  Havok/script/vm/virtualmachine/HksObject.cpp:576
namespace ns_hkbInternal_hks_obj_newlstringhashed {
// src: PC_PDB_2019 0x141a0ac90
struct InternString;
struct HksGlobal { char pad[0x1a8]; char stringTable; };
struct lua_State { char pad[0x10]; HksGlobal* m_global; };
struct HksObject { int type; int pad; void* value; };
InternString* hkbInternal_hks_StringTable_internHashed(void* table, lua_State* s, const char* str, unsigned long long l, unsigned int hash);
HksObject hkbInternal_hks_obj_newlstringhashed(lua_State* s, const char* str, unsigned long long l, unsigned int hashcode)
{
  HksObject tmp;
  tmp.type = 4;
  tmp.value = hkbInternal_hks_StringTable_internHashed(&s->m_global->stringTable, s, str, l, hashcode);
  HksObject obj;
  obj = tmp;
  return obj;
}
}   // namespace ns_hkbInternal_hks_obj_newlstringhashed

// @f4 0x141a0ace0  Havok/script/vm/virtualmachine/HksObject.cpp:63
struct ValueNode {
    uint32_t flags;
    uint32_t unk04;
    float floatValue;
};

struct RefNode {
    uint64_t unk00;
    uint64_t refBits;
    uint32_t unk10;
    uint32_t unk14;
};

int hkbInternal_hks_stringToNumber(void* data, uint64_t bits, float* out);

float hkbInternal_hks_obj_tonumber(void* unused, ValueNode* node)
{
    uint32_t kind = node->flags & 0xf;

    if (kind == 3)
        return node->floatValue;

    if (kind == 4) {
        RefNode* ref = *(RefNode**)((char*)node + 8);
        float result;
        if (hkbInternal_hks_stringToNumber((char*)ref + 0x14, ref->refBits & 0x3fffffffffffffffULL, &result))
            return result;
    }

    return 0.0f;
}

// @f4 0x141a0ad40  Havok/script/vm/virtualmachine/HksObject.cpp:26
#pragma push_macro("hks_final")
#pragma push_macro("hks_mix")
#pragma push_macro("hks_rot")
namespace ns_hkbInternal_hks_obj_tolstring {
extern const char str_0_8g[];

namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString
        {
        public:
            uint8_t pad00[8];
            uint64_t m_lengthbits;
            uint32_t m_hash;
            char m_data[1];

            uint64_t getLength() const { return m_lengthbits & 0x3fffffffffffffffULL; }
            const char* getData() const { return m_data; }
        };

        unsigned int hashString(const char* str, uint64_t length);

        class StringTable
        {
        public:
            InternString* internHashed(lua_State* s, const char* str, uint64_t len, unsigned int hash);
            InternString* intern(lua_State* s, const char* str, uint64_t len);
        };

        class HksGlobal
        {
        public:
            uint8_t pad000[0x1a8];
            StringTable m_stringTable;
        };
    }

    union HksValue
    {
        float number;
        hks::InternString* str;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State
    {
        uint8_t pad00[0x10];
        hks::HksGlobal* m_global;
    };

    int hkss_stringPrint(char* buffer, uint64_t size, const char* format, ...);

#define hks_rot(x, k) (((x) << (k)) | ((x) >> (32 - (k))))

#define hks_mix(a, b, c) { a -= c; a ^= hks_rot(c, 4); c += b; b -= a; b ^= hks_rot(a, 6); a += c; c -= b; c ^= hks_rot(b, 8); b += a; a -= c; a ^= hks_rot(c, 16); c += b; b -= a; b ^= hks_rot(a, 19); a += c; c -= b; c ^= hks_rot(b, 4); b += a; }

#define hks_final(a, b, c) { c ^= b; c -= hks_rot(b, 14); a ^= c; a -= hks_rot(c, 11); b ^= a; b -= hks_rot(a, 25); c ^= b; c -= hks_rot(b, 16); a ^= c; a -= hks_rot(c, 4); b ^= a; b -= hks_rot(a, 14); c ^= b; c -= hks_rot(b, 24); }

    __forceinline unsigned int hks::hashString(const char* str, uint64_t length)
    {
        unsigned int a, b, c;
        a = b = c = 0x6b6f7265 + (unsigned int)length;
        uint64_t remaining = length < 31 ? length : 31;
        const unsigned int* k = (const unsigned int*)str;
        if (remaining > 12)
        {
            a += k[0];
            b += k[1];
            c += k[2];
            hks_mix(a, b, c);
            remaining -= 12;
            k += 3;
            if (remaining > 12)
            {
                a += k[0];
                b += k[1];
                c += k[2];
                hks_mix(a, b, c);
                remaining -= 12;
                k += 3;
            }
        }
        const unsigned char* k8 = (const unsigned char*)k;
        switch (remaining)
        {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += ((unsigned int)k8[10]) << 8;
        case 10: c += ((unsigned int)k8[9]) << 16;
        case 9:  c += ((unsigned int)k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += ((unsigned int)k8[6]) << 8;
        case 6:  b += ((unsigned int)k8[5]) << 16;
        case 5:  b += ((unsigned int)k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += ((unsigned int)k8[2]) << 8;
        case 2:  a += ((unsigned int)k8[1]) << 16;
        case 1:  a += ((unsigned int)k8[0]) << 24; break;
        case 0:  return c;
        }
        hks_final(a, b, c);
        return c;
    }

    __forceinline hks::InternString* hks::StringTable::intern(lua_State* s, const char* str, uint64_t len)
    {
        return internHashed(s, str, len, hashString(str, len));
    }

    // src: PC_PDB_2019 0x141a0ad40
    const char* hks_obj_tolstring(lua_State* s, HksObject* obj, uint64_t* len)
    {
        int type = obj->t & 0xf;
        switch (type)
        {
        case 3:
        {
            char buff[256];
            uint64_t l = hkss_stringPrint(buff, sizeof(buff), str_0_8g, (double)obj->v.number);
            hks::InternString* str = s->m_global->m_stringTable.intern(s, buff, l);
            if (len)
                *len = str->getLength();
            obj->v.str = str;
            obj->t = 4;
            return str->getData();
        }
        case 4:
        {
            hks::InternString* str = obj->v.str;
            if (len)
                *len = str->getLength();
            return str->getData();
        }
        default:
            if (len)
                *len = 0;
            return 0;
        }
    }
}
}   // namespace ns_hkbInternal_hks_obj_tolstring
#pragma pop_macro("hks_final")
#pragma pop_macro("hks_mix")
#pragma pop_macro("hks_rot")

// @f4 0x141a0b300  Havok/script/vm/virtualmachine/HksObject.cpp:154
namespace ns_hkbInternal_hks_obj_getfenv {
namespace hkbInternal {

struct lua_State;

struct HksObject
{
    unsigned int t;         // 0x00
    void* v;                // 0x08
};

struct HksTable
{
    char pad00[0x10];
    void* env0;             // 0x10
    char pad18[0x78 - 0x18];
    void* env1;             // 0x78
};

struct HksClosure
{
    char pad00[0x18];
    void* env;              // 0x18
};

// src: PC_PDB_2019 0x141a0b300
void hks_obj_getfenv(lua_State* s, const HksObject* obj, HksObject* ret)
{
    void* env = 0;
    int type = obj->t & 0xf;
    switch (type)
    {
    case 9:
        env = ((HksClosure*)obj->v)->env;
        break;
    case 10:
        env = ((HksClosure*)obj->v)->env;
        break;
    case 8:
        env = ((HksTable*)obj->v)->env1;
        break;
    case 7:
        env = ((HksTable*)obj->v)->env0;
        break;
    }
    if (env)
    {
        ret->v = env;
        ret->t = 5;
    }
    else
        ret->t = 0;
}

}
}   // namespace ns_hkbInternal_hks_obj_getfenv

// @f4 0x141a0b360  Havok/script/vm/virtualmachine/HksObject.cpp:192
namespace ns_hkbInternal_hks_obj_setfenv {
struct Node {
    uint8_t unk00[0x10];
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20[0x50];
    uint64_t unk70;
    uint64_t unk78;
};

struct lua_State {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct HksObject {
    uint32_t type;
    uint8_t unk04[4];
    Node* node;
};

struct Payload {
    uint64_t unk00;
    uint64_t unk08;
};

void hkbInternal_hks_GarbageCollector_writeBarrier(void* lock, Node* node);

int hkbInternal_hks_obj_setfenv(lua_State* s, HksObject* obj, Payload* env)
{
    uint32_t type = obj->type & 0xf;

    if (type == 9) {
        obj->node->unk18 = env->unk08;
        void* lock = s->unk10 + 0x58;
        if (*(uint32_t*)((uint8_t*)lock + 0x60) == 1)
            hkbInternal_hks_GarbageCollector_writeBarrier(lock, obj->node);
        return 1;
    }
    if (type == 8) {
        Node* node = obj->node;
        node->unk70 = env->unk00;
        node->unk78 = env->unk08;
        void* lock = s->unk10 + 0x58;
        if (*(uint32_t*)((uint8_t*)lock + 0x60) == 1)
            hkbInternal_hks_GarbageCollector_writeBarrier(lock, obj->node);
        return 1;
    }
    if (type == 7) {
        Node* node = obj->node;
        node->unk10 = env->unk08;
        void* lock = s->unk10 + 0x58;
        if (*(uint32_t*)((uint8_t*)lock + 0x60) == 1)
            hkbInternal_hks_GarbageCollector_writeBarrier(lock, node);
        return 1;
    }
    if (type == 0xa) {
        obj->node->unk18 = env->unk08;
        void* lock = s->unk10 + 0x58;
        if (*(uint32_t*)((uint8_t*)lock + 0x60) == 1)
            hkbInternal_hks_GarbageCollector_writeBarrier(lock, obj->node);
        return 1;
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_obj_setfenv

// @f4 0x141a0b410  Havok/script/vm/virtualmachine/HksObject.cpp:227
namespace ns_hkbInternal_hks_obj_getmetatable {
namespace hkbInternal
{

// src: reasoned names for the object tags and metatable pointer flag
enum HksType
{
    HKS_TNIL = 0,
    HKS_TTABLE = 5,
    HKS_TUSERDATA = 7,
    HKS_TSTRUCT = 12,
    HKS_TYPE_MASK = 15
};

const uint64_t kStructFlag = 1;

// src: reasoned names for the value representations
union HksValue
{
    void* pointer;
    uint64_t bits;
};

// src: PC_PDB_2019 0x141a0b410
struct HksObject
{
    unsigned int t;
    HksValue v;
};

// src: reasoned names for extracting a type or value from an object
static inline int GetType(HksObject object)
{
    return static_cast<int>(object.t & HKS_TYPE_MASK);
}

static inline void* GetPointer(HksObject object)
{
    return object.v.pointer;
}

namespace hks
{

// src: PC_PDB_2019 0x141a0b410 for the base type
class ChunkHeader
{
    uint64_t unknown00;
    uint64_t unknown08;
};

// src: PC_PDB_2019 0x141a1baa0 for getByString
class HashTable : public ChunkHeader
{
public:
    HksObject getByString(HksObject key) const;
    uint64_t metatable; // src: reasoned name
};

// src: reasoned name for a userdata object's metatable
class UserData : public ChunkHeader
{
    uint64_t unknown10;

public:
    uint64_t metatable;
};

// src: reasoned name for a structure instance's metatable
class StructInst : public ChunkHeader
{
    uint64_t unknown10;
    uint64_t unknown18;

public:
    uint64_t metatable;
};

// src: reasoned names for the registry and its interned type names
struct HksGlobal
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    uint64_t unknown0e8;
    uint64_t unknown0f0;
    uint64_t unknown0f8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1a0;
    uint64_t unknown1a8;
    uint64_t unknown1b0;
    uint64_t unknown1b8;
    uint64_t unknown1c0;
    uint64_t unknown1c8;
    HashTable* metatableRegistry;
    uint64_t unknown1d8;
    uint64_t unknown1e0;
    uint64_t unknown1e8;
    uint64_t unknown1f0;
    uint64_t unknown1f8;
    uint64_t unknown200;
    uint64_t internedNameWords[43 * 2]; // Q14: Stored as pairs of words for the interned-name lookup.
};

}

// src: PC_PDB_2019 0x141a0b410
struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

// src: reasoned name for converting an object to a tagged metatable pointer
static inline uint64_t ToMetatable(const HksObject& object)
{
    // Q14: Decode the metatable from the two words of an object.
    struct ObjectWords
    {
        uint64_t tag;
        uint64_t value;
    } words;
    memcpy(&words, &object, sizeof(words));
    unsigned int type = static_cast<unsigned int>(words.tag) & HKS_TYPE_MASK;
    uint64_t metatable = words.value;
    if (type == HKS_TNIL)
        metatable = 0;
    else if (type == HKS_TSTRUCT)
        metatable |= kStructFlag;
    return metatable;
}

// src: PC_PDB_2019 0x141a0b410
int hks_obj_getmetatable(lua_State* s, const HksObject* obj, HksObject* ret)
{
    const int firstTypeName = 27; // src: reasoned name for the type names' starting index
    int type = GetType(*obj);
    uint64_t metatable;

    switch (type)
    {
    case HKS_TTABLE:
        metatable = static_cast<hks::HashTable*>(GetPointer(*obj))->metatable;
        break;
    case HKS_TUSERDATA:
        metatable = static_cast<hks::UserData*>(GetPointer(*obj))->metatable;
        break;
    case HKS_TSTRUCT:
        metatable = static_cast<hks::StructInst*>(GetPointer(*obj))->metatable;
        break;
    default:
    {
        hks::HksGlobal* global = s->m_global;
        const ptrdiff_t nameIndex = static_cast<ptrdiff_t>(type) + firstTypeName;
        const int wordsPerName = 2; // src: size of an interned-name object in words
        HksObject key;
        memcpy(&key, &global->internedNameWords[wordsPerName * nameIndex], sizeof(key));
        metatable = ToMetatable(global->metatableRegistry->getByString(key));
        break;
    }
    }

    if (!metatable)
        return 0;

    if (metatable & kStructFlag)
    {
        ret->t = HKS_TSTRUCT;
        ret->v.bits = metatable & ~kStructFlag;
    }
    else
    {
        ret->t = HKS_TTABLE;
        ret->v.bits = metatable;
    }

    return 1;
}

}
}   // namespace ns_hkbInternal_hks_obj_getmetatable

// @f4 0x141a0b500  Havok/script/vm/virtualmachine/HksObject.cpp:254
void hkbInternal_hks_setMetaTable();

int hkbInternal_hks_obj_setmetatable()
{
    hkbInternal_hks_setMetaTable();
    return 0;
}

// @f4 0x141a0b520  Havok/script/vm/virtualmachine/HksObject.cpp:264
namespace ns_hkbInternal_hks_obj_gettable {
namespace hkbInternal
{
struct lua_State;
struct hksInstruction;

// src: PC_PDB_2019 0x141a0b520
union HksValue
{
    void* ptr;
    uint64_t bits;
    float number;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

enum HksObjectType { TNIL = 0, TTABLE = 5, TSTRUCT = 12 };

namespace hks
{
struct HashTable
{
    HksObject getValue(const HksObject* key) const;
};

class StructInst
{
public:
    HksObject getValue(const HksObject* key) const;
};

HksObject gettable_event_outofline_table(lua_State* s, HksObject table, const HksObject* key, const hksInstruction* pc, unsigned int counter);
HksObject gettable_event_outofline_struct(lua_State* s, HksObject table, const HksObject* key, const hksInstruction* pc, unsigned int counter);
HksObject gettable_event_outofline_other(lua_State* s, HksObject table, const HksObject* key, const hksInstruction* pc, unsigned int counter);
}

inline int ObjectType(HksObject obj) { return obj.t & 0xf; }
inline void* ObjectPointer(HksObject obj) { return obj.v.ptr; }

template <class Container>
inline bool tryGetValue(HksObject& value, HksObject table, const HksObject* key)
{
    const Container* container = static_cast<const Container*>(ObjectPointer(table));
    HksObject found = container->getValue(key);
    if (ObjectType(found) == TNIL)
        return false;
    value = found;
    return true;
}

// src: PC_PDB_2019 0x141a0b520
HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key)
{
    HksObject result;
    const HksObject lookup = table;
    HksObject found;
    return ObjectType(lookup) == TTABLE
        ? (tryGetValue<hks::HashTable>(found, lookup, key)
            ? (result = found)
            : (result = hks::gettable_event_outofline_table(s, lookup, key, 0, 32)))
        : ObjectType(lookup) == TSTRUCT
            ? (tryGetValue<hks::StructInst>(found, lookup, key)
                ? (result = found)
                : (result = hks::gettable_event_outofline_struct(s, lookup, key, 0, 32)))
            : (result = hks::gettable_event_outofline_other(s, lookup, key, 0, 32));
}
}
}   // namespace ns_hkbInternal_hks_obj_gettable

// @f4 0x141a0b680  Havok/script/vm/virtualmachine/HksObject.cpp:273
namespace ns_hkbInternal_hks_obj_getfield {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
struct InternString;
}

struct hksInstruction;

// src: PC_PDB_2019 hkbInternal::HksValue
union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

// src: PC_PDB_2019 hkbInternal::HksObject
struct HksObject
{
    unsigned int t;
    HksValue v;
};

// src: PC_PDB_2019 hkbInternal::HksObjectType (values as the code tests them: the low nibble of HksObject::t)
enum HksObjectType
{
    HKS_NIL = 0x0,
    HKS_TABLE = 0x5,
    HKS_STRUCT = 0xc
};

namespace hks
{

// src: PC_PDB_2019 hkbInternal::hks::HashTable (fields as 0x141a1baa0 reads them)
struct HashTable
{
    unsigned int unk00[7];
    unsigned int m_mask;
    struct HashEntry
    {
        HksObject key;
        HksObject value;
    };
    HashEntry* m_entries;
    HksObject getByString(HksObject key) const;
};

extern const HksObject hkbInternal_hks_NilValue;

// src: reasoned from 0x141a36e80 (hkbInternal::hks pointer hash: folded twice, then masked)
unsigned int hkbInternal_hks_STRING_HASH(unsigned long long mask, const void* pointer)
{
    unsigned long long h = (unsigned long long)pointer;
    h ^= h >> 3;
    h ^= h >> 5;
    return (unsigned int)(h & mask);
}

// The table lookup is carried in this file: the target compiles to the game's bytes only when the compiler can see the
// whole body of this call (hash included), because then it keeps the by-value arguments of the inlined helper in their
// parameter homes after the call. Reconstructed from the function's code; not compared.
// src: PC_PDB_2019 0x141a1baa0
// @f4-second-body 0x141a1baa0
HksObject HashTable::getByString(HksObject key) const
{
    const HashEntry* entries = m_entries;
    if (entries == NULL)
        return hkbInternal_hks_NilValue;
    const unsigned int mask = m_mask;
    const void* pointer = key.v.ptr;
    const unsigned int hash = hkbInternal_hks_STRING_HASH(mask, pointer);
    const unsigned int type = key.t & 0xf;
    const HashEntry* entry = entries + hash;
    while (entry != NULL)
    {
        HksObject entryKey;
        entryKey.t = entry->key.t;
        entryKey.v = entry->key.v;
        if ((entryKey.t & 0xf) == type)
        {
            bool same;
            switch (type)
            {
            case HKS_TABLE:
            case HKS_STRUCT:
                same = entryKey.v.ptr == pointer;
                break;
            case HKS_NIL:
                same = true;
                break;
            default:
                same = entryKey.v.native == key.v.native && entryKey.v.ptr == pointer;
                break;
            }
            if (same)
            {
                HksObject value;
                value.t = entry->value.t;
                value.v = entry->value.v;
                return value;
            }
        }
        // the link to the next entry of the bucket is kept in front of the entry array, one slot per entry
        const unsigned long long index = (unsigned long long)(entry - entries);
        const HashEntry* const* links = (const HashEntry* const*)entries;
        entry = *(links - index - 1);
    }
    return hkbInternal_hks_NilValue;
}

// src: PC_PDB_2019 hkbInternal::hks::StructInst
struct StructInst
{
    // Q14: noalias on the struct lookup: only with it do the key and table copies of the inlined helper share one
    // slot each, as in the game
    __declspec(noalias) HksObject getByString(HksObject key) const;
};

HksObject gettable_event_string_outofline_table(lua_State* s, HksObject table, HksObject key, const hksInstruction* instr, unsigned int loopCount);
HksObject gettable_event_string_outofline_struct(lua_State* s, HksObject table, HksObject key, const hksInstruction* instr, unsigned int loopCount);
HksObject gettable_event_string_outofline_other(lua_State* s, HksObject table, HksObject key, const hksInstruction* instr, unsigned int loopCount);

// src: reasoned (type tag tests on a copy of the object)
__forceinline bool hksIsTable(HksObject o)
{
    return (o.t & 0xf) == HKS_TABLE;
}

__forceinline bool hksIsStruct(HksObject o)
{
    return (o.t & 0xf) == HKS_STRUCT;
}

// Q14: the container pointer is taken from a copy of the object (the game loads the whole object for it)
__forceinline HashTable* hksTableOf(HksObject o)
{
    return o.v.table;
}

__forceinline StructInst* hksStructOf(HksObject o)
{
    return o.v.tstruct;
}

// src: PC_PDB_2019 0x141a50b40 hkbInternal::hks::gettable_event_string
__forceinline HksObject gettable_event_string(lua_State* s, HksObject table, HksObject key, const hksInstruction* pc, unsigned int count)
{
    if (hksIsTable(table))
    {
        // Q14: the found value's scope ends before the slow path
        {
            HksObject result = hksTableOf(table)->getByString(key);
            if ((result.t & 0xf) != HKS_NIL)
                return result;
        }
        return gettable_event_string_outofline_table(s, table, key, pc, count);
    }
    if (hksIsStruct(table))
    {
        // Q14: the found value's scope ends before the slow path
        {
            HksObject result = hksStructOf(table)->getByString(key);
            if ((result.t & 0xf) != HKS_NIL)
                return result;
        }
        return gettable_event_string_outofline_struct(s, table, key, pc, count);
    }
    return gettable_event_string_outofline_other(s, table, key, pc, count);
}
}

// src: PC_PDB_2019 0x141a0b680
HksObject hks_obj_getfield(lua_State* s, HksObject table, HksObject key)
{
    return hks::gettable_event_string(s, table, key, NULL, 0x20);
}
}
}   // namespace ns_hkbInternal_hks_obj_getfield

// @f4 0x141a0b830  Havok/script/vm/virtualmachine/HksObject.cpp:283
namespace ns_hkbInternal_hks_obj_settable {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hks_obj_settable@hkbInternal@@YAXPEAUlua_State@1@PEBUHksObject@1@11@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal { namespace hks {
	struct HashTable : public hkbInternal::hks::ChunkHeader
	{
		class Node;
		void tableInsert(hkbInternal::lua_State * s, hkbInternal::HksObject const * key, hkbInternal::HksObject const * value);
		hkbInternal::hks::Metatable* m_meta;
		unsigned int m_version;
		unsigned int m_mask;
		hkbInternal::hks::HashTable::Node* m_hashPart;
		hkbInternal::HksObject* m_arrayPart;
		unsigned int m_arraySize;
		hkbInternal::hks::HashTable::Node* m_freeNode;
		hkbInternal::hks::HashTable::Node* m_lastNode;
	};
}}
namespace hkbInternal { namespace hks {
	class StructInst : public hkbInternal::hks::ChunkHeader
	{
	public:
		void insert(hkbInternal::lua_State * s, hkbInternal::HksObject const * key, hkbInternal::HksObject const * value);
		hkbInternal::HksValue m_slotStorage[2];
	};
}}
namespace hkbInternal { namespace hks {
	struct Metatable
	{
	};
}}
namespace hkbInternal {
	void hks_obj_settable(hkbInternal::lua_State * s, hkbInternal::HksObject const * tbl, hkbInternal::HksObject const * key, hkbInternal::HksObject const * val);
}
namespace hkbInternal { namespace hks {
	void settable_event_outofline(hkbInternal::lua_State * s, hkbInternal::HksObject table, hkbInternal::HksObject const * key, hkbInternal::HksObject const * value, hkbInternal::hksInstruction const * PC, unsigned int counter);
}}
// ref: Lua 5.1.5 lapi.c lua_settable / luaV_settable fast path (MIT), the base of Havok Script
namespace hkbInternal {
inline unsigned int objType(HksObject o) { return o.t & 0xf; }
inline hks::HashTable* objTable(HksObject o) { return o.v.table; }
inline hks::StructInst* objStruct(HksObject o) { return o.v.tstruct; }
void hks_obj_settable(lua_State* s, const HksObject* tbl, const HksObject* key, const HksObject* val)
{
    if (objType(*tbl) == 5)
    {
        hks::HashTable* h = objTable(*tbl);
        if (!h->m_meta)
        {
            h->tableInsert(s, key, val);
            return;
        }
    }
    else if (objType(*tbl) == 12)
    {
        hks::StructInst* st = objStruct(*tbl);
        if (!st->m_slotStorage[2].ptr)
        {
            st->insert(s, key, val);
            return;
        }
    }
    hks::settable_event_outofline(s, *tbl, key, val, 0, 0x20);
}
}
}   // namespace ns_hkbInternal_hks_obj_settable

// @f4 0x141a0b8c0  Havok/script/vm/virtualmachine/HksObject.cpp:293
namespace ns_hkbInternal_hks_obj_rawget {
namespace hkbInternal {
struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
}

struct HksObject {
    unsigned int taggedType;
    union {
        hks::HashTable* table;
        hks::StructInst* structure;
    } value;
};

namespace hks {
struct HashTable {
    HksObject getValue(const HksObject* key) const;
};

struct StructInst {
    HksObject getValue(const HksObject* key) const;
};
}

// src: PC_PDB_2019 0x141a0b8c0
void hks_obj_rawget(lua_State*, const HksObject* tbl, const HksObject* key, HksObject* ret)
{
    if ((tbl->taggedType & 0xf) == 5) {
        const HksObject res = tbl->value.table->getValue(key);
        memcpy(ret, &res, sizeof(res));
    } else {
        const HksObject res = tbl->value.structure->getValue(key);
        memcpy(ret, &res, sizeof(res));
    }
}

}
}   // namespace ns_hkbInternal_hks_obj_rawget

// @f4 0x141a0b910  Havok/script/vm/virtualmachine/HksObject.cpp:325
namespace ns_hkbInternal_hks_obj_rawgeti {
// src: PC_PDB_2019 0x141a0b910 (symbol map: hkbInternal::hks_obj_rawgeti(lua_State*, HksObject const*, int, HksObject*),
//      hkbInternal::hks::HashTable::getArrayValue(int) const, which returns an HksObject by value; the object the
//      value points to keeps a hash table at +0x28 when it is not a table itself; 0x145b0a498 is the shared nil value)

namespace hkbInternal {

struct lua_State;

enum
{
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5
};

namespace hks {
class HashTable;
}

struct HksObject;

struct HksStructInst
{
    inline HksObject getArrayValue(int index) const;

    uint8_t unk00[0x28];
    hks::HashTable* m_table;   // 28
};

// src: PC_PDB_2019
struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
        int boolean;
        hks::HashTable* table;
        HksStructInst* structInst;
    } v;
};

namespace hks {

class HashTable
{
public:
    HksObject getArrayValue(int index) const;
};

}  // namespace hks

extern const HksObject hkbInternal_hks_NilValue;   // the shared nil value

// The array value of the struct's backing table, nil when it has none
inline HksObject HksStructInst::getArrayValue(int index) const
{
    if (m_table) {
        return m_table->getArrayValue(index);
    }
    return hkbInternal_hks_NilValue;
}

// src: PC_PDB_2019 0x141a0b910
void hks_obj_rawgeti(lua_State* s, const HksObject* tbl, int key, HksObject* ret)
{
    if ((tbl->t & 0xf) == TTABLE) {
        HksObject res = tbl->v.table->getArrayValue(key);   // Q14: named value: the game copies from the stack slot, not through the returned pointer
        *ret = res;
    } else {
        *ret = tbl->v.structInst->getArrayValue(key);
    }
}

}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_obj_rawgeti

// @f4 0x141a0b9a0  Havok/script/vm/virtualmachine/HksObject.cpp:356
namespace ns_hkbInternal_hks_obj_rawset {
// src: PC_PDB_2019 0x141a0b9a0
// hkbInternal::hks_obj_rawset: writes value at key into a script table or a
// struct instance, dispatching on the container's type tag.

namespace hkbInternal {

struct lua_State;

enum HksType
{
    HKS_TTABLE = 5
};

enum { HKS_TMASK = 0xf };

union HksValue
{
    void* p;
    bool b;
    double n;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct HashTable
{
    void tableInsert(lua_State* s, HksObject const* key, HksObject const* value);
};

struct StructInst
{
    void insert(lua_State* s, HksObject const* key, HksObject const* value);
};

} // namespace hks

void hks_obj_rawset(lua_State* s, HksObject const* tbl, HksObject const* key, HksObject const* value)
{
    if ((tbl->t & HKS_TMASK) == HKS_TTABLE)
        ((hks::HashTable*)tbl->v.p)->tableInsert(s, key, value);
    else
        ((hks::StructInst*)tbl->v.p)->insert(s, key, value);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_obj_rawset

// @f4 0x141a0b9d0  Havok/script/vm/virtualmachine/HksObject.cpp:382
namespace ns_hkbInternal_hks_obj_rawseti {
struct HksObject {
    uint32_t type;
    uint32_t unk04;
    void* object;
};

void* hkbInternal_hks_StructInst_ensureBackTableForArrayInsert(void* object, void* first, uint32_t zero1, uint32_t zero2, uint32_t value);
void* hkbInternal_hks_HashTable_insertInteger(void* result, void* first, uint32_t value, void* fourth);

void* hkbInternal_hks_obj_rawseti(void* s, HksObject* tbl, int key, void* value)
{
    if ((tbl->type & 0xf) == 5)
        return hkbInternal_hks_HashTable_insertInteger(tbl->object, s, key, value);

    return hkbInternal_hks_HashTable_insertInteger(hkbInternal_hks_StructInst_ensureBackTableForArrayInsert(tbl->object, s, 0, 0, key), s, key, value);
}
}   // namespace ns_hkbInternal_hks_obj_rawseti

// @f4 0x141a0ba30  Havok/script/vm/virtualmachine/HksObject.cpp:467
namespace ns_hkbInternal_hks_obj_next {
struct HksObject;
struct Object2;
struct Object3;

struct HksObject
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void hkbInternal_hks_StructInst_getNext(void*, void*, void*);
void hkbInternal_hks_HashTable_getNext(void*, void*);

void* hkbInternal_hks_obj_next(void* s, HksObject* tbl, Object3* key, Object2* retval)
{
    StackObj20 res;
    if ((tbl->m0 & 0xf) == 5)
    {
        hkbInternal_hks_HashTable_getNext(tbl->m8, &res);
    }
    else
    {
        hkbInternal_hks_StructInst_getNext(tbl->m8, &res, key);
    }
    retval->m0 = res.m0;
    (&retval->m8)[0] = res.m8;
    if (((*(unsigned char*)&retval->m0) & 0xf) == 0)
    {
        key->m0 = 0;
    }
    return res.m8;
}
}   // namespace ns_hkbInternal_hks_obj_next

// @f4 0x141a0ba90  Havok/script/vm/virtualmachine/HksObject.cpp:503
namespace ns_hkbInternal_hks_obj_objlen {
// Stand-in types: only the members this function touches.
namespace hkbInternal
{
    namespace hks
    {
        struct HashTable
        {
            unsigned int contiguousArraySize() const;
        };

        struct InternString
        {
            size_t m_flags;
            int m_length;
        };

        struct UserData
        {
            size_t m_sizeBits;   // chunk header: size in bits 10 and up, header included
        };

        struct StructInst
        {
            char pad0[0x28];
            HashTable* m_hashTable;
        };
    }

    struct HksObject
    {
        unsigned int t;
        union
        {
            float number;
            hks::InternString* str;
            hks::HashTable* table;
            hks::UserData* userData;
            hks::StructInst* structInst;
        } v;
    };

    struct lua_State;

    int hkss_stringPrint(char* buffer, size_t size, const char* format, ...);

    // src: PC_PDB_2019 0x141a0ba90
    // The length operator without metamethods: string length, array part of a table or struct, userdata size, and
    // for numbers the length of their printed form.
    unsigned __int64 hks_obj_objlen(lua_State* s, const HksObject* obj)
    {
        int type = obj->t & 0xf;
        switch (type)
        {
        case 3:
            {
                char buff[256];
                return hkss_stringPrint(buff, 256, "%0.8g", obj->v.number);
            }
        case 4:
            return obj->v.str->m_length;
        case 5:
            return obj->v.table->contiguousArraySize();
        case 7:
            return (obj->v.userData->m_sizeBits >> 10) - 0x20;
        case 12:
            {
                hks::HashTable* table = obj->v.structInst->m_hashTable;
                return table ? table->contiguousArraySize() : 0;
            }
        default:
            return 0;
        }
    }
}
}   // namespace ns_hkbInternal_hks_obj_objlen

// @f4 0x141a0bb60  Havok/script/vm/virtualmachine/HksObject.cpp:566
namespace ns_hkbInternal_hks_obj_gc_write_barrier {
struct Inner
{
    char pad00[0x60];
    int unk60;
};

struct lua_State
{
    char pad00[0x10];
    char* unk10;
};

void hkbInternal_hks_GarbageCollector_writeBarrier(void* arg);

void hkbInternal_hks_obj_gc_write_barrier(lua_State* s)
{
    Inner* inner = (Inner*)(s->unk10 + 0x58);
    if (inner->unk60 == 1)
        hkbInternal_hks_GarbageCollector_writeBarrier(inner);
}
}   // namespace ns_hkbInternal_hks_obj_gc_write_barrier

// @f4 0x141a0bb80  Havok/script/vm/virtualmachine/hksobject_struct.cpp:26
namespace ns_hkbInternal_hks_obj_rawgetslot_outofline {
// src: PC_PDB_2019 0x141a0bb80

namespace hkbInternal
{
enum HksObjectType
{
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12
};

namespace hks
{
class InternString;
class StructInst;
class StructProto;
class StructSlot;
class HksGlobal;
struct UpValue;
struct CallSite;

class ChunkHeader
{
public:
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

class StructSlot
{
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned int m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
};

class StructProto
{
public:
    const StructSlot* findSlot(InternString* name) const
    {
        for (unsigned __int64 i = 0; i < m_slotsSize; ++i)
        {
            if (m_slots[i].m_name == name)
                return &m_slots[i];
        }
        return 0;
    }

    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];
};
} // namespace hks

union HksValue
{
    void* ptr;
    unsigned int native;
    int boolean;
    float number;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{
class StructInst : public ChunkHeader
{
public:
    const StructProto* getProto() const
    {
        return static_cast<const StructProto*>(m_slotStorage[1].ptr);
    }

    unsigned int getSlotType(unsigned __int64 position) const
    {
        return reinterpret_cast<const unsigned char*>(&m_slotStorage[position & ~7ull])[position & 7] & 0xf;
    }

    HksValue m_slotStorage[2];
};

struct CallStack
{
    void* m_records;
    void* m_lastrecord;
    void* m_current;
    unsigned int m_current_lua_pc;
    void* m_current_c_closure;
    void* m_current_lua_closure;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};
} // namespace hks

struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

inline void pushObject(lua_State* s, const HksObject& obj)
{
    // Q14: keep the redundant s->m_apistack.top read before updating top so
    // the register allocator assigns proto to r11 and s to rbx.
    HksObject* top = s->m_apistack.top;
    *s->m_apistack.top = obj;
    s->m_apistack.top = top + 1;
}

inline void pushNil(lua_State* s)
{
    // Q14: keep the redundant s->m_apistack.top read before updating top so
    // the register allocator assigns proto to r11 and s to rbx.
    HksObject* top = s->m_apistack.top;
    s->m_apistack.top->t = TNIL;
    s->m_apistack.top = top + 1;
}

inline HksObject slotValue(const hks::StructInst* instance, const hks::StructSlot* slot)
{
    // Q14: read slot->m_slotPosIndex directly in both expressions so the slot
    // value stays in rdx instead of r8.
    HksObject value;
    value.t = instance->getSlotType(slot->m_slotPosIndex);
    value.v = instance->m_slotStorage[slot->m_slotPosIndex];
    return value;
}

// src: PC_PDB_2019 0x141a0bb80
void hks_obj_rawgetslot_outofline(lua_State* s, const hks::StructInst* st, hks::InternString* iname)
{
    const hks::StructSlot* slot = st->getProto()->findSlot(iname);
    if (!slot)
    {
        pushNil(s);
        return;
    }
    pushObject(s, slotValue(st, slot));
}
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_obj_rawgetslot_outofline

// @f4 0x141a0bc30  Havok/script/vm/virtualmachine/hksobject_struct.cpp:83
namespace ns_hkbInternal_hks_obj_rawsetslot_outofline {
namespace hkbInternal {
struct lua_State;
namespace hks {
class InternString;
class StructInst;
class StructProto;
class GenericChunkHeader {
public:
    unsigned __int64 m_flags;
};
class ChunkHeader : public GenericChunkHeader {
public:
    ChunkHeader* m_next;
};
}
union HksValue {
    hks::StructInst* structure;
    hks::StructProto* proto;
    unsigned char tags[8];
};
struct HksObject {
    unsigned int t;
    HksValue v;
};
namespace hks {
class StructSlot {
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int m_specialSlot;
    unsigned char m_slotIndex, m_slotPosIndex;
};
class StructProto {
public:
    size_t m_slotsSize;
    int m_hasMeta, m_hasBacking, m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];

    const StructSlot* findSlot(InternString* name) const {
        for (size_t i = 0; i < m_slotsSize; ++i) {
            if (m_slots[i].m_name == name)
                return &m_slots[i];
        }
        return 0;
    }
};
class StructInst : public ChunkHeader {
public:
    // The allocation appends slot groups after the two header slots.
    HksValue m_slotStorage[2];
    StructProto* proto() const { return m_slotStorage[1].proto; }
    void set(const StructSlot* slot, const HksObject* value) {
        const unsigned int pos = slot->m_slotPosIndex;
        m_slotStorage[pos & ~size_t(7)].tags[pos % 8] = value->t & 15;
        m_slotStorage[slot->m_slotPosIndex] = value->v;
    }
};
class GarbageCollector {
public:
    unsigned char collectorData[0x60];
    int m_phase;
    void writeBarrier(const GenericChunkHeader*, const HksObject*);
};
struct HksGlobal {
    unsigned char memoryManager[0x58];
    GarbageCollector m_collector;
};
namespace StructUtil {
void throwTypeError(lua_State*, const StructSlot*, const HksObject*, const char*, ...);
}
}
struct lua_State {
    hks::ChunkHeader m_header;
    hks::HksGlobal* m_global;
    unsigned char callStack[0x30];
    struct ApiStack { HksObject* top; HksObject* base; HksObject* allocTop; HksObject* bottom; } m_apistack;
};
extern const char str_Attempt_to_hks_rawsetslot_on_an_undefine[47]; // Error text for assignment to a missing slot.
void hksi_lua_pushlstring(lua_State*, const char*, size_t);
int hksi_lua_error(lua_State*);

// src: PC_PDB_2019 0x141a0bc30
void hks_obj_rawsetslot_outofline(lua_State* s, hks::StructInst* st, hks::InternString* iname)
{
    const hks::StructSlot* slot = st->proto()->findSlot(iname);
    if (!slot) {
        hksi_lua_pushlstring(s, str_Attempt_to_hks_rawsetslot_on_an_undefine, sizeof(str_Attempt_to_hks_rawsetslot_on_an_undefine) - 1);
        hksi_lua_error(s);
        return;
    }

    const HksObject* top = s->m_apistack.top;
    const HksObject* value = top - 1;
    unsigned int type = top[-1].t & 15;
    if (type && slot->m_type &&
        (type != slot->m_type ||
         (slot->m_type == 12 && value->v.structure->proto()->m_protoIndex != slot->m_protoIndex))) {
        hks::StructUtil::throwTypeError(s, slot, value, "Assignment check in hks_rawsetslot failed:");
    }
    st->set(slot, value);
    hks::GarbageCollector& gc = s->m_global->m_collector;
    if (gc.m_phase == 1)
        gc.writeBarrier(st, value);
}
}
}   // namespace ns_hkbInternal_hks_obj_rawsetslot_outofline

// @f4 0x141a0bd80  Havok/script/vm/virtualmachine/HksObject.cpp:410
namespace ns_hkbInternal_hks_obj_rawget_array {
// src: PC_PDB_2019 0x141a0bd80
// hkbInternal::hks_obj_rawget_array (Havok Script runtime)
namespace hkbInternal {

struct lua_State;

struct HksObject {
    unsigned long long t;
    void* ptr;
};

namespace hks {

struct HashTable {
    HksObject getValueFromArrayPart(int index);
    HksObject getArrayValue(int index) const;

    unsigned long long unk00;
};

}

struct HksUserData {
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    hks::HashTable* metatable;
};

extern unsigned long long hkbInternal_hks_NilValue;
extern unsigned long long hkbInternal_hks_NilValue_v_cClosure;

HksObject hks_obj_rawget_array(lua_State* s, const HksObject* objectToGet, int arrayIndex)
{
    if ((static_cast<unsigned int>(objectToGet->t) & 0xf) == 5)
        return static_cast<hks::HashTable*>(objectToGet->ptr)->getValueFromArrayPart(arrayIndex);
    hks::HashTable* table = static_cast<HksUserData*>(objectToGet->ptr)->metatable;
    HksObject value;
    if (table) {
        HksObject found = table->getArrayValue(arrayIndex);
        void*& hi = value.ptr;
        unsigned long long& lo = value.t;
        hi = found.ptr;
        lo = found.t;
    } else {
        void*& hi = value.ptr;
        unsigned long long& lo = value.t;
        hi = reinterpret_cast<void*>(hkbInternal_hks_NilValue_v_cClosure);
        lo = hkbInternal_hks_NilValue;
    }
    return value;
}

}
}   // namespace ns_hkbInternal_hks_obj_rawget_array

// @f4 0x141a0be20  Havok/script/vm/virtualmachine/HksObject.cpp:438
namespace ns_hkbInternal_hks_obj_rawset_array {
struct HksObject;

struct HksObject
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void hkbInternal_hks_HashTable_insertInteger(void*, void*, int, void*);
void hkbInternal_hks_HashTable_insertValueIntoArrayPart(void*, void*, int, void*);
void* hkbInternal_hks_StructInst_ensureBackTableForArrayInsert(void*, void*, int, int, int);

void hkbInternal_hks_obj_rawset_array(void* s, HksObject* objectToSet, int arrayIndex, void* value)
{
    if ((objectToSet->m0 & 0xf) == 5)
    {
        hkbInternal_hks_HashTable_insertValueIntoArrayPart(objectToSet->m8, s, arrayIndex, value);
        return;
    }
    void* result = hkbInternal_hks_StructInst_ensureBackTableForArrayInsert(objectToSet->m8, s, 0, 0, arrayIndex);
    hkbInternal_hks_HashTable_insertInteger(result, s, arrayIndex, value);
}
}   // namespace ns_hkbInternal_hks_obj_rawset_array

// @f4 0x141a0bea0  Havok/script/vm/virtualmachine/HksObject.cpp:534
namespace ns_hkbInternal_hks_obj_rawlength {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    namespace hks
    {
        class HashTable
        {
        public:
            unsigned int contiguousArraySize() const;
        };
    }

    struct lua_State;

    struct HksObject
    {
        uint32_t type;
        uint8_t unknown004[0x4];
        void* object;
    };

    struct ArrayData
    {
        uint8_t unknown000[0x28];
        hks::HashTable* table;
        uint32_t length;
    };

    unsigned __int64 hks_obj_rawlength(lua_State* state, const HksObject* object);
}

unsigned __int64 hkbInternal::hks_obj_rawlength(hkbInternal::lua_State* s, const hkbInternal::HksObject* objectToGet)
{
    uint32_t kind = objectToGet->type & 0xf;
    if (kind == 5)
    {
        const ArrayData* data = (const ArrayData*)objectToGet->object;
        return data->length;
    }
    if (kind == 0xc)
    {
        const ArrayData* data = (const ArrayData*)objectToGet->object;
        hks::HashTable* table = data->table;
        return table != NULL ? table->contiguousArraySize() : 0;
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_obj_rawlength

// @f4 0x141a0bf00  Havok/script/vm/virtualmachine/HksObject.cpp:612
namespace ns_hkbInternal_hks_obj_markUsedForReffing {
namespace hkbInternal {
struct lua_State { };
struct HksObject { uint32_t type; uint32_t unk04; void* field08; };
int hks_obj_markUsedForReffing(lua_State* s, const HksObject* tableObject);
}
extern "C" int hkbInternal_hks_HashTable_prepareForReffing(void* obj, hkbInternal::lua_State* s);

// src: PC_PDB_2019 0x141a0bf00
int hkbInternal::hks_obj_markUsedForReffing(lua_State* s, const HksObject* tableObject)
{
    if ((tableObject->type & 0xf) == 5) return hkbInternal_hks_HashTable_prepareForReffing(tableObject->field08, s);
    void* table = tableObject->field08;
    void* target = *(void**)((char*)table + 0x28);
    return hkbInternal_hks_HashTable_prepareForReffing(target, s);
    return hkbInternal_hks_HashTable_prepareForReffing(tableObject->field08, s);
}
}   // namespace ns_hkbInternal_hks_obj_markUsedForReffing

// @f4 0x141a0bf30  Havok/script/vm/virtualmachine/kernel/closure.cpp:19
namespace ns_hkbInternal_hks_cclosure_Create {
namespace hkbInternal {

struct HksObject
{
    unsigned __int64 value;
    unsigned __int64 type;
};

struct lua_State;

namespace hks {

struct HashTable;
struct InternString;

enum AllocTypes { ALLOC_CCLOSURE = 3 };

void* getMemoryNoSweep(lua_State* s, unsigned __int64 size, AllocTypes type);
HashTable* GetCurrentCallingEvironment(lua_State* s);

struct ChunkHeader
{
    char pad[16];
};

}

struct lua_State : hks::ChunkHeader
{
    void* m_global;                 // 0x10
    char m_callStack[0x30];         // 0x18
    HksObject* top;                 // 0x48
};

namespace hks {

struct cclosure : ChunkHeader
{
    int (*m_function)(lua_State*);  // 0x10
    HashTable* m_env;               // 0x18
    short m_numUpvalues;            // 0x20
    short m_flags;                  // 0x22
    InternString* m_name;           // 0x28
    HksObject m_upvalues[1];        // 0x30

    static cclosure* Create(lua_State* s, int (*function)(lua_State*), int num_upvalues, int internal, int profilerTreatClosureAsFunc);
};

// src: PC_PDB_2019 0x141a0bf30
cclosure* cclosure::Create(lua_State* s, int (*function)(lua_State*), int num_upvalues, int internal, int profilerTreatClosureAsFunc)
{
    cclosure* c = (cclosure*)getMemoryNoSweep(s, ((__int64)num_upvalues + 3) * sizeof(HksObject), ALLOC_CCLOSURE);
    c->m_function = function;
    c->m_env = GetCurrentCallingEvironment(s);
    c->m_numUpvalues = (short)num_upvalues;
    c->m_flags = 0;
    if (internal)
        c->m_flags = 1;
    if (profilerTreatClosureAsFunc)
        c->m_flags |= 4;
    HksObject* src = s->top - (__int64)num_upvalues;
    for (int i = 0; i < num_upvalues; ++i)
        c->m_upvalues[i] = src[i];
    c->m_name = 0;
    return c;
}

}
}
}   // namespace ns_hkbInternal_hks_cclosure_Create

// @f4 0x141a0c060  Havok/script/vm/virtualmachine/hksstruct.cpp:41
namespace ns_hkbInternal_hks_StructSlot_getUserFriendlyName {
struct StructSlot
{
    uint8_t* data;
    uint32_t unk08;
    uint32_t kind;
    const char* getUserFriendlyName();
};

const char* StructSlot::getUserFriendlyName()
{
    switch (kind)
    {
    case 0:
        return (const char*)(data + 0x14);
    case 1:
        return "meta";
    case 2:
        return "proxytable";
    case 3:
        return "__structure_internals__";
    default:
        return 0;
    }
}
}   // namespace ns_hkbInternal_hks_StructSlot_getUserFriendlyName

// @f4 0x141a0c0a0  Havok/script/vm/virtualmachine/hksstruct.cpp:89
namespace ns_hkbInternal_hks_StructSlot_ctor {
// src: PC_PDB_2019 0x141a0c0a0
namespace hkbInternal {
namespace hks {
struct InternString;
struct StructSlot {
  InternString* m_name;
  unsigned short m_protoIndex;
  unsigned char m_type;
  int m_specialSlot;
  unsigned char m_slotIndex;
  unsigned char m_slotPosIndex;
  StructSlot(InternString* name, unsigned short protoIndex, unsigned int type, unsigned int slotIndex);
};
StructSlot::StructSlot(InternString* name, unsigned short protoIndex, unsigned int type, unsigned int slotIndex)
{
  m_name = name;
  m_protoIndex = protoIndex;
  m_type = (unsigned char)type;
  m_slotIndex = (unsigned char)slotIndex;
  m_slotPosIndex = (unsigned char)((unsigned long long)slotIndex / 7 * 8 + 1 + (unsigned long long)slotIndex % 7);
}
}
}
}   // namespace ns_hkbInternal_hks_StructSlot_ctor

// @f4 0x141a0c100  Havok/script/vm/virtualmachine/hksstruct.cpp:65
namespace ns_hkbInternal_hks_StructProto_ctor {
namespace hkbInternal {struct lua_State;enum HksObjectType {TNIL=0};namespace hks {
class InternString;
extern "C" InternString hkbInternal_hks_StaticStringCache_s_strings_25_m_flags;
enum StructSlotType {SLOT_DEFAULT=3};
struct StructSlot {InternString* m_name;unsigned short m_protoIndex;unsigned char m_type;StructSlotType m_specialSlot;unsigned char m_slotIndex,m_slotPosIndex;
 StructSlot(){memset(this,0,sizeof(*this));m_slotPosIndex=0;m_name=&hkbInternal_hks_StaticStringCache_s_strings_25_m_flags;m_specialSlot=SLOT_DEFAULT;}
};
class StructProto {public:unsigned __int64 m_slotsSize;int m_hasMeta,m_hasBacking,m_isForward;unsigned short m_protoIndex;InternString* m_name;StructSlot m_slots[1];
 StructProto(lua_State*,InternString*);protected:void addMeta(lua_State*,HksObjectType,const StructProto*);void addBacking(lua_State*);
};
}}
extern "C" hkbInternal::hks::InternString hkbInternal_hks_StaticStringCache_s_strings_25_m_flags;
// src: PC_PDB_2019 0x141a0c100
hkbInternal::hks::StructProto::StructProto(lua_State* s,InternString* name):m_slotsSize(0),m_hasMeta(0),m_hasBacking(0),m_isForward(0),m_protoIndex(1023),m_name(name){
 ++m_slotsSize;addMeta(s,TNIL,0);addBacking(s);m_hasMeta=0;m_hasBacking=0;
}
}   // namespace ns_hkbInternal_hks_StructProto_ctor

// @f4 0x141a0c190  Havok/script/vm/virtualmachine/hksstruct.cpp:188
namespace ns_hkbInternal_hks_StructProto_canAddSlot {
struct StructProto;

struct StructProto
{
    void* __restrict m0; // +0x0
    uint32_t canAddSlot();
};


uint32_t StructProto::canAddSlot()
{
    auto t1 = m0;
    return ((unsigned __int64)(((((((((t1))))))))) < 0xe0);
}
}   // namespace ns_hkbInternal_hks_StructProto_canAddSlot

// @f4 0x141a0c1b0  Havok/script/vm/virtualmachine/hksstruct.cpp:194
uint64_t hkbInternal_hks_StructProto_checkNewSlotName(uint64_t *self,uint64_t name)
{
  uint64_t *value1;
  uint64_t index;

  index = 0;
  if (*self != 0) {
    value1 = self + 4;
    do {
      if (*value1 == name) {
        return 0;
      }
      index = index + 1;
      value1 = value1 + 3;
    } while (index < *self);
  }
  return 1;
}

// @f4 0x141a0c1e0  Havok/script/vm/virtualmachine/hksstruct.cpp:134
void hkbInternal_hks_StructProto_addSlotImpl(void*, void*, int, int);

void hkbInternal_hks_StructProto_addSlot_hkbScriptInternal(void* apArg1, void* apArg2)
{
    hkbInternal_hks_StructProto_addSlotImpl(apArg1, apArg2, hkbInternal::TNIL, 0xffff);
}

// @f4 0x141a0c200  Havok/script/vm/virtualmachine/hksstruct.cpp:142
namespace ns_hkbInternal_hks_StructProto_addSlot_HksObjectType {
void hkbInternal_hks_StructProto_addSlotImpl(void*, void*, void*, int);

void hkbInternal_hks_StructProto_addSlot_HksObjectType(void* apArg1, void* name, void* type)
{
    hkbInternal_hks_StructProto_addSlotImpl(apArg1, name, type, 0xffff);
}
}   // namespace ns_hkbInternal_hks_StructProto_addSlot_HksObjectType

// @f4 0x141a0c220  Havok/script/vm/virtualmachine/hksstruct.cpp:152
namespace ns_hkbInternal_hks_StructProto_addSlot_hkbScriptInternal_2 {
struct StructProto;

struct StructProto
{
    uint8_t pad0[0x14];
    unsigned short m14; // +0x14
};

void hkbInternal_hks_StructProto_addSlotImpl(void*, void*, int, int);

void hkbInternal_hks_StructProto_addSlot_hkbScriptInternal_2(void* apArg1, void* name, StructProto* proto)
{
    hkbInternal_hks_StructProto_addSlotImpl(apArg1, name, 0xc, proto->m14);
}
}   // namespace ns_hkbInternal_hks_StructProto_addSlot_hkbScriptInternal_2

// @f4 0x141a0c240  Havok/script/vm/virtualmachine/hksstruct.cpp:182
namespace ns_hkbInternal_hks_StructProto_enableBacking {
struct StructProto;

struct StructProto
{
    uint8_t pad0[0xc];
    int mc; // +0xc
    void enableBacking();
};


void StructProto::enableBacking()
{
    mc = 1;
}
}   // namespace ns_hkbInternal_hks_StructProto_enableBacking

// @f4 0x141a0c250  Havok/script/vm/virtualmachine/hksstruct.cpp:115
namespace ns_hkbInternal_hks_StructProto_enableMeta_hkbScriptInternal {
struct Object;
struct StructProto;

struct Object
{
    bool pad0[0x8];
    int m8; // +0x8
    char padc[0x34];
    unsigned short m40; // +0x40
    unsigned char m42; // +0x42
    int hkbInternal_hks_StructProto_enableMeta(StructProto* apArg2) throw();
};

struct StructProto
{
    uint8_t pad0[20];
    unsigned short m14; // +0x14
};


int Object::hkbInternal_hks_StructProto_enableMeta(StructProto* proto)
{
    this->m8 = 1;
    this->m42 = 0xc;
    auto t1 = proto->m14;
    this->m40 = proto->m14;
    return (((t1)));
}
}   // namespace ns_hkbInternal_hks_StructProto_enableMeta_hkbScriptInternal

// @f4 0x141a0c270  Havok/script/vm/virtualmachine/hksstruct.cpp:123
namespace ns_hkbInternal_hks_StructProto_enableMeta_HksObjectType {
// src: PC_PDB_2019 0x141a0c270
namespace hkbInternal
{
enum HksObjectType
{
    TYPE_NONE = 0,
    TYPE_STRUCT = 1
};

namespace hks
{

struct InternString;

struct StructSlot
{
    unsigned __int64 unk00;
    unsigned short f08;
    unsigned char f0a;
    unsigned char unk0b;
    void* unk10;
};

class StructProto
{
public:
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[2];
    void enableMeta(HksObjectType eType);
};

}}

void hkbInternal::hks::StructProto::enableMeta(hkbInternal::HksObjectType eType)
{
    m_hasMeta = 1;
    m_slots[1].f0a = (unsigned char)eType;
    m_slots[1].f08 = 0;
}
}   // namespace ns_hkbInternal_hks_StructProto_enableMeta_HksObjectType

// @f4 0x141a0c290  Havok/script/vm/virtualmachine/hksstruct.cpp:338
namespace ns_hkbInternal_hks_StructProto_isEqual {
namespace hkbInternal { namespace hks {

struct InternString { char dummy; };
struct StructSlot
{
    unsigned __int64 m_a;
    unsigned short m_b;
    unsigned char m_c;
    unsigned int m_d;
    unsigned char m_e;
    unsigned char m_f;
    char m_pad[6];
};

inline bool slotsEqual(const StructSlot& a, const StructSlot& b)
{
    return b.m_a == a.m_a && b.m_b == a.m_b && b.m_c == a.m_c &&
           b.m_d == a.m_d && b.m_e == a.m_e && b.m_f == a.m_f;
}

class StructProto
{
public:
    int isEqual(const StructProto* other) const;
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];
};

// src: PC_PDB_2019 0x141a0c290
int StructProto::isEqual(const StructProto* other) const
{
    if (m_name != other->m_name)
        return 0;
    if (m_slotsSize != other->m_slotsSize)
        return 0;
    if (m_hasMeta != other->m_hasMeta)
        return 0;
    if (m_hasBacking != other->m_hasBacking)
        return 0;
    for (unsigned __int64 i = 0; i < m_slotsSize; ++i)
        if (!slotsEqual(other->m_slots[i], m_slots[i]))
            return 0;
    return 1;
}

}}
}   // namespace ns_hkbInternal_hks_StructProto_isEqual

// @f4 0x141a0c320  Havok/script/vm/virtualmachine/hksstruct.cpp:922
namespace ns_hkbInternal_hks_StructProto_isEqualForLoading {
extern const char *hkbInternal_hks_s_compilerTypeName[];

namespace hkbInternal {
struct lua_State;
const char *hksi_lua_pushfstring(lua_State *, const char *, ...);
namespace hks {
class InternString {
  public:
    void *m_next;
    size_t m_lengthbits;
    unsigned m_hash;
    char m_data[30];
};
class StructSlot {
  public:
    InternString *m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int m_specialSlot;
    unsigned char m_slotIndex, m_slotPosIndex;
    const char *getUserFriendlyName() const;
};
class StructProto {
  public:
    size_t m_slotsSize;
    int m_hasMeta, m_hasBacking, m_isForward;
    unsigned short m_protoIndex;
    InternString *m_name;
    StructSlot m_slots[1];
    static InternString *getLoadedSlotName(lua_State *, int, const StructSlot *);
    static int isEqualForLoading(lua_State *, int, const StructProto *, const StructProto *);
};
namespace StructUtil {
const StructProto *findProto(lua_State *, unsigned);
}
// src: PC_PDB_2019 0x141a0c320
int StructProto::isEqualForLoading(lua_State *s, int storagePlace, const StructProto *vmProto,
                                   const StructProto *loadedProto) {
    if (!vmProto)
        return 1;
    if (vmProto->m_slotsSize != loadedProto->m_slotsSize) {
        hksi_lua_pushfstring(s,
                             "Conflict when loading structure prototype '%s': %i slots in the "
                             "loaded version, but %i slots in the VM",
                             vmProto->m_name->m_data, loadedProto->m_slotsSize - 3,
                             vmProto->m_slotsSize - 3);
        return 0;
    }
    if (vmProto->m_hasMeta != loadedProto->m_hasMeta) {
        hksi_lua_pushfstring(s,
                             "Conflict when loading structure prototype '%s': meta slot exists in "
                             "the %s, but not in the %s",
                             vmProto->m_name->m_data, vmProto->m_hasMeta ? "VM" : "loaded version",
                             vmProto->m_hasMeta ? "loaded version" : "VM");
        return 0;
    }
    if (vmProto->m_hasBacking != loadedProto->m_hasBacking) {
        hksi_lua_pushfstring(s,
                             "Conflict when loading structure prototype '%s': proxytable option "
                             "defined in the %s, but not in the %s",
                             vmProto->m_name->m_data,
                             vmProto->m_hasBacking ? "VM" : "loaded version",
                             vmProto->m_hasBacking ? "loaded version" : "VM");
        return 0;
    }
    for (size_t i = 0; i < vmProto->m_slotsSize; ++i) {
        const StructSlot &vm = vmProto->m_slots[i], &loaded = loadedProto->m_slots[i];
        if (vm.m_name != loaded.m_name) {
            hksi_lua_pushfstring(s,
                                 "Conflict when loading structure prototype '%s': name or slot "
                                 "order conflict; VM slot is '%s', loaded slot is '%s'",
                                 vmProto->m_name->m_data, vm.getUserFriendlyName(),
                                 loaded.getUserFriendlyName());
            return 0;
        }
        if (vm.m_type != loaded.m_type) {
            const char *loadedType, *vmType;
            if (!loaded.m_type) {
                loadedType = vmType = hkbInternal_hks_s_compilerTypeName[0];
            } else {
                loadedType = loaded.m_type != 12
                                 ? hkbInternal_hks_s_compilerTypeName[loaded.m_type + 2]
                                 : getLoadedSlotName(s, storagePlace, &loaded)->m_data;
                vmType = hkbInternal_hks_s_compilerTypeName[0];
            }
            if (vm.m_type)
                vmType = vm.m_type != 12
                             ? hkbInternal_hks_s_compilerTypeName[vm.m_type + 2]
                             : StructUtil::findProto(s, vm.m_protoIndex)->m_name->m_data;
            hksi_lua_pushfstring(
                s,
                "Conflict when loading structure prototype '%s': slot '%s' defined with type '%s' "
                "in the VM, but with type '%s' in the loaded version",
                vmProto->m_name->m_data, vm.getUserFriendlyName(), vmType, loadedType);
            return 0;
        }
        if (vm.m_specialSlot != loaded.m_specialSlot) {
            hksi_lua_pushfstring(
                s,
                "Conflict when loading structure prototype '%s': slot '%s' differs in internal "
                "definition. Are you using a different Havok Script VM package?",
                vmProto->m_name->m_data, vm.getUserFriendlyName());
            return 0;
        }
        if (vm.m_slotPosIndex != loaded.m_slotPosIndex) {
            hksi_lua_pushfstring(
                s,
                "Conflict when loading structure prototype '%s': structure layout differs on slot "
                "'%s'. Are you using a different Havok Script VM package?",
                vmProto->m_name->m_data, vm.getUserFriendlyName());
            return 0;
        }
        if (vm.m_type == 12) {
            InternString *vmName = StructUtil::findProto(s, vm.m_protoIndex)->m_name;
            InternString *loadedName = getLoadedSlotName(s, storagePlace, &loaded);
            if (vmName != loadedName) {
                hksi_lua_pushfstring(s,
                                     "Conflict when loading structure prototype '%s': slot '%s' "
                                     "listed as containing structure '%s' in the VM, and structure "
                                     "'%s' in the loaded version.",
                                     vmProto->m_name->m_data, vm.getUserFriendlyName(),
                                     vmName->m_data, loadedName->m_data);
                return 0;
            }
        }
    }
    return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_StructProto_isEqualForLoading

// @f4 0x141a0c660  Havok/script/vm/virtualmachine/hksstruct.cpp:909
namespace ns_hkbInternal_hks_StructProto_getLoadedSlotName {
namespace hkbInternal {

struct HksObject {
    int m_type;
    int m_padding;
    unsigned __int64 m_value;
};

struct lua_State;

namespace hks {

struct InternString {
    unsigned __int64 m_chunkHeader;
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[30];
};

struct StructSlot {
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
};

}

struct HksGlobal {
    char m_padding[0x1c8];
    HksObject m_loadedSlotNames;
};

struct lua_State {
    char m_chunkHeader[0x10];
    HksGlobal* m_global;
    char m_callStack[0x30];
    HksObject* m_apistack;
    HksObject* m_apistackBase;
    char m_padding[0x18];
    HksObject m_globals;
    HksObject m_cEnv;
};

void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

namespace hks {

struct StructProto {
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];

    static InternString* getLoadedSlotName(lua_State* s, int storagePlace, const StructSlot* slot);
};

}
}

hkbInternal::hks::InternString* hkbInternal_hks_obj_topointer(hkbInternal::HksObject* object);

// src: PC_PDB_2019 0x141a0c660
hkbInternal::hks::InternString* hkbInternal::hks::StructProto::getLoadedSlotName(
    hkbInternal::lua_State* s, int storagePlace, const hkbInternal::hks::StructSlot* slot)
{
    HksObject* top = s->m_apistack;
    top->m_value = slot->m_protoIndex;
    top->m_type = 2;
    HksObject* newTop = top + 1;
    s->m_apistack = newTop;

    HksObject* table;
    if (storagePlace > -10000) {
        if (storagePlace > 0) {
            table = s->m_apistackBase - 1 + storagePlace;
        } else {
            table = &newTop[storagePlace];
        }
    } else if (storagePlace == -10000) {
        table = (HksObject*)((char*)s->m_global + 0x1c8);
    } else if (storagePlace == -10002) {
        table = &s->m_globals;
    } else if (storagePlace == -10001) {
        HksObject* objects = *(HksObject**)((char*)s->m_apistackBase - 8);
        unsigned __int64 value = *(unsigned __int64*)((char*)objects + 0x18);
        s->m_cEnv.m_type = 5;
        s->m_cEnv.m_value = value;
        table = &s->m_cEnv;
    } else {
        HksObject* objects = *(HksObject**)((char*)s->m_apistackBase - 8);
        table = (HksObject*)((char*)objects + ((size_t)(-10003 - storagePlace) + 3) * 16);
    }

    hks_obj_rawget(s, table, newTop - 1, newTop - 1);

    HksObject* stackTop = &s->m_apistack[-1];
    InternString* result = *(InternString**)((char*)(((uintptr_t)stackTop < (uintptr_t)s->m_apistackBase)
                                                         ? (void*)0
                                                         : hkbInternal_hks_obj_topointer(&s->m_apistack[-1])) + 0x18);
    s->m_apistack = stackTop;
    return result;
}
}   // namespace ns_hkbInternal_hks_StructProto_getLoadedSlotName

// @f4 0x141a0c770  Havok/script/vm/virtualmachine/hksstruct.cpp:445
namespace ns_hkbInternal_hks_StructProto_dumpPrototypes {
struct SearchState
{
    uint32_t status;
    uint32_t unk04;
    uint32_t value;
};

struct ResultState
{
    uint32_t status;
    uint32_t unk04;
    void* object;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t count;

    void hkbInternal_hks_HashTable_tableInsert(void* context, SearchState* search, ResultState* result);
    void hkbInternal_hks_HashTable_getNext(ResultState* result, SearchState* search);
};

struct lua_State
{
    void* hkbInternal_hks_HashTable_Create(uint32_t first, uint32_t count);
    void* hkbInternal_hks_StructUtil_findProto_uint(uint16_t value);
    void hkbInternal_hks_StructProto_dumpPrototype(void* item, void* target, void* found);
};

struct BytecodeWriter
{
    void hkbInternal_hks_BytecodeWriter_dumpInt(uint32_t flags);
    void hkbInternal_hks_BytecodeWriter_dumpString(uint32_t flags);
};

void hkbInternal_hks_StructProto_dumpPrototypes(lua_State* s, HashTable* protoSet, BytecodeWriter* writer, int seenPrototypes)
{
    writer->hkbInternal_hks_BytecodeWriter_dumpInt(1);

    if (seenPrototypes != 0)
    {
        void* item = s->hkbInternal_hks_HashTable_Create(0, protoSet->count + 1);

        SearchState key;
        ResultState result;
        key.value = 1;
        result.object = item;
        key.status = 1;
        result.status = 5;

        protoSet->hkbInternal_hks_HashTable_tableInsert(s, &key, &result);

        key.status = 0;
        protoSet->hkbInternal_hks_HashTable_getNext(&result, &key);

        while ((result.status & 0xf) != 0)
        {
            if ((key.status & 0xf) == 2)
            {
                void* found = s->hkbInternal_hks_StructUtil_findProto_uint(key.value);
                s->hkbInternal_hks_StructProto_dumpPrototype(item, writer, found);
            }
            protoSet->hkbInternal_hks_HashTable_getNext(&result, &key);
        }
    }

    writer->hkbInternal_hks_BytecodeWriter_dumpString(0);
}
}   // namespace ns_hkbInternal_hks_StructProto_dumpPrototypes

// @f4 0x141a0d8b0  Havok/script/vm/virtualmachine/hksstruct.cpp:387
namespace ns_hkbInternal_hks_StructProto_dumpPrototype {
// src: PC_PDB_2019 0x141a0d8b0 hkbInternal::hks::StructProto::dumpPrototype
namespace hkbInternal {
struct HksObject { unsigned int t; union { unsigned long long v; int b; }; };
struct lua_State;
namespace hks {
struct InternString;
struct StructSlot {                                                            // src: reasoned
  InternString* m_name; unsigned short m_structId; unsigned char m_type; char pad0b;
  int m_flags; char pad10; unsigned char m_position; char pad12[6];
};
struct StructProto {                                                           // src: reasoned
  unsigned long long m_numSlots; int m_8; int m_c; char pad10[4]; unsigned short m_typeId; char pad16[2];
  InternString* m_name; StructSlot m_slots[1];
};
struct HashTable;
struct BytecodeWriter;
HksObject* hkbInternal_hks_HashTable_getValue(const HashTable* t, HksObject* ret, const HksObject* key);            // HashTable::getValue
void hkbInternal_hks_HashTable_tableInsert(HashTable* t, lua_State* s, const HksObject* key, const HksObject* value);   // HashTable::tableInsert
void hkbInternal_hks_BytecodeWriter_dumpString(BytecodeWriter* w, InternString* str);                                     // BytecodeWriter::dumpString
void hkbInternal_hks_BytecodeWriter_dumpSize(BytecodeWriter* w, unsigned long long n);                                  // BytecodeWriter::dumpSize
void hkbInternal_hks_BytecodeWriter_dumpInt(BytecodeWriter* w, int n);                                                 // BytecodeWriter::dumpInt
const StructProto* hkbInternal_hks_StructUtil_findProto_uint(lua_State* s, unsigned short id);                            // StructUtil::findProto
void hkbInternal_hks_StructProto_dumpPrototype(lua_State* s, HashTable* dumpedSet, BytecodeWriter* writer, const StructProto* proto)
{
  HksObject key;
  key.t = 2;
  key.v = proto->m_typeId;
  HksObject found;
  hkbInternal_hks_HashTable_getValue(dumpedSet, &found, &key);
  if ((found.t & 0xf) == 0) {
    found.t = 2;
    found.v = proto->m_typeId;
    key.b = 1;
    key.t = 1;
    hkbInternal_hks_HashTable_tableInsert(dumpedSet, s, &found, &key);
    hkbInternal_hks_BytecodeWriter_dumpString(writer, proto->m_name);
    hkbInternal_hks_BytecodeWriter_dumpSize(writer, proto->m_typeId);
    hkbInternal_hks_BytecodeWriter_dumpInt(writer, proto->m_8);
    hkbInternal_hks_BytecodeWriter_dumpInt(writer, proto->m_c);
    hkbInternal_hks_BytecodeWriter_dumpSize(writer, proto->m_numSlots);
    for (unsigned long long i = 0; i < proto->m_numSlots; i++) {
      const StructSlot& slot = proto->m_slots[i];
      hkbInternal_hks_BytecodeWriter_dumpString(writer, slot.m_name);
      hkbInternal_hks_BytecodeWriter_dumpSize(writer, slot.m_structId);
      hkbInternal_hks_BytecodeWriter_dumpInt(writer, slot.m_type);
      hkbInternal_hks_BytecodeWriter_dumpInt(writer, slot.m_flags);
      hkbInternal_hks_BytecodeWriter_dumpSize(writer, slot.m_position);
    }
    for (unsigned long long i = 0; i < proto->m_numSlots; i++) {
      const StructSlot& slot = proto->m_slots[i];
      if (slot.m_type == 0xc)
        hkbInternal_hks_StructProto_dumpPrototype(s, dumpedSet, writer, hkbInternal_hks_StructUtil_findProto_uint(s, slot.m_structId));
    }
  }
}
}
}
}   // namespace ns_hkbInternal_hks_StructProto_dumpPrototype

// @f4 0x141a0da20  Havok/script/vm/virtualmachine/hksstruct.cpp:160
namespace ns_hkbInternal_hks_StructProto_addSlotImpl {
namespace hkbInternal {

enum HksObjectType { HKS_TYPE_NIL };

namespace hks {

class InternString;

class StructSlot
{
protected:
    friend class StructProto;
    StructSlot(InternString* name, unsigned short protoIndex, HksObjectType type, unsigned int index) throw();

public:
    char data[24];
};

class StructProto
{
public:
    unsigned char addSlotImpl(InternString* name, HksObjectType type, unsigned short protoIndex);

    unsigned __int64 m_slotsSize;       // 0x00
    int m_hasMeta;                      // 0x08
    int m_hasBacking;                   // 0x0c
    int m_isForward;                    // 0x10
    unsigned short m_protoIndex;        // 0x14
    InternString* m_name;               // 0x18
    StructSlot m_slots[1];              // 0x20
};

// src: PC_PDB_2019 0x141a0da20
unsigned char StructProto::addSlotImpl(InternString* name, HksObjectType type, unsigned short protoIndex)
{
    new (&m_slots[m_slotsSize]) StructSlot(name, protoIndex, type, (unsigned char)m_slotsSize);
    unsigned char index = (unsigned char)m_slotsSize;
    m_slotsSize++;
    return index;
}

}}
}   // namespace ns_hkbInternal_hks_StructProto_addSlotImpl

// @f4 0x141a0da70  Havok/script/vm/virtualmachine/hksstruct.cpp:93
namespace ns_hkbInternal_hks_StructProto_addMeta {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {

struct lua_State;

enum HksObjectType
{
};

namespace hks {

class InternString;

class StructProto
{
public:
    void addMeta(lua_State* state, HksObjectType type, const StructProto* source);

protected:
    unsigned char addSlotImpl(InternString* name, HksObjectType type, uint16_t size);

    struct Slot
    {
        uint32_t unknown000;
        uint8_t unknown004[0x14];
    };

    uint8_t unknown000[0x08];
    uint32_t unknown008;
    uint8_t unknown00c[0x08];
    uint16_t size;
    uint8_t unknown016[0x16];
    Slot slots[1];
};

}

}

extern hkbInternal::hks::InternString hkbInternal_hks_StaticStringCache_s_strings_23_m_flags;

void hkbInternal::hks::StructProto::addMeta(hkbInternal::lua_State* s, hkbInternal::HksObjectType sType, const hkbInternal::hks::StructProto* metaProto)
{
    uint16_t slotSize = 0;
    if (metaProto != NULL)
        slotSize = metaProto->size;
    uint32_t slot = addSlotImpl(&hkbInternal_hks_StaticStringCache_s_strings_23_m_flags, sType, slotSize);
    slots[slot].unknown000 = 1;
    unknown008 = 1;
}
}   // namespace ns_hkbInternal_hks_StructProto_addMeta

// @f4 0x141a0dac0  Havok/script/vm/virtualmachine/hksstruct.cpp:169
namespace ns_hkbInternal_hks_StructProto_addBacking {
extern uint8_t hkbInternal_hks_StaticStringCache_s_strings_24_m_flags;

struct StructProto {
    uint8_t unk00[0x0c];
    uint32_t state;
    uint8_t unk10[0x1c];
    uint32_t entries[1];
    void addBacking();
};

uint8_t hkbInternal_hks_StructProto_addSlotImpl(StructProto* self, const void* table, int a3, int a4);

void StructProto::addBacking()
{
    uint8_t index = hkbInternal_hks_StructProto_addSlotImpl(this, &hkbInternal_hks_StaticStringCache_s_strings_24_m_flags, hkbInternal::TTABLE, 0xffff);
    entries[index * 6] = 2;
    state = 1;
}
}   // namespace ns_hkbInternal_hks_StructProto_addBacking

// @f4 0x141a0db10  Havok/script/vm/virtualmachine/hksstruct.cpp:262
namespace ns_hkbInternal_hks_StructInst_setMetaSlot {
extern "C" {
extern uint8_t str_Cannot_set_meta_slot_as_it_is_not_define;
extern uint8_t str_Type_check_failed_when_setting_meta_slot;
}

struct NameHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t name;
};

struct StructSlot {
    uint64_t unk00;
    uint16_t id;
    uint8_t kind;
};

struct Context {
    uint64_t unk00;
    uint32_t count;
    uint32_t unk0c;
    uint64_t unk10;
    NameHolder* nameHolder;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    StructSlot node;
};

struct HashTable {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint16_t code;
};

struct cclosure {
    uint64_t m_flags;
    uint64_t m_next;
    uint64_t m_function;
    HashTable* m_env;
};

struct HksObject {
    uint32_t type;
    uint32_t unk04;
    cclosure* object;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Context* context;
    void* result;
};

extern "C" {
void hkbInternal_hksi_luaL_error(void* arg2, void* data, void* name);
void hkbInternal_hks_StructUtil_throwTypeError_lua_State(void* arg2, StructSlot* node, HksObject* arg3, void* data, void* name);
}

void hkbInternal_hks_StructInst_setMetaSlot(Owner* owner, void* s, HksObject* obj)
{
    if (owner->context->count == 0)
        hkbInternal_hksi_luaL_error(s, &str_Cannot_set_meta_slot_as_it_is_not_define, &owner->context->nameHolder->name);

    StructSlot* node = &owner->context->node;
    uint32_t selector = obj->type & 0xf;

    if (selector != 0) {
        uint8_t kind = node->kind;
        if (kind != 0) {
            if (selector != kind || (kind == 0xc && obj->object->m_env->code != node->id))
                hkbInternal_hks_StructUtil_throwTypeError_lua_State(s, node, obj, &str_Type_check_failed_when_setting_meta_slot, &owner->context->nameHolder->name);
        }
    }

    if ((obj->type & 0xf) == 0) {
        owner->result = 0;
    } else {
        owner->result = ((obj->type & 0xf) == 0xc)
            ? (void*)((uintptr_t)obj->object | 1)
            : obj->object;
    }
}
}   // namespace ns_hkbInternal_hks_StructInst_setMetaSlot

// @f4 0x141a0dbf0  Havok/script/vm/virtualmachine/hksstruct.cpp:207
namespace ns_hkbInternal_hks_StructInst_getNext {
namespace hkbInternal {

union HksValue {
    void*    ptr;
    unsigned long long bits;
};

struct HksObject {
    unsigned int t;
    HksValue     v;
};

namespace hks {

struct ProtoEntry {
    void*         name;
    unsigned int  reserved;
    unsigned int  hidden;
    unsigned char ordinal;
    unsigned char slot;
    unsigned char pad[6];
};

struct StructProto {
    unsigned long long count;
    unsigned long long reserved[3];
    ProtoEntry         entries[1];
};

struct HashTable {
    HksObject getNext(HksObject* key);
};

struct ChunkHeader {
    void* link;
    void* owner;
};

struct StructInst : ChunkHeader {
    HksValue     m_slotStorage[1];
    StructProto* m_proto;
    HksValue     m_slotExtra;
    HashTable*   m_hash;

    unsigned char slotType(unsigned int slot) const
    {
        const unsigned char* types = (const unsigned char*)m_slotStorage + (slot & 7);
        return types[(slot & ~7ull) * 8];
    }

    HksObject getNext(HksObject* key) const;
};

} // namespace hks
} // namespace hkbInternal

extern hkbInternal::HksObject hkbInternal_hks_NilValue;

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a0dbf0
HksObject StructInst::getNext(HksObject* key) const
{
    const StructProto* proto = m_proto;
    unsigned long long index;
    unsigned int type = key->t & 0xf;

    if (type == 0) {
        index = 0;
    } else {
        if (type != 4)
            goto tryHash;
        const ProtoEntry* found = 0;
        for (unsigned long long i = 0; i < proto->count; ++i) {
            if (proto->entries[i].name == key->v.ptr) {
                found = &proto->entries[i];
                break;
            }
        }
        if (!found)
            goto tryHash;
        index = (unsigned int)(found->ordinal + 1);
    }

    for (; index < proto->count; ++index) {
        const ProtoEntry& e = proto->entries[(unsigned char)index];
        if (e.hidden == 0) {
            if (slotType(e.slot) != 0) {
                HksObject result;
                void* name = e.name;
                key->t = 4;
                key->v.ptr = name;
                result.t = slotType(e.slot) & 0xf;
                result.v.bits = m_slotStorage[e.slot].bits;
                return result;
            }
        }
    }
    key->t = 0;

tryHash:
    if (m_hash)
        return m_hash->getNext(key);
    return hkbInternal_hks_NilValue;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StructInst_getNext

// @f4 0x141a0dd60  Havok/script/vm/virtualmachine/hksstruct.cpp:281
namespace ns_hkbInternal_hks_StructInst_struct_next_implementation {
// src: PC_PDB_2019 0x141a0dd60
// hkbInternal::hks::StructInst::struct_next_implementation

namespace hkbInternal {

union HksValue
{
    unsigned long long m_i;
    double             m_n;
    void*              m_p;
};

struct HksObject
{
    unsigned int t;
    HksValue     v;
};

namespace hks {

// One element of a struct definition. Each element is 0x38 bytes with the
// assigned-object value at +0x00, its status at +0x2c and the slot index at
// +0x31.
struct SlotView
{
    unsigned long long m_object;
    unsigned int       m_unk08;
    int                m_status;
    unsigned char      m_unk10;
    unsigned char      m_typeByte;
    unsigned char      m_pad12[6];
};

// The struct definition: slot count first, then the slot array.
struct ProtoView
{
    unsigned long long m_count;
    unsigned char      m_pad08[0x18];
    SlotView           m_slots[1];
};

struct HashTable
{
    void hksNext(HksObject& it, HksObject& key, HksObject& val) const;
};

class StructInst
{
public:
    unsigned char m_pad00[0x10];
    HksValue      m_slotStorage[1];
    void*         m_pDef;
    void*         m_pad20;
    HashTable*    m_pHash;
    void struct_next_implementation(HksObject& it, HksObject& key, HksObject& val) const;
};

// Walks the definition's slots for the next assigned member and reports it in
// `key`/`val`; once the slots are exhausted, iteration continues into the
// hash part of the table, or ends.
void StructInst::struct_next_implementation(HksObject& it, HksObject& key, HksObject& val) const
{
    const ProtoView* def = (const ProtoView*)m_pDef;
    unsigned long long index;

    if ((it.t & 0xf) == 0)
        index = 0x40000000;
    else
    {
        index = it.v.m_i;
        if (index - 0x40000000 > 0x3fffffff)
            goto hashPart;
    }

    {
        const unsigned long long n = def->m_count;
        index = (index & 0xbfffffff) + 1;

        for (; index < n; ++index)
        {
            const SlotView& e = def->m_slots[(unsigned int)index];
            if (e.m_status != 0)
                continue;

            // A slot counts as assigned when its storage byte is set; the byte
            // is addressed as (index & 7) plus its group of eight.
            const unsigned int slot = e.m_typeByte;
            if (*((const unsigned char*)this + 0x10 + (slot & 7) + (slot & ~7ULL) * 8) == 0)
                continue;

            it.t = 2;
            it.v.m_i = index | 0x40000000;
            key.v.m_i = e.m_object;
            key.t = 4;

            HksObject o;
            o.t = *((const unsigned char*)this + 0x10 + (e.m_typeByte & 7) + (e.m_typeByte & ~7ULL) * 8) & 0xf;
            o.v.m_i = *(const unsigned long long*)((const char*)this + e.m_typeByte * 8 + 0x10);
            val = o;
            return;
        }
    }

    it.v.m_i = 0;
    it.t = 2;

hashPart:
    if (m_pHash)
        m_pHash->hksNext(it, key, val);
    else
        it.t = 0;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StructInst_struct_next_implementation

// @f4 0x141a0dea0  Havok/script/vm/virtualmachine/hksstruct.cpp:1053
namespace ns_hkbInternal_hks_StructUtil_findProto_InternString {
struct Variant
{
    uint32_t type;
    uint32_t unk04;
    void* payload;
};

struct lua_State
{
    uint8_t unk00[0x10];
    void* inner;
};

struct Inner
{
    uint8_t unk00[0x1e8];
    void* target;
};

void hkbInternal_hks_HashTable_getByString(void* target, Variant* out, Variant* in);

void* hkbInternal_hks_StructUtil_findProto_InternString(lua_State* s, void* name)
{
    Inner* inner = (Inner*)s->inner;

    Variant val;
    val.type = 4;
    val.payload = name;

    Variant output;
    output = val;

    hkbInternal_hks_HashTable_getByString(inner->target, &val, &output);

    if ((val.type & 0xf) == 7)
        return (uint8_t*)val.payload + 0x20;
    return 0;
}
}   // namespace ns_hkbInternal_hks_StructUtil_findProto_InternString

// @f4 0x141a0df00  Havok/script/vm/virtualmachine/hksstruct.cpp:1064
namespace ns_hkbInternal_hks_StructUtil_findProto_uint {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace hks {

class StructProto;

struct ProtoTable {
    uint8_t unknown000[0x1d8];
    StructProto const** prototypes;
};

}

struct lua_State {
    uint8_t unknown000[0x10];
    hks::ProtoTable* unknown010;
};

namespace hks {

StructProto const* hkbInternal_hks_StructUtil_findProto_uint(lua_State* s, unsigned int index)
{
    return s->unknown010->prototypes[index - 1];
}

}
}
}   // namespace ns_hkbInternal_hks_StructUtil_findProto_uint

// @f4 0x141a0df20  Havok/script/vm/virtualmachine/hksstruct.cpp:1074
namespace ns_hkbInternal_hks_StructUtil_findProtoSafe {
struct HksGlobal
{
    char pad00[0x1d8];
    void** entries;
    uint16_t count;
};

struct lua_State
{
    char pad00[0x10];
    HksGlobal* array;
};

void* hkbInternal_hks_StructUtil_findProtoSafe(lua_State* s, uint32_t index)
{
    if (index != 0)
    {
        HksGlobal* array = s->array;
        if (index <= array->count)
            return array->entries[index - 1];
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_StructUtil_findProtoSafe

// @f4 0x141a0df50  Havok/script/vm/virtualmachine/hksstruct.cpp:1093
namespace ns_hkbInternal_hks_StructUtil_newStructProto {
// src: PC_PDB_2019 0x141a0df50 hkbInternal::hks::StructUtil::newStructProto
extern char str_Too_many_structures_defined[];
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
namespace hks {
struct StructSlot { char pad0[8]; unsigned short m_structId; char pad0a[14]; };                 // src: reasoned
struct StructProto { unsigned long long m_numSlots; char pad8[0xc]; unsigned short m_typeId; char pad16[2]; unsigned long long m_name; StructSlot m_slots[1]; }; // src: reasoned
struct GlobalState {                                                                              // src: reasoned
  char pad0[0x1d8]; StructProto** m_structs; unsigned short m_numStructs; unsigned short m_structCapacity;
  char pad1e4[4]; unsigned long long m_structTable;
};
struct CallStack { char pad[1]; };
}
struct lua_State {
  char pad0[0x10]; hks::GlobalState* m_global; hks::CallStack m_callStack; char pad19[0x2f];
  HksObject* m_top; HksObject* m_base; HksObject* m_stackLast;
};
int hkbInternal_hksi_luaL_error(lua_State* s, const char* fmt, ...);                                  // hksi_luaL_error
void* hksi_lua_newuserdata(lua_State* s, unsigned long long size);                              // hksi_lua_newuserdata
void hks_obj_settable(lua_State* s, const HksObject* t, const HksObject* k, const HksObject* v); // hks_obj_settable
namespace hks {
void hkbInternal_hks_CallStack_growApiStack(CallStack* cs, lua_State* s, int n);                                  // CallStack::growApiStack
void* getMemoryNoHeader(lua_State* s, unsigned long long size, int type);                   // getMemoryNoHeader
void hkbInternal_hks_MemoryManager_release(GlobalState* mm, void* p, unsigned long long size, int type);        // MemoryManager::release
static inline void pushObject(lua_State* s, unsigned int t, unsigned long long v)
{
  HksObject o;
  o.v = v;
  o.t = t;
  HksObject* top = s->m_top;
  *top = o;
  s->m_top = top + 1;
}
StructProto* hkbInternal_hks_StructUtil_newStructProto(lua_State* s, const StructProto* proto)
{
  unsigned short id = s->m_global->m_numStructs + 1;
  if (id >= 0x400)
    hkbInternal_hksi_luaL_error(s, str_Too_many_structures_defined);
  if (s->m_top + 3 > s->m_stackLast)
    hkbInternal_hks_CallStack_growApiStack(&s->m_callStack, s, 3);
  pushObject(s, 5, s->m_global->m_structTable);
  pushObject(s, 4, proto->m_name);
  unsigned long long size = (proto->m_numSlots - 1) * sizeof(StructSlot) + sizeof(StructProto);
  StructProto* p = (StructProto*)hksi_lua_newuserdata(s, size);
  memcpy(p, proto, size);
  hks_obj_settable(s, s->m_top - 3, s->m_top - 2, s->m_top - 1);
  HksObject** ptop = &s->m_top;
  *ptop -= 3;
  GlobalState* g = s->m_global;
  if (g->m_structCapacity == g->m_numStructs) {
    StructProto** arr = (StructProto**)getMemoryNoHeader(s, sizeof(StructProto*) * (g->m_structCapacity * 2), 0x13);
    memcpy(arr, s->m_global->m_structs, s->m_global->m_structCapacity * sizeof(StructProto*));
    hkbInternal_hks_MemoryManager_release(s->m_global, s->m_global->m_structs, s->m_global->m_structCapacity * sizeof(StructProto*), 0x13);
    s->m_global->m_structCapacity = s->m_global->m_structCapacity * 2;
    s->m_global->m_structs = arr;
  }
  p->m_typeId = id;
  s->m_global->m_structs[s->m_global->m_numStructs] = p;
  s->m_global->m_numStructs++;
  for (unsigned char i = 0; i < p->m_numSlots; ++i)
    if (p->m_slots[i].m_structId == 0x3ff)
      p->m_slots[i].m_structId = id;
  return p;
}
}
}
}   // namespace ns_hkbInternal_hks_StructUtil_newStructProto

// @f4 0x141a0e150  Havok/script/vm/virtualmachine/hksstruct.cpp:1083
namespace ns_hkbInternal_hks_StructUtil_canAddAnotherProto {
// src: PC_PDB_2019 0x141a0e150

namespace hkbInternal
{
namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_header[2];
};

struct HksGlobal
{
    // The script-global layout is engine-internal and not part of the shared include set; only
    // the prototype counter that StructUtil bounds-checks is modelled.
    unsigned __int64 m_internals[0x3c];
    unsigned short m_numProtos;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks
{
namespace StructUtil
{
int canAddAnotherProto(lua_State* s)
{
    unsigned short numProtos = s->m_global->m_numProtos;
    ++numProtos;
    return numProtos < 0x400;
}
}
}
}
}   // namespace ns_hkbInternal_hks_StructUtil_canAddAnotherProto

// @f4 0x141a0e180  Havok/script/vm/virtualmachine/hksstruct.cpp:1160
namespace ns_hkbInternal_hks_StructUtil_newInstance_uint {
struct HksGlobal
{
    uint8_t unk00[0x58];
    uint64_t unk58;
};

struct lua_State
{
    uint8_t unk00[0x10];
    HksGlobal* sub;
};

struct Element
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02[0x16];
};

struct StructProto
{
    uint64_t m_slotsSize;
    uint32_t m_hasMeta;
    uint32_t m_hasBacking;
    uint8_t unk10[0x08];
    Element elements[1];
};

struct Result
{
    uint8_t unk00[0x10];
    void* unk10;
    StructProto* unk18;
    uint8_t unk20[0x08];
    void* unk28;
};

extern "C" {
extern uint8_t str_Attempt_to_create_a_struct_instance_with;

void* hkbInternal_hks_StructUtil_newInstance_hkbScriptInternal(lua_State* context, StructProto* param, uint32_t arg3, uint32_t arg4);
void hkbInternal_hksi_luaL_error(lua_State* context, void* message);
void* hkbInternal_hks_HashTable_Create(lua_State* context, uint32_t arg3, uint32_t arg4);
void hkbInternal_hks_GarbageCollector_saveValue(void* slot, void* value);
Result* hkbInternal_hks_getMemory(lua_State* context, uint64_t size, uint32_t flags);
void hkbInternal_hks_GarbageCollector_clearValue(void* slot);
}

void* hkbInternal_hks_StructUtil_newInstance_uint(lua_State* s, StructProto* proto, uint32_t arraySize, uint32_t hashSize)
{
    if (arraySize == 0 && hashSize == 0)
        return hkbInternal_hks_StructUtil_newInstance_hkbScriptInternal(s, proto, arraySize, hashSize);

    if (proto->m_hasBacking == 0)
        hkbInternal_hksi_luaL_error(s, &str_Attempt_to_create_a_struct_instance_with);

    void* value = hkbInternal_hks_HashTable_Create(s, arraySize, hashSize);
    hkbInternal_hks_GarbageCollector_saveValue(&s->sub->unk58, value);

    uint64_t index = proto->m_slotsSize;
    uint32_t code = proto->elements[index].unk01;
    uint64_t size = (uint64_t)code * 8 + 0x18;
    Result* result = hkbInternal_hks_getMemory(s, size, hkbInternal::hks::Alloc_Struct_Instance);
    if (result != 0)
    {
        result->unk10 = 0;
        result->unk18 = proto;
    }
    else
    {
        result = 0;
    }
    memset(&result->unk20, 0, size - 0x20);
    result->unk28 = value;
    hkbInternal_hks_GarbageCollector_clearValue(&s->sub->unk58);
    return result;
}
}   // namespace ns_hkbInternal_hks_StructUtil_newInstance_uint

// @f4 0x141a0e270  Havok/script/vm/virtualmachine/hksstruct.cpp:1147
namespace ns_hkbInternal_hks_StructUtil_newInstance_hkbScriptInternal {
struct StructProto {
    uint64_t m_slotsSize;
    uint8_t unk08[0x11];
    uint8_t field19;
};

struct StructInst {
    uint64_t m_flags;
    uint64_t m_next;
    uint64_t unk10;
    StructProto* source;
};

void* hkbInternal_hks_getMemory(void* allocator, uint64_t size, uint32_t align);

StructInst* hkbInternal_hks_StructUtil_newInstance_hkbScriptInternal(void* s, StructProto* proto)
{
    uint64_t index = proto->m_slotsSize;
    uint64_t extra = index * 3;
    uint8_t field = *(uint8_t*)((uint8_t*)proto + extra * 8 + 0x19);
    uint64_t size = (uint64_t)field * 8 + 0x18;

    StructInst* result = (StructInst*)hkbInternal_hks_getMemory(s, size, hkbInternal::hks::Alloc_Struct_Instance);
    if (result)
    {
        result->unk10 = 0;
        result->source = proto;
    }
    else
    {
        result = 0;
    }

    memset((uint8_t*)result + 0x20, 0, size - 0x20);
    return result;
}
}   // namespace ns_hkbInternal_hks_StructUtil_newInstance_hkbScriptInternal

// @f4 0x141a0e2f0  Havok/script/vm/virtualmachine/hksstruct.cpp:1198
namespace ns_hkbInternal_hks_StructUtil_resolveType {
extern const char* const hkbInternal_hks_s_compilerTypeName[15];

namespace hkbInternal
{
enum HksObjectType : int;

namespace hks
{
class InternString {
public:
    const char* Data() const {
        // The string characters follow the chunk header, length, and hash.
        return reinterpret_cast<const char*>(this) + 0x14;
    }
};

namespace StructUtil
{
// src: PC_PDB_2019 0x141a0e2f0
HksObjectType resolveType(InternString* name)
{
    size_t index = 0;
    const char* text = name->Data();
    for (; index < _countof(hkbInternal_hks_s_compilerTypeName); ++index) {
        if (strcmp(hkbInternal_hks_s_compilerTypeName[index], text) == 0)
            return static_cast<HksObjectType>(index - 2);
    }
    return static_cast<HksObjectType>(-1);
}
}
}
}
}   // namespace ns_hkbInternal_hks_StructUtil_resolveType

// @f4 0x141a0e340  Havok/script/vm/virtualmachine/hksstruct.cpp:1255
namespace ns_hkbInternal_hks_StructUtil_throwTypeError_HksObjectType {
namespace hkbInternal {

struct lua_State;
enum HksObjectType { HKS_TYPE_STRUCT = 12 };

struct HksObject
{
    unsigned int t;
    union { void* p; unsigned char* b; } v;
};

namespace hks {

class StructProto;

void hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal(lua_State* s, HksObjectType expectedType, const StructProto* expectedProto, HksObjectType actualType, const StructProto* actualProto, const char* fmt, va_list args);

namespace StructUtil {

// src: PC_PDB_2019 0x141a0e340
void throwTypeError(lua_State* s, HksObjectType expectedType, const StructProto* expectedProto, const HksObject* actual, const char* fmt, ...);

}

}}

using namespace hkbInternal;
using namespace hkbInternal::hks;

void StructUtil::throwTypeError(lua_State* s, HksObjectType expectedType, const StructProto* expectedProto, const HksObject* actual, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    HksObjectType actualType = (HksObjectType)(actual->t & 0xf);
    const StructProto* actualProto;
    if (actualType == HKS_TYPE_STRUCT)
        actualProto = *(const StructProto**)(*(unsigned char**)&actual->v + 0x18);
    else
        actualProto = 0;
    hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal(s, expectedType, expectedProto, actualType, actualProto, fmt, args);
}
}   // namespace ns_hkbInternal_hks_StructUtil_throwTypeError_HksObjectType

// @f4 0x141a0e390  Havok/script/vm/virtualmachine/hksstruct.cpp:1268
extern "C" __int64 hkbInternal_hks_StructUtil_findProto_uint(__int64, uint32_t);
extern "C" int hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal(__int64, int, __int64, int, __int64, __int64, __int64);

__forceinline void Help_1(__int64 slot, __int64& proto1, __int64 state)
{
    uint32_t arg = *(uint16_t*)(slot + 8);
    proto1 = hkbInternal_hks_StructUtil_findProto_uint(state, arg);
}

static inline void Help_2(uint8_t& valueType, __int64& slot, __int64& proto1, __int64& state, uint32_t& slotType, __int64& proto2, __int64& fmt, va_list& args)
{
    if ((valueType & valueType) == 12)
    {
        Help_1(slot, proto1, state);
    }
    hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal(state, valueType, proto1, (int)slotType, proto2, fmt, (__int64)args);
}

static __forceinline void Help_3(va_list& args)
{
    va_end(args);
}

void hkbInternal_hks_StructUtil_throwTypeError_lua_State(__int64 state, __int64 slot, __int64 object, __int64 format, ...)
{
    __int64 fmt;
    fmt = format;
    va_list args;
    va_start(args, format);
    {
      uint32_t slotType = *(uint32_t*)object & 0xf;

      __int64 proto2;
      __int64 proto = 0;
      if (slotType == 12)
      {
          __int64 holder = *(__int64*)(object + 8);
          proto2 = *(__int64*)(holder + 0x18);
      }
      else
      {
          proto2 = proto;
      }
      auto t1 = slot;
      uint8_t valueType = *(uint8_t*)(t1 + 0xa);
      Help_2(valueType, slot, (proto), state, slotType, proto2, fmt, args);
    }
    Help_3(args);
}

// @f4 0x141a0e420  Havok/script/vm/virtualmachine/lib/lib-base.cpp:748
namespace ns_hkbInternal_luaopen_base {
// src: PC_PDB_2019 0x141a0e420

namespace hkbInternal {

struct HksValue {
    uint64_t u;
};

struct HksObject {
    uint32_t t;
    HksValue v;
};

struct lua_State;
struct HksGlobal;
struct UpValue;

namespace hks {

struct ApiStack {
    HksObject* m_top;     // +0x00
    HksObject* m_base;    // +0x08
    HksObject* m_end;     // +0x10
    HksObject* m_bottom;  // +0x18
    void push(const HksObject& o) { HksObject* t = m_top; *t = o; m_top = t + 1; }
};

struct CallStack {
    void*             m_records;           // +0x00
    void*             m_lastrecord;        // +0x08
    void*             m_current;           // +0x10
    const void*       m_current_lua_pc;    // +0x18
    const void*       m_hook_return_addr;  // +0x20
    int               m_hook_level;        // +0x28
};                                          // size 48

} // namespace hks

struct ChunkHeader {
    uint64_t m_tag;   // +0x00
    uint64_t m_size;  // +0x08
};

struct lua_State {
    ChunkHeader        m_header;     // +0x00
    HksGlobal*         m_global;     // +0x10
    hks::CallStack     m_callStack;  // +0x18 (48 bytes) -> +0x48
    hks::ApiStack      m_apistack;   // +0x48 (32 bytes) -> +0x68
    UpValue*           pending;      // +0x68
    HksObject          globals;      // +0x70
};

struct luaL_Reg {
    const char* m_name;
    int (*m_func)(lua_State*);
};

void hksL_register(lua_State* s, const char* name, const luaL_Reg* reg, int n);
HksObject hks_obj_newlstringhashed(lua_State* s, const char* str, uint64_t len, uint32_t hash);
void hks_obj_settable(lua_State* s, const HksObject* tbl, const HksObject* key, const HksObject* value);

int vm_intern_next(lua_State* s);
int vm_intern_inext(lua_State* s);

int luaopen_base(lua_State* s);

} // namespace hkbInternal

extern const hkbInternal::luaL_Reg base_functions[];
extern const char str_G[];
extern int hkbInternal_hks_base_pairs(hkbInternal::lua_State* s);
extern int hkbInternal_hks_base_ipairs(hkbInternal::lua_State* s);
extern int hkbInternal_hks_base_hpairs(hkbInternal::lua_State* s);
extern int hkbInternal_hks_next_placeholder(hkbInternal::lua_State* s);
extern int hkbInternal_hks_registerGlobalFunctionWithClosure(hkbInternal::lua_State* s, int (*cfunc)(hkbInternal::lua_State*),
                          const char* name, int (*intern)(hkbInternal::lua_State*), const char* helper);
extern int hkbInternal_luaopen_coroutine(hkbInternal::lua_State* s);

int hkbInternal::luaopen_base(hkbInternal::lua_State* s)
{
    s->m_apistack.push(s->globals);
    hkbInternal::hksL_register(s, 0, base_functions, 1);

    hkbInternal_hks_registerGlobalFunctionWithClosure(s, hkbInternal_hks_base_pairs, "pairs", &hkbInternal::vm_intern_next, "pairs helper");
    hkbInternal_hks_registerGlobalFunctionWithClosure(s, hkbInternal_hks_base_ipairs, "ipairs", &hkbInternal::vm_intern_inext, "ipairs helper");
    hkbInternal_hks_registerGlobalFunctionWithClosure(s, hkbInternal_hks_base_hpairs, "hpairs", hkbInternal_hks_next_placeholder, "next helper");

    hkbInternal::HksObject gkey = hkbInternal::hks_obj_newlstringhashed(s, str_G, 2, 0x29090168u);
    s->m_apistack.push(gkey);
    s->m_apistack.push(s->globals);
    hkbInternal::hks_obj_settable(s, &s->globals, &s->m_apistack.m_top[-2], &s->m_apistack.m_top[-1]);
    s->m_apistack.m_top -= 2;

    hkbInternal::HksObject vkey = hkbInternal::hks_obj_newlstringhashed(s, "_VERSION", 8, 0x6a79c2f4u);
    s->m_apistack.push(vkey);
    hkbInternal::HksObject vval = hkbInternal::hks_obj_newlstringhashed(s, "$release r$build", 16, 0xc0fdaf83u);
    s->m_apistack.push(vval);
    hkbInternal::hks_obj_settable(s, &s->globals, &s->m_apistack.m_top[-2], &s->m_apistack.m_top[-1]);
    s->m_apistack.m_top -= 2;

    hkbInternal_luaopen_coroutine(s);
    return 2;
}
}   // namespace ns_hkbInternal_luaopen_base

// @f4 0x141a0e600  Havok/script/vm/virtualmachine/lib/lib-coroutine.cpp:218
namespace ns_hkbInternal_luaopen_coroutine {
extern unsigned char coroutine_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_coroutine(void* s)
{
    hkbInternal_hksL_register(s, "coroutine", coroutine_functions, 1);
    return 1;
}
}   // namespace ns_hkbInternal_luaopen_coroutine

// @f4 0x141a0e630  Havok/script/vm/virtualmachine/lib/lib-table.cpp:358
extern unsigned char table_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_table(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "table", table_functions, 1);
    return 1;
}

// @f4 0x141a0e660  Havok/script/vm/virtualmachine/lib/lib-struct.cpp:155
namespace ns_hkbInternal_luaopen_struct {
extern unsigned char struct_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_struct(void* s)
{
    hkbInternal_hksL_register(s, "struct", struct_functions, 1);
    return 1;
}
}   // namespace ns_hkbInternal_luaopen_struct

// @f4 0x141a0e690  Havok/script/vm/virtualmachine/lib/lib-io.cpp:698
namespace ns_hkbInternal_luaopen_io {
namespace hkbInternal
{
struct lua_State;
struct HksFile;
struct _iobuf;
struct luaL_Reg;
struct HashTable;

namespace hks
{
// src: reasoned names for the garbage collector's chunk links and flags
class ChunkHeader
{
public:
    ChunkHeader* next;
    unsigned int flags;
};

struct HksGlobal;
struct UpValue;
}

// src: reasoned names for a closure and its environment table
struct HksClosure : hks::ChunkHeader
{
    void* function;
    HashTable* environment;
};

// src: reasoned names for the tagged values on the Lua stack
enum HksType
{
    HKS_TTABLE = 5
};

struct HksObject
{
    HksType type;
    union
    {
        HashTable* table;
        HksClosure* closure;
    } value;
};

namespace hks
{
// src: reasoned names for the call records and stack boundaries
class CallStack
{
public:
    struct ActivationRecord
    {
        HksObject* base;
        HksObject* top;
        const void* returnAddress;
    };

    ActivationRecord* base;
    ActivationRecord* limit;
    ActivationRecord* current;
    HksObject* stack;
    HksObject* stackLimit;
    HksObject* stackTop;

    // src: PC_PDB_2019 0x141a4f920
    int getLevel() const
    {
        return static_cast<int>(current - base);
    }
};

// src: reasoned names for the API stack pointers
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* limit;
    HksObject* storage;
};
}

// src: PC_PDB_2019 0x141a0e690
struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
};

typedef void* (*lua_Alloc)(void*, void*, size_t, size_t);

int luaL_newmetatable(lua_State* s, const char* name);
HksObject hks_obj_newlstringhashed(lua_State* s, const char* text, size_t length, unsigned int hash);
void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);
void hksL_register(lua_State* s, const char* name, const luaL_Reg* functions, int upvalues);
HksFile* hksf_wrapFileHandle(_iobuf* stream, lua_Alloc allocator, void* allocatorUD);
void hks_obj_rawseti(lua_State* s, const HksObject* table, int index, const HksObject* value);
void hks_obj_rawgeti(lua_State* s, const HksObject* table, int index, HksObject* value);
void hksi_lua_pushlstring(lua_State* s, const char* text, size_t length);
int hksi_lua_error(lua_State* s);
void hks_obj_gc_write_barrier(lua_State* s, hks::ChunkHeader* object, const HksObject* value);
void hksi_lua_setfield(lua_State* s, int tableIndex, const char* key);

namespace hks
{
void createFileHandle(lua_State* s, void* file, int handleType);
}

int luaopen_io(lua_State* s);
}

extern void hkbInternal_lua_createtable(hkbInternal::lua_State* s, int arrayCapacity, int hashCapacity);
extern hkbInternal::lua_Alloc hkbInternal_lua_getallocf(hkbInternal::lua_State* s, void** allocatorUD);
extern const hkbInternal::luaL_Reg helpers[];
extern const hkbInternal::luaL_Reg io_functions[];
extern const char str_io[];

// src: PC_PDB_2019 0x141a0e690
int hkbInternal::luaopen_io(lua_State* s)
{
    luaL_newmetatable(s, "FILE*");

    HksObject indexName = hks_obj_newlstringhashed(s, "__index", 7, 0xf6fa1f49);
    HksObject* indexSlot = s->m_apistack.top;
    *indexSlot = indexName;
    s->m_apistack.top = indexSlot + 1;

    HksObject* top = s->m_apistack.top;
    *top = top[-2];
    s->m_apistack.top = ++top;
    hks_obj_settable(s, top - 3, top - 2, top - 1);
    s->m_apistack.top -= 2;
    hksL_register(s, NULL, helpers, 1);
    --s->m_apistack.top;

    hkbInternal_lua_createtable(s, 3, 0);
    void* allocatorUD;
    lua_Alloc allocator = hkbInternal_lua_getallocf(s, &allocatorUD);

    FILE* output = stdout;
    void* allocatorContext = allocatorUD;
    hks::createFileHandle(s, hksf_wrapFileHandle(reinterpret_cast<_iobuf*>(output), allocator, allocatorContext), 2);
    top = s->m_apistack.top;
    hks_obj_rawseti(s, top - 2, 2, top - 1);
    --s->m_apistack.top;

    hks::createFileHandle(s, hksf_wrapFileHandle(reinterpret_cast<_iobuf*>(stdin), allocator, allocatorContext), 2);
    top = s->m_apistack.top;
    hks_obj_rawseti(s, top - 2, 1, top - 1);
    --s->m_apistack.top;

    hks::createFileHandle(s, hksf_wrapFileHandle(reinterpret_cast<_iobuf*>(stderr), allocator, allocatorContext), 2);
    top = s->m_apistack.top;
    hks_obj_rawseti(s, top - 2, 3, top - 1);
    --s->m_apistack.top;

    if (s->m_callStack.getLevel() < 0)
    {
        hksi_lua_pushlstring(s, "no calling environment", sizeof("no calling environment") - 1);
        hksi_lua_error(s);
    }

    HksObject* base = s->m_apistack.base;
    top = s->m_apistack.top;
    HksObject* environment = &s->m_cEnv;
    HksClosure* caller = base[-1].value.closure;
    HksObject* newEnvironment = top - 1;
    HashTable* callerEnvironment = caller->environment;
    s->m_cEnv.type = HKS_TTABLE;
    s->m_cEnv.value.table = callerEnvironment;
    *environment = *newEnvironment;
    HksClosure* closure = s->m_apistack.base[-1].value.closure;
    closure->environment = newEnvironment->value.table;
    hks_obj_gc_write_barrier(s, closure, newEnvironment);
    s->m_apistack.top = newEnvironment;

    hksL_register(s, str_io, io_functions, 1);

    caller = s->m_apistack.base[-1].value.closure;
    top = s->m_apistack.top;
    callerEnvironment = caller->environment;
    s->m_cEnv.type = HKS_TTABLE;
    s->m_cEnv.value.table = callerEnvironment;
    hks_obj_rawgeti(s, environment, 2, top);
    s->m_apistack.top = top + 1;
    hksi_lua_setfield(s, -2, "stdout");

    base = s->m_apistack.base;
    top = s->m_apistack.top;
    callerEnvironment = base[-1].value.closure->environment;
    s->m_cEnv.value.table = callerEnvironment;
    s->m_cEnv.type = HKS_TTABLE;
    hks_obj_rawgeti(s, environment, 1, top);
    s->m_apistack.top = top + 1;
    hksi_lua_setfield(s, -2, "stdin");

    base = s->m_apistack.base;
    top = s->m_apistack.top;
    callerEnvironment = base[-1].value.closure->environment;
    s->m_cEnv.type = HKS_TTABLE;
    s->m_cEnv.value.table = callerEnvironment;
    hks_obj_rawgeti(s, environment, 3, top);
    s->m_apistack.top = top + 1;
    hksi_lua_setfield(s, -2, "stderr");

    return 1;
}
}   // namespace ns_hkbInternal_luaopen_io

// @f4 0x141a0e9e0  Havok/script/vm/virtualmachine/lib/lib-os.cpp:482
extern unsigned char os_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_os(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "os", os_functions, 1);
    return 1;
}

// @f4 0x141a0ea10  Havok/script/vm/virtualmachine/lib/lib-string.cpp:806
namespace ns_hkbInternal_luaopen_string {
// Havok Script (hks) string library: luaopen_string, as Lua 5.1's lstrlib.c, with hks's precompiled
// string.format pattern and its stack inlines.
namespace hkbInternal
{
    struct lua_State;
    typedef int (*lua_CFunction)(lua_State* L);

    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    struct luaL_Reg
    {
        const char* name;
        lua_CFunction func;
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    namespace hks
    {
        struct rg_state;
        rg_state* parse_pattern(lua_State* L, const char* pattern, size_t len, int flags, char* error);
    }

    void hksL_register(lua_State* L, const char* libname, const luaL_Reg* l, int nup);
    void hksi_lua_pushlstring(lua_State* L, const char* s, size_t l);
    void hks_pushcclosure(lua_State* L, lua_CFunction fn, int n, const char* name, int treatAsStatic, int unk);
    void hks_obj_settable(lua_State* L, const HksObject* t, const HksObject* k, const HksObject* v);
    int hks_obj_setmetatable(lua_State* L, const HksObject* obj, const HksObject* mt);
    void lua_createtable(lua_State* L, int narr, int nrec);
}

extern const hkbInternal::luaL_Reg string_functions[];   // strlib
extern const char* s_pattern;                     // the pattern string.format scans its format strings with
int hkbInternal_hks_string_format(hkbInternal::lua_State* L);         // str_format

namespace hkbInternal
{
    __forceinline void hksi_lua_pushvalue(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        *top = top[idx];
        L->m_top = top + 1;
    }

    // t[k] = v for t at idx, k and v the two top values; pops k and v
    __forceinline void hksi_lua_settable(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        hks_obj_settable(L, top + idx, top - 2, top - 1);
        L->m_top -= 2;
    }

    __forceinline void hksi_lua_setmetatable(lua_State* L, int objindex)
    {
        HksObject* const& top = L->m_top;
        const HksObject* obj = top + objindex;
        if (obj >= L->m_base)
        {
            hks_obj_setmetatable(L, obj, L->m_top - 1);
            L->m_top -= 1;
        }
    }

    __forceinline void hksi_lua_pop(lua_State* L, int n)
    {
        L->m_top -= n;
    }

    __forceinline void createmetatable(lua_State* L)
    {
        hksi_lua_pushlstring(L, "__index", sizeof("__index") - 1);
        lua_createtable(L, 0, 1);   // create metatable for strings
        hksi_lua_pushvalue(L, -2);   // a dummy string
        hksi_lua_pushvalue(L, -4);   // string library...
        hksi_lua_settable(L, -3);   // ...is the __index metamethod
        hksi_lua_setmetatable(L, -2);   // set the string metatable
        hksi_lua_pop(L, 1);   // pop dummy string
    }

    // src: PC_PDB_2019 0x141a0ea10
    int luaopen_string(lua_State* s)
    {
        hksL_register(s, "string", string_functions, 1);
        hksi_lua_pushlstring(s, "format", sizeof("format") - 1);
        hks::parse_pattern(s, s_pattern, strlen(s_pattern), 0, 0);   // precompiled format pattern, the upvalue
        hks_pushcclosure(s, hkbInternal_hks_string_format, 1, "string.format", 1, 0);
        hksi_lua_settable(s, -3);   // string.format
        createmetatable(s);
        return 1;
    }
}
}   // namespace ns_hkbInternal_luaopen_string

// @f4 0x141a0eb60  Havok/script/vm/virtualmachine/lib/lib-math.cpp:336
namespace ns_hkbInternal_luaopen_math {
namespace hkbInternal {

struct lua_State;

struct HksObject {
    int type;
    union {
        float number;
        double real;
        void* pointer;
    } value;
};

struct luaL_Reg {
    const char* name;
    void* func;
};

namespace hks {
struct ChunkHeader { char data[16]; };
struct ApiStack { HksObject* top; };
}

struct lua_State {
    hks::ChunkHeader header;
    void* m_global;
    char m_callStack[48];
    hks::ApiStack m_apistack;
    char rest[128];
};

void hksL_register(lua_State* s, const char* name, const luaL_Reg* reg, int nup);
void hksi_lua_setfield(lua_State* s, int idx, const char* name);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
HksObject hks_obj_getfield(lua_State* s, HksObject obj, HksObject key);

}

extern const hkbInternal::luaL_Reg math_functions[];
extern const char str_math[];
extern const char str_fmod[];
extern const char str_pi[];
extern const char str_huge[];
extern const char str_mod_2[];
extern double* imp_HUGE;

// src: PC_PDB_2019 0x141a0eb60
namespace hkbInternal {
int luaopen_math(lua_State* s)
{
    hksL_register(s, str_math, math_functions, 1);

    HksObject* t = s->m_apistack.top;
    t->value.number = 3.14159265358979323846f;
    t->type = 3;
    s->m_apistack.top = t + 1;
    hksi_lua_setfield(s, -2, str_pi);

    t = s->m_apistack.top;
    t->value.number = static_cast<float>(*imp_HUGE);
    t->type = 3;
    s->m_apistack.top = t + 1;
    hksi_lua_setfield(s, -2, str_huge);

    HksObject table = s->m_apistack.top[-1];
    hksi_lua_pushlstring(s, str_fmod, 4);
    HksObject key = s->m_apistack.top[-1];
    HksObject fmod = hks_obj_getfield(s, table, key);
    HksObject* t2 = s->m_apistack.top;
    t2[-1] = fmod;
    s->m_apistack.top = t2;
    hksi_lua_setfield(s, -2, str_mod_2);
    return 1;
}
}
}   // namespace ns_hkbInternal_luaopen_math

// @f4 0x141a0ec80  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:973
namespace ns_hkbInternal_luaopen_debug {
extern unsigned char debug_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_debug(void* s)
{
    hkbInternal_hksL_register(s, "debug", debug_functions, 1);
    return 1;
}
}   // namespace ns_hkbInternal_luaopen_debug

// @f4 0x141a0ecb0  Havok/script/vm/virtualmachine/lib/lib-profile.cpp:273
extern unsigned char profile_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_profile(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "profile", profile_functions, 1);
    return 1;
}

// @f4 0x141a0ece0  Havok/script/vm/virtualmachine/lib/lib-package.cpp:511
namespace ns_hkbInternal_luaopen_package {
// src: PC_PDB_2019 0x141a0ece0 hkbInternal::luaopen_package
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State;
typedef int (*lua_CFunction)(lua_State*);
struct luaL_Reg { const char* name; lua_CFunction func; };
namespace hks {
struct ChunkHeader { char pad[0x10]; };
struct HksGlobal;
struct CallStack { char pad[0x30]; };
struct ApiStack { HksObject* top; HksObject* base; HksObject* alloc_top; HksObject* bottom; };
}
struct lua_State : hks::ChunkHeader {
  hks::HksGlobal* m_global;
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
  void* pending;
  HksObject globals;
  HksObject m_cEnv;
};
void hksL_register(lua_State* s, const char* libname, const luaL_Reg* l, int nup);
void hks_pushcclosure(lua_State* s, lua_CFunction fn, int n, const char* name, int a, int b);
void hks_obj_rawseti(lua_State* s, const HksObject* t, int n, const HksObject* v);
void hks_obj_rawset(lua_State* s, const HksObject* t, const HksObject* k, const HksObject* v);
void hksi_lua_setfield(lua_State* s, int idx, const char* k);
const char* luaL_findtable(lua_State* s, int idx, const char* fname, int szhint);
HksObject hks_obj_newlstringhashed(lua_State* s, const char* str, unsigned long long l, unsigned int hash);
}
int hkbInternal_lua_createtable(hkbInternal::lua_State* s, int narr, int nrec);
extern const hkbInternal::luaL_Reg pkg_gbl_fxns[];
extern const hkbInternal::luaL_Reg pkgs_fnregs[];
extern const hkbInternal::luaL_Reg pkg_loaders[];
namespace hkbInternal {
static inline void PushString(lua_State* s, const char* str, unsigned long long l, unsigned int h)
{
  HksObject o = hks_obj_newlstringhashed(s, str, l, h);
  HksObject* t = s->m_apistack.top;
  *t = o;
  s->m_apistack.top = t + 1;
}
int luaopen_package(lua_State* s)
{
  HksObject* t = s->m_apistack.top;
  *t = s->globals;
  s->m_apistack.top = t + 1;
  hksL_register(s, 0, pkg_gbl_fxns, 1);
  s->m_apistack.top -= 1;
  hksL_register(s, "package", pkgs_fnregs, 1);
  hkbInternal_lua_createtable(s, 4, 0);
  for (int i = 0; pkg_loaders[i].func; i++) {
    hks_pushcclosure(s, pkg_loaders[i].func, 0, pkg_loaders[i].name, 1, 0);
    hks_obj_rawseti(s, s->m_apistack.top - 2, i + 1, s->m_apistack.top - 1);
    s->m_apistack.top -= 1;
  }
  hksi_lua_setfield(s, -2, "loaders");
  luaL_findtable(s, -10000, "_LOADED", 2);
  hksi_lua_setfield(s, -2, "loaded");
  PushString(s, "preload", 7, 0x4f73d2f3);
  hkbInternal_lua_createtable(s, 0, 1);
  hks_obj_rawset(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
  s->m_apistack.top -= 2;
  PushString(s, "path", 4, 0x3658f3c4);
  PushString(s, ".\\?.lua;!\\?.lua;!\\init.lua;", 0x1b, 0x36f295cb);
  hks_obj_rawset(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
  s->m_apistack.top -= 2;
  PushString(s, "cpath", 5, 0xc7ffc163);
  PushString(s, ".\\?.dll;!\\?.dll;!\\loadall.dll;", 0x1e, 0x4bde614a);
  hks_obj_rawset(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
  s->m_apistack.top -= 2;
  return 1;
}
}
}   // namespace ns_hkbInternal_luaopen_package

// @f4 0x141a0efd0  Havok/script/vm/virtualmachine/lib/lib-havokscript.cpp:137
namespace ns_hkbInternal_luaopen_hks {
extern unsigned char hks_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_hks(void* s)
{
    hkbInternal_hksL_register(s, "havokscript", hks_functions, 1);
    return 1;
}
}   // namespace ns_hkbInternal_luaopen_hks

// @f4 0x141a0f000  Havok/script/vm/virtualmachine/lib/lib-serialize.cpp:167
extern unsigned char serialize_functions[];
void hkbInternal_hksL_register(void*, const char*, void*, int);

int hkbInternal_luaopen_serialize(void* apArg1)
{
    hkbInternal_hksL_register(apArg1, "serialize", serialize_functions, 1);
    return 1;
}

// @f4 0x141a0f030  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:1044
extern void hkbInternal_hks_Serializer_persist(uint64_t);

void hkbInternal_hks_persist(uint64_t L,uint64_t writer,uint64_t ud)
{
  uint64_t frame58[9];

  frame58[1] = 0;
  frame58[3] = 0;
  frame58[5] = 0;
  frame58[6] = 0;
  frame58[7] = 0;
  frame58[8] = 0;
  frame58[0] = L;
  frame58[2] = writer;
  frame58[4] = ud;
  hkbInternal_hks_Serializer_persist((uint64_t)(frame58));
  return;
}

// @f4 0x141a0f080  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:1052
namespace ns_hkbInternal_hks_unpersist {
namespace hkbInternal {

struct lua_State;

typedef const char* (*lua_Reader)(lua_State* L, void* ud, unsigned __int64* size);
typedef int (*lua_Writer)(lua_State* L, const void* p, unsigned __int64 size, void* ud);

namespace hks {

// Saves or restores a Lua state through a reader or writer callback.  src: PC_PDB_2019
class Serializer {
public:
    Serializer(lua_State* L, lua_Reader reader, void* ud)
        : m_state(L), m_reader(reader), m_writer(0), m_userData(ud), m_buffer(0), m_bufferSize(0), m_position(0),
          m_objects(0), m_numObjects(0)
    {
    }

    void unpersist();

    lua_State* m_state;
    lua_Reader m_reader;
    lua_Writer m_writer;
    void* m_userData;
    const char* m_buffer;
    unsigned __int64 m_bufferSize;
    unsigned __int64 m_position;
    void* m_objects;
    unsigned __int64 m_numObjects;
};

}

// Restores a state saved by hks_persist.  src: PC_PDB_2019 0x141a0f080
void hks_unpersist(lua_State* L, lua_Reader reader, void* ud)
{
    hks::Serializer serialize(L, reader, ud);
    serialize.unpersist();
}

}
}   // namespace ns_hkbInternal_hks_unpersist

// @f4 0x141a0f0d0  Havok/script/vm/virtualmachine/vm-aux.cpp:913
namespace ns_hkbInternal_luaL_openlibs {
namespace hkbInternal
{
    struct lua_State;

    typedef int (*lua_CFunction)(lua_State*);

    struct luaL_Reg
    {
        const char* name;
        lua_CFunction func;
    };

    // lualibs: the standard libraries to open, terminated by a null name
    extern const luaL_Reg libs[];

    // hks_pushnamedcclosure / lua_call: one-jump API thunks to hksi_hks_pushnamedcclosure / hksi_lua_call (no symbols)
    void hks_pushnamedcclosure(lua_State* s, lua_CFunction fn, int n, const char* functionName, int treatClosureAsFunc);
    void hkbInternal_lua_call(lua_State* s, int nargs, int nresults);

    // Opens every standard library: calls each library's opener as a named C function.
    // src: PC_PDB_2019 0x141a0f0d0
    void luaL_openlibs(lua_State* s)
    {
        for (int i = 0; libs[i].name; ++i)
        {
            hks_pushnamedcclosure(s, libs[i].func, 0, libs[i].name, 0);
            hkbInternal_lua_call(s, 0, 0);
        }
    }
}
}   // namespace ns_hkbInternal_luaL_openlibs

// @f4 0x141a0f160  Havok/script/vm/virtualmachine/vm-aux.cpp:96
namespace ns_hkbInternal_luaL_addchar {
namespace hkbInternal
{
    struct luaL_Buffer;
    void hksi_luaL_addchar(luaL_Buffer* buffer, char c);

    // src: PC_PDB_2019 0x141a0f160
    void luaL_addchar(luaL_Buffer* buffer, char c)
    {
        hksi_luaL_addchar(buffer, c);
    }
}
}   // namespace ns_hkbInternal_luaL_addchar

// @f4 0x141a0f170  Havok/script/vm/virtualmachine/vm-aux.cpp:83
namespace ns_hkbInternal_hksi_luaL_addchar {
struct luaL_Buffer {
    uint8_t* cursor;
};

void hkbInternal_hksi_bufferToStack();

void hkbInternal_hksi_luaL_addchar(luaL_Buffer* buffer, char c)
{
    if ((uint64_t)((uint8_t*)buffer - buffer->cursor + 0x218) < 1)
        hkbInternal_hksi_bufferToStack();
    *buffer->cursor = c;
    ++buffer->cursor;
}
}   // namespace ns_hkbInternal_hksi_luaL_addchar

// @f4 0x141a0f1c0  Havok/script/vm/virtualmachine/vm-aux.cpp:132
namespace ns_hkbInternal_luaL_addlstring {
namespace hkbInternal
{
    struct luaL_Buffer;
    void hksi_luaL_addlstring(luaL_Buffer* buffer, const char* s, size_t len);

    // src: PC_PDB_2019 0x141a0f1c0
    void luaL_addlstring(luaL_Buffer* buffer, const char* s, size_t len)
    {
        hksi_luaL_addlstring(buffer, s, len);
    }
}
}   // namespace ns_hkbInternal_luaL_addlstring

// @f4 0x141a0f1d0  Havok/script/vm/virtualmachine/vm-aux.cpp:104
namespace ns_hkbInternal_hksi_luaL_addlstring {
namespace hkbInternal
{
struct lua_State;

struct luaL_Buffer
{
    char* p;
    int lvl;
    lua_State* L;
    char buffer[512];
};

void hksi_luaL_addlstring(luaL_Buffer* buffer, char const* s, unsigned __int64 len);
}

void hkbInternal_hksi_bufferToStack(hkbInternal::luaL_Buffer* buffer);

// src: PC_PDB_2019 0x141a0f1d0
void hkbInternal::hksi_luaL_addlstring(luaL_Buffer* buffer, char const* s, unsigned __int64 len)
{
    if (len == 0)
        return;

    unsigned __int64 remaining = len;
    char const* src = s;
    luaL_Buffer* state = buffer;

    do
    {
        unsigned __int64 available = (unsigned __int64)state - (unsigned __int64)state->p + 0x218;
        unsigned __int64 chunk = available;
        if (chunk > remaining)
            chunk = remaining;

        if (chunk != 0)
        {
            memcpy(state->p, src, chunk);
            state->p += chunk;
            src += chunk;
            remaining -= chunk;
        }
        else
        {
            hkbInternal_hksi_bufferToStack(state);
        }
    } while (remaining != 0);
}
}   // namespace ns_hkbInternal_hksi_luaL_addlstring

// @f4 0x141a0f260  Havok/script/vm/virtualmachine/vm-aux.cpp:140
// src: PC_PDB_2019 0x141a0f260  void hkbInternal::luaL_addsize(hkbInternal::luaL_Buffer* buffer, unsigned __int64 n)
struct hkbInternal_luaL_addsize
{
    uint64_t value;           // 0x00
    void add(uint64_t v);
};

void hkbInternal_luaL_addsize::add(uint64_t v)
{
    value += v;
}

// @f4 0x141a0f270  Havok/script/vm/virtualmachine/vm-aux.cpp:153
namespace ns_hkbInternal_luaL_addstring {
namespace hkbInternal
{
    struct luaL_Buffer;
    void hksi_luaL_addstring(luaL_Buffer* b, const char* s);

    // src: PC_PDB_2019 0x141a0f270
    void luaL_addstring(luaL_Buffer* b, const char* s)
    {
        hksi_luaL_addstring(b, s);
    }
}
}   // namespace ns_hkbInternal_luaL_addstring

// @f4 0x141a0f280  Havok/script/vm/virtualmachine/vm-aux.cpp:148
namespace ns_hkbInternal_hksi_luaL_addstring {
// src: PC_PDB_2019 0x141a0f280

namespace hkbInternal
{

class lua_State;

struct luaL_Buffer
{
    char* p;           // 0x000
    int lvl;           // 0x008
    lua_State* L;      // 0x010
    char buffer[512];  // 0x018
};

void hksi_luaL_addlstring(luaL_Buffer* b, const char* s, size_t length);

void hksi_luaL_addstring(luaL_Buffer* b, const char* s)
{
    hksi_luaL_addlstring(b, s, strlen(s));
}

}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_luaL_addstring

// @f4 0x141a0f2a0  Havok/script/vm/virtualmachine/vm-aux.cpp:201
namespace ns_hkbInternal_luaL_addvalue {
namespace hkbInternal
{
    struct luaL_Buffer;
    void hksi_luaL_addvalue(luaL_Buffer* buffer);

    // src: PC_PDB_2019 0x141a0f2a0
    void luaL_addvalue(luaL_Buffer* buffer)
    {
        hksi_luaL_addvalue(buffer);
    }
}
}   // namespace ns_hkbInternal_luaL_addvalue

// @f4 0x141a0f2b0  Havok/script/vm/virtualmachine/vm-aux.cpp:161
namespace ns_hkbInternal_hksi_luaL_addvalue {
namespace hkbInternal {

struct HksObject {
    uint64_t t;
    uint64_t v;
};

struct ApiStackStub {
    HksObject* top;
    HksObject* base;
    uint8_t unk10[0x10];
};

struct lua_State {
    uint8_t unk00[0x48];
    ApiStackStub m_apistack;     // +0x48
    uint8_t unk68[0xe8 - 0x68];
};

struct luaL_Buffer {
    char* p;
    int lvl;
    lua_State* L;
    char buffer[512];
};

const char* hks_obj_tolstring(lua_State* L, HksObject* obj, size_t* len);
struct HksBuffer;
void hksi_bufferToStack(HksBuffer* B);
void hksi_luaL_addlstring(luaL_Buffer* B, const char* s, size_t l);

__forceinline const char* lua_tolstring(lua_State* L, size_t* len)
{
    HksObject* o = L->m_apistack.top - 1;
    if (o < L->m_apistack.base)
        return 0;
    return hks_obj_tolstring(L, o, len);
}

__forceinline int lua_gettop(lua_State* L)
{
    return (int)(L->m_apistack.top - L->m_apistack.base);
}

__forceinline void lua_insert(lua_State* L, int idx)
{
    HksObject* top = L->m_apistack.top;
    int c = idx > 0 ? lua_gettop(L) - idx + 1 : -idx;
    __int64 count = c;
    HksObject value = top[-1];
    for (__int64 i = 1; i < count; ++i)
        top[-i] = top[-i - 1];
    top[-count] = value;
    L->m_apistack.top = top;
}

__forceinline void lua_remove(lua_State* L, int idx)
{
    HksObject* top = L->m_apistack.top;
    int r = idx;
    if (idx > 0)
        r = idx - (int)(top - L->m_apistack.base) - 1;
    __int64 rel = r;
    if (rel < 0) {
        for (__int64 i = rel; i < 0; ++i)
            top[i] = top[i + 1];
    }
    L->m_apistack.top = top - 1;
}

// src: PC_PDB_2019 0x141a0f2b0
void hksi_luaL_addvalue(luaL_Buffer* buffer)
{
    size_t length;
    const char* s = lua_tolstring(buffer->L, &length);
    size_t room = (size_t)(buffer->buffer + 512 - buffer->p);
    size_t remaining = length;
    size_t n = room > remaining ? remaining : room;
    if (n) {
        memcpy(buffer->p, s, n);
        buffer->p += n;
        s += n;
        remaining -= n;
    }
    if (remaining == 0) {
        buffer->L->m_apistack.top--;
        return;
    }
    int idx = lua_gettop(buffer->L) - buffer->lvl - 1;
    lua_insert(buffer->L, idx);
    hksi_bufferToStack((HksBuffer*)buffer);
    hksi_luaL_addlstring(buffer, s, remaining);
    lua_remove(buffer->L, idx);
}

}
}   // namespace ns_hkbInternal_hksi_luaL_addvalue

// @f4 0x141a0f440  Havok/script/vm/virtualmachine/vm-aux.cpp:209
void hkbInternal_luaL_argerror(void* self, uint32_t index, void* value);

void hkbInternal_luaL_argcheck(void* self, uint32_t index, uint32_t count, void* value)
{
    if (index == 0)
        hkbInternal_luaL_argerror(self, count, value);
}

// @f4 0x141a0f460  Havok/script/vm/virtualmachine/vm-aux.cpp:243
namespace ns_hkbInternal_luaL_argerror {
namespace hkbInternal
{
    struct lua_State;
    int hksi_luaL_argerror(lua_State* s, int narg, const char* extramsg);

    // src: PC_PDB_2019 0x141a0f460
    int luaL_argerror(lua_State* s, int narg, const char* extramsg)
    {
        return hksi_luaL_argerror(s, narg, extramsg);
    }
}
}   // namespace ns_hkbInternal_luaL_argerror

// @f4 0x141a0f470  Havok/script/vm/virtualmachine/vm-aux.cpp:219
namespace ns_hkbInternal_hksi_luaL_argerror {
namespace hkbInternal {

struct lua_State;

struct lua_Debug
{
    int event;                  // 0x00
    const char* name;           // 0x08
    char pad[0x250 - 0x10];
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);
int hksi_luaL_error(lua_State* s, const char* fmt, ...);

// src: PC_PDB_2019 0x141a0f470
int hksi_luaL_argerror(lua_State* s, int narg, const char* extramsg)
{
    lua_Debug ar;
    if (!hksi_lua_getstack(s, 0, &ar))
        return hksi_luaL_error(s, "bad argument #%d (%s)", narg, extramsg);
    hksi_lua_getinfo(s, "n", &ar);
    if (ar.name == 0)
        ar.name = "?";
    else if (strcmp(ar.name, "method") == 0)
        narg--;
    return hksi_luaL_error(s, "bad argument #%d to '%s' (%s)", narg, ar.name, extramsg);
}

}
}   // namespace ns_hkbInternal_hksi_luaL_argerror

// @f4 0x141a0f540  Havok/script/vm/virtualmachine/vm-aux.cpp:260
namespace ns_hkbInternal_luaL_buffinit {
namespace hkbInternal
{
    struct lua_State;
    struct luaL_Buffer;
    void hksi_luaL_buffinit(lua_State* s, luaL_Buffer* b);

    // src: PC_PDB_2019 0x141a0f540
    void luaL_buffinit(lua_State* s, luaL_Buffer* b)
    {
        hksi_luaL_buffinit(s, b);
    }
}
}   // namespace ns_hkbInternal_luaL_buffinit

// @f4 0x141a0f550  Havok/script/vm/virtualmachine/vm-aux.cpp:251
namespace ns_hkbInternal_hksi_luaL_buffinit {
struct luaL_Buffer;

struct luaL_Buffer
{
    void* p; // +0x0
    int lvl; // +0x8
    uint8_t padc[0x4];
    void* L; // +0x10
    unsigned char m18; // +0x18
};


void* hkbInternal_hksi_luaL_buffinit(void* s, luaL_Buffer* b)
{
    b->L = s;
    b->lvl = 0;
    b->p = &b->m18;
    return &b->m18;
}
}   // namespace ns_hkbInternal_hksi_luaL_buffinit

// @f4 0x141a0f570  Havok/script/vm/virtualmachine/vm-aux.cpp:284
namespace ns_hkbInternal_luaL_callmeta {
namespace hkbInternal {

struct HksObject {
    uint32_t m_type;
    uint32_t m_pad;
    uint64_t m_value;
};

namespace hks {

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

} // namespace hks

struct lua_State {
    uint8_t m_pad00[72];
    hks::ApiStack m_apistack;
    uint8_t m_pad68[232 - 104];
};

int luaL_getmetafield(lua_State* s, int obj, const char* e);
void hksi_lua_pushvalue(lua_State* s, int index);

} // namespace hkbInternal

extern "C" void hkbInternal_lua_call(hkbInternal::lua_State* s, int nargs, int nresults);

namespace hkbInternal {

// src: PC_PDB_2019 0x141a0f570
int luaL_callmeta(lua_State* s, int obj, const char* e) {
    if (obj <= 0) {
        obj += static_cast<int>(s->m_apistack.top - s->m_apistack.base) + 1;
    }
    if (luaL_getmetafield(s, obj, e)) {
        hksi_lua_pushvalue(s, obj);
        hkbInternal_lua_call(s, 1, 1);
        return 1;
    }
    return 0;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_luaL_callmeta

// @f4 0x141a0f5e0  Havok/script/vm/virtualmachine/vm-aux.cpp:300
namespace ns_hkbInternal_luaL_checkany {
void hkbInternal_luaL_argerror(void*, int, const char*);
int hkbInternal_hksi_lua_type(void*, int);

void hkbInternal_luaL_checkany(void* s, int narg)
{
    if (hkbInternal_hksi_lua_type(s, narg) == -1)
    {
        hkbInternal_luaL_argerror(s, narg, "value expected");
    }
}
}   // namespace ns_hkbInternal_luaL_checkany

// @f4 0x141a0f620  Havok/script/vm/virtualmachine/vm-aux.cpp:310
void hkbInternal_luaL_typerror(void*, int, const char*);
int hkbInternal_hksi_lua_isnumber(void*, int);
int hkbInternal_hksi_lua_tointeger(void*, int);

int hkbInternal_luaL_checkinteger(void* apArg1, int apArg2)
{
    int result = hkbInternal_hksi_lua_tointeger(apArg1, apArg2);
    if (result == 0)
    {
        int result2 = hkbInternal_hksi_lua_isnumber(apArg1, apArg2);
        if (result2 == 0)
        {
            hkbInternal_luaL_typerror(apArg1, apArg2, "integer");
        }
    }
    return result;
}

// @f4 0x141a0f680  Havok/script/vm/virtualmachine/vm-aux.cpp:334
namespace ns_hkbInternal_luaL_checklstring {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_luaL_checklstring(lua_State* s, int narg, size_t* len);

    // src: PC_PDB_2019 0x141a0f680
    const char* luaL_checklstring(lua_State* s, int narg, size_t* l)
    {
        return hksi_luaL_checklstring(s, narg, l);
    }
}
}   // namespace ns_hkbInternal_luaL_checklstring

// @f4 0x141a0f690  Havok/script/vm/virtualmachine/vm-aux.cpp:322
namespace ns_hkbInternal_hksi_luaL_checklstring {
extern void hkbInternal_hksi_luaL_typerror(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbInternal_hksi_lua_tolstring(void);

int64_t hkbInternal_hksi_luaL_checklstring(uint64_t s,uint32_t narg)
{
  int64_t tolstring;

  tolstring = hkbInternal_hksi_lua_tolstring();
  if (tolstring == 0) {
    hkbInternal_hksi_luaL_typerror((uint64_t)(s), (uint64_t)(narg), (uint64_t)("string"));
  }
  return tolstring;
}
}   // namespace ns_hkbInternal_hksi_luaL_checklstring

// @f4 0x141a0f740  Havok/script/vm/virtualmachine/vm-aux.cpp:354
namespace ns_hkbInternal_luaL_checkoption {
namespace hkbInternal {

struct lua_State;

int hkss_stringPrint(char* buf, size_t size, const char* fmt, ...);
int luaL_argerror(lua_State* s, int narg, const char* extramsg);
const char* luaL_optlstring(lua_State* s, int narg, const char* def, size_t* len);
int luaL_typerror(lua_State* s, int narg, const char* tname);

}

namespace hkbInternal {
// src: PC_PDB_2019 0x141a0f740
int luaL_checkoption(lua_State* s, int narg, const char* def, const char* const* const lst)
{
    int i = 0;
    const char* name = luaL_optlstring(s, narg, 0, 0);
    if (!name) {
        if (!def)
            return luaL_typerror(s, narg, "string");
        name = def;
    }
    while (lst[i]) {
        if (strcmp(lst[i], name) == 0)
            break;
        ++i;
    }
    if (!lst[i]) {
        char buffer[64];
        hkss_stringPrint(buffer, 64, "invalid option '%s'", name);
        luaL_argerror(s, narg, buffer);
        return 0;
    }
    return i;
}
}
}   // namespace ns_hkbInternal_luaL_checkoption

// @f4 0x141a0f830  Havok/script/vm/virtualmachine/vm-aux.cpp:397
namespace ns_hkbInternal_luaL_checkstack {
namespace hkbInternal
{
    struct lua_State;
    void hksi_luaL_checkstack(lua_State* s, int sz, const char* msg);

    // src: PC_PDB_2019 0x141a0f830
    void luaL_checkstack(lua_State* s, int sz, const char* msg)
    {
        hksi_luaL_checkstack(s, sz, msg);
    }
}
}   // namespace ns_hkbInternal_luaL_checkstack

// @f4 0x141a0f840  Havok/script/vm/virtualmachine/vm-aux.cpp:387
namespace ns_hkbInternal_hksi_luaL_checkstack {
namespace hkbInternal {

struct lua_State;

struct HksObject {
    char m_data[16];
};

namespace hks {

struct ApiStack {
    HksObject* m_top;    // +0x00 of ApiStack (lua_State +0x48)
    void*      m_pad;    // +0x08
    HksObject* m_last;   // +0x10 of ApiStack (lua_State +0x58)
};

struct CallStack {
    char m_data[48];     // lua_State +0x18 .. +0x48
    void growApiStack(lua_State* s, int n);
};

} // namespace hks

struct lua_State {
    char                 m_chunk[0x18];   // +0x00 ChunkHeader and m_global
    hks::CallStack       m_callStack;      // +0x18
    hks::ApiStack        m_apistack;       // +0x48
    char                 m_rest[232 - 0x68];
};

void hksi_luaL_checkstack(lua_State* s, int sz, char const* msg);

} // namespace hkbInternal

// src: PC_PDB_2019 0x141a0f840
void hkbInternal::hksi_luaL_checkstack(hkbInternal::lua_State* s, int sz, char const* msg)
{
    if (sz > 0 && s->m_apistack.m_top + sz > s->m_apistack.m_last)
        s->m_callStack.growApiStack(s, sz);
}
}   // namespace ns_hkbInternal_hksi_luaL_checkstack

// @f4 0x141a0f870  Havok/script/vm/virtualmachine/vm-aux.cpp:414
namespace ns_hkbInternal_luaL_checktype {
namespace hkbInternal
{
    struct lua_State;
    void hksi_luaL_checktype(lua_State* s, int narg, int t);

    // src: PC_PDB_2019 0x141a0f870
    void luaL_checktype(lua_State* s, int narg, int t)
    {
        hksi_luaL_checktype(s, narg, t);
    }
}
}   // namespace ns_hkbInternal_luaL_checktype

// @f4 0x141a0f880  Havok/script/vm/virtualmachine/vm-aux.cpp:404
uint32_t hkbInternal_hksi_lua_type(void* self);
void* hkbInternal_hksi_lua_typename(void* self, uint32_t index);
void hkbInternal_hksi_luaL_typerror(void* self, uint32_t index, void* value);

void hkbInternal_hksi_luaL_checktype(void* self, uint32_t narg, uint32_t t)
{
    if (hkbInternal_hksi_lua_type(self) != t)
    {
        void* value = hkbInternal_hksi_lua_typename(self, t);
        hkbInternal_hksi_luaL_typerror(self, narg, value);
    }
}

// @f4 0x141a0f8d0  Havok/script/vm/virtualmachine/vm-aux.cpp:445
namespace ns_hkbInternal_luaL_checkudata {
// Havok Script (hks) auxiliary library: luaL_checkudata, as Lua 5.1's lauxlib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;     // 0x48
        HksObject* m_base;    // 0x50
    };

    int hksi_lua_isuserdata(lua_State* L, int idx);
    int hksi_lua_getmetatable(lua_State* L, int idx);
    void* hksi_lua_touserdata(lua_State* L, int idx);
    void luaL_getmetatable(lua_State* L, const char* tname);
    int luaL_typerror(lua_State* L, int narg, const char* tname);
    int hks_obj_rawequal(lua_State* L, const HksObject* t1, const HksObject* t2);

    inline const HksObject* hks_stackslot(lua_State* L, int idx, int& invalid)
    {
        const HksObject* o = L->m_top + idx;
        if (o >= L->m_base)
        {
            invalid = 0;
            return o;
        }
        invalid = 1;
        return 0;
    }

    inline int hksi_lua_rawequal(lua_State* L, int idx1, int idx2)
    {
        int bad1, bad2;
        const HksObject* o1 = hks_stackslot(L, idx1, bad1);
        const HksObject* o2 = hks_stackslot(L, idx2, bad2);
        int result = 0;
        if (!bad1 && !bad2)
            result = hks_obj_rawequal(L, o1, o2);
        return result;
    }

    inline void hksi_lua_pop(lua_State* L, int n)
    {
        L->m_top -= n;
    }

    // src: PC_PDB_2019 0x141a0f8d0
    void* luaL_checkudata(lua_State* s, int narg, const char* tname)
    {
        if (hksi_lua_isuserdata(s, narg))
        {
            if (hksi_lua_getmetatable(s, narg))   // does it have a metatable?
            {
                luaL_getmetatable(s, tname);   // get correct metatable
                HksObject* top = s->m_top;
                int equal = hksi_lua_rawequal(s, -1, -2);
                s->m_top = top - 2;   // remove both metatables
                if (equal)   // does it have the correct mt?
                    return hksi_lua_touserdata(s, narg);
            }
        }
        luaL_typerror(s, narg, tname);   // else error
        return 0;   // to avoid warnings
    }
}
}   // namespace ns_hkbInternal_luaL_checkudata

// @f4 0x141a0f9b0  Havok/script/vm/virtualmachine/vm-aux.cpp:514
// addr: 0x141a0f9b0
// src: reasoned

void hkbInternal_hks_prepareLError(void* self, const char* fmt, const char* extra, char* buf);
void hkbInternal_lua_error(void* self);

void hkbInternal_luaL_error(void* self, const char* fmt, ...)
{
    hkbInternal_hks_prepareLError(self, fmt, 0, (char*)((char**)&fmt + 1));
    hkbInternal_lua_error(self);
}

// @f4 0x141a0f9f0  Havok/script/vm/virtualmachine/vm-aux.cpp:500
namespace ns_hkbInternal_hksi_luaL_error {
namespace hkbInternal
{
    struct lua_State;
    enum HksError { HKS_ERRRUN = -100 };

    namespace hks
    {
        void hksi_prepareLError(lua_State* s, const char* fmt, const char* file, char* args);
    }

    int hksi_hks_error(lua_State* s, HksError error);

    // src: PC_PDB_2019 0x141a0f9f0
    int hksi_luaL_error(lua_State* s, const char* fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        hks::hksi_prepareLError(s, fmt, 0, args);
        return hksi_hks_error(s, HKS_ERRRUN);
    }
}
}   // namespace ns_hkbInternal_hksi_luaL_error

// @f4 0x141a0fa30  Havok/script/vm/virtualmachine/vm-aux.cpp:552
namespace ns_hkbInternal_luaL_getmetafield {
namespace hkbInternal
{
    struct lua_State;
    int hksi_luaL_getmetafield(lua_State* s, int obj, const char* e);

    // src: PC_PDB_2019 0x141a0fa30
    int luaL_getmetafield(lua_State* s, int obj, const char* e)
    {
        return hksi_luaL_getmetafield(s, obj, e);
    }
}
}   // namespace ns_hkbInternal_luaL_getmetafield

// @f4 0x141a0fa40  Havok/script/vm/virtualmachine/vm-aux.cpp:528
namespace ns_hkbInternal_hksi_luaL_getmetafield {
// src: PC_PDB_2019 0x141a0fa40
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* value;
};

struct lua_State {
    char unknown00[0x48];
    HksObject* m_top;   // 0x48
    HksObject* m_base;  // 0x50
};

int hksi_lua_getmetatable(lua_State* s, int obj);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

int hksi_luaL_getmetafield(lua_State* s, int obj, const char* e)
{
    if (!hksi_lua_getmetatable(s, obj))
        return 0;
    if (e == 0) {
        HksObject* top = s->m_top;
        top->t = 0;
        s->m_top = top + 1;
    } else {
        hksi_lua_pushlstring(s, e, strlen(e));
    }
    hks_obj_rawget(s, s->m_top - 2, s->m_top - 1, s->m_top - 1);
    const HksObject* field = s->m_top - 1;
    if (field >= s->m_base && (field->t & 0xf) == 0) {
        s->m_top -= 2;
        return 0;
    }
    HksObject* top = s->m_top;
    for (int i = -2; i < 0; ++i)
        top[i] = top[i + 1];
    s->m_top = top - 1;
    return 1;
}

}
}   // namespace ns_hkbInternal_hksi_luaL_getmetafield

// @f4 0x141a0fb10  Havok/script/vm/virtualmachine/vm-aux.cpp:560
namespace ns_hkbInternal_luaL_getmetatable {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* value;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloced;
    HksObject* bottom;
};

namespace hks {

struct HksGlobal
{
    char pad[0x1c8];
    HksObject m_registry;       // 0x1c8
};

}

struct lua_State
{
    char header[0x10];
    hks::HksGlobal* m_global;   // 0x10
    char callStack[0x30];
    ApiStack m_apistack;        // 0x48
};

void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
HksObject hks_obj_getfield(lua_State* s, HksObject obj, HksObject key);

// src: PC_PDB_2019 0x141a0fb10
void luaL_getmetatable(lua_State* s, const char* tname)
{
    HksObject registry = s->m_global->m_registry;
    if (!tname)
    {
        HksObject* top = s->m_apistack.top;
        top->t = 0;
        s->m_apistack.top = top + 1;
    }
    else
    {
        hksi_lua_pushlstring(s, tname, strlen(tname));
    }
    HksObject* top = s->m_apistack.top;
    HksObject result = hks_obj_getfield(s, registry, top[-1]);
    top = s->m_apistack.top;
    top[-1] = result;
    s->m_apistack.top = top;
}

}
}   // namespace ns_hkbInternal_luaL_getmetatable

// @f4 0x141a0fbb0  Havok/script/vm/virtualmachine/vm-aux.cpp:1337
namespace ns_hkbInternal_luaL_findtable {
namespace hkbInternal {

struct HksObject {
	uint32_t t;
	uint64_t v;
};

struct ApiStack {
	HksObject* top;
	HksObject* base;
};

struct lua_State {
	uint8_t pad_00[0x48];
	ApiStack m_apistack;
};

void hksi_lua_pushvalue(lua_State* s, int idx);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* dest);
void lua_createtable(lua_State* s, int narr, int nrec);
void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* val);

// src: PDB 1.10.155
const char* luaL_findtable(lua_State* s, int idx, const char* fname, int szhint)
{
	hksi_lua_pushvalue(s, idx);
	const char* e;
	do
	{
		e = strchr(fname, '.');
		if (e == 0)
		{
			e = fname + strlen(fname);
		}
		hksi_lua_pushlstring(s, fname, e - fname);
		hks_obj_rawget(s, s->m_apistack.top - 2, s->m_apistack.top - 1, s->m_apistack.top - 1);
		if (s->m_apistack.top - 1 >= s->m_apistack.base && ((s->m_apistack.top - 1)->t & 0xf) == 0)
		{
			s->m_apistack.top -= 1;
			lua_createtable(s, 0, *e == '.' ? 1 : szhint);
			hksi_lua_pushlstring(s, fname, e - fname);
			HksObject* t0 = s->m_apistack.top;
			*t0++ = t0[-2];
			s->m_apistack.top = t0;
			hks_obj_settable(s, t0 - 4, t0 - 2, t0 - 1);
			s->m_apistack.top -= 2;
		}
		else if (s->m_apistack.top - 1 < s->m_apistack.base || (((s->m_apistack.top - 1)->t & 0xf) != 5 && ((s->m_apistack.top - 1)->t & 0xf) != 0xc))
		{
			s->m_apistack.top -= 2;
			return fname;
		}
		HksObject* __restrict tp = s->m_apistack.top;
		fname = e + 1;
		tp[-2] = tp[-1];
		tp[-1] = tp[0];
		s->m_apistack.top -= 1;
	}
	while (*e == '.');
	return 0;
}

}
}   // namespace ns_hkbInternal_luaL_findtable

// @f4 0x141a0fd30  Havok/script/vm/virtualmachine/vm-aux.cpp:568
namespace ns_hkbInternal_luaL_gsub {
extern char* (*imp_strstr)(const char* text, const char* needle);

struct lua_State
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
};

struct StringBuilder
{
    char data[0x200];
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
};

void hkbInternal_luaL_buffinit(lua_State* store, StringBuilder* builder);
void hkbInternal_luaL_addlstring(StringBuilder* builder, const char* text, size_t length);
void hkbInternal_luaL_addstring(StringBuilder* builder, const char* text);
void hkbInternal_luaL_pushresult(StringBuilder* builder);
void* hkbInternal_hks_obj_tolstring(lua_State* store, uint64_t size, uint32_t flags);

void* hkbInternal_luaL_gsub(lua_State* s, const char* ss, const char* p, const char* r)
{
    size_t needleLength = strlen(p);
    const char* found = imp_strstr(ss, p);

    StringBuilder b;
    hkbInternal_luaL_buffinit(s, &b);

    const char* current = ss;
    while (found != 0 && needleLength != 0)
    {
        hkbInternal_luaL_addlstring(&b, current, found - current);
        hkbInternal_luaL_addstring(&b, r);
        current = found + needleLength;
        found = imp_strstr(current, p);
    }
    hkbInternal_luaL_addstring(&b, current);
    hkbInternal_luaL_pushresult(&b);

    uint64_t size = s->unk48 - 0x10;
    if (size < s->unk50)
        return 0;
    return hkbInternal_hks_obj_tolstring(s, size, 0);
}
}   // namespace ns_hkbInternal_luaL_gsub

// @f4 0x141a0fe30  Havok/script/vm/virtualmachine/vm-aux.cpp:856
namespace ns_hkbInternal_luaL_loadbuffer {
namespace hkbInternal
{
    struct lua_State;
    int hksi_luaL_loadbuffer(lua_State* s, const char* buff, size_t sz, const char* name);

    // src: PC_PDB_2019 0x141a0fe30
    int luaL_loadbuffer(lua_State* s, const char* buff, size_t sz, const char* name)
    {
        return hksi_luaL_loadbuffer(s, buff, sz, name);
    }
}
}   // namespace ns_hkbInternal_luaL_loadbuffer

// @f4 0x141a0fe40  Havok/script/vm/virtualmachine/vm-aux.cpp:850
extern void hkbInternal_hksi_hksL_loadbuffer(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hksi_luaL_loadbuffer(int64_t s,uint64_t buff,uint64_t sz,uint64_t name)
{
  hkbInternal_hksi_hksL_loadbuffer((uint64_t)(s), (uint64_t)(*(int64_t *)(s + 0x10) + 0x558), (uint64_t)(buff), (uint64_t)(sz), (uint64_t)(name));
  return;
}

// @f4 0x141a0fe70  Havok/script/vm/virtualmachine/vm-aux.cpp:755
namespace ns_hkbInternal_luaL_loadfile {
struct lua_State;
struct HksGlobal;

struct lua_State
{
    uint8_t pad0[0x10];
    HksGlobal* m10; // +0x10
};

struct HksGlobal
{
    uint8_t pad0[0x558];
    unsigned char m558; // +0x558
};

void hkbInternal_hksL_loadfile(lua_State*, void*, void*);

void hkbInternal_luaL_loadfile(lua_State* s, void* filename)
{
    hkbInternal_hksL_loadfile(s, &s->m10->m558, filename);
}
}   // namespace ns_hkbInternal_luaL_loadfile

// @f4 0x141a0fe90  Havok/script/vm/virtualmachine/vm-aux.cpp:1401
namespace ns_hkbInternal_luaL_loadstring {
void hkbInternal_hksi_luaL_loadstring();

void hkbInternal_luaL_loadstring(void)
{
    hkbInternal_hksi_luaL_loadstring();
    return;
}
}   // namespace ns_hkbInternal_luaL_loadstring

// @f4 0x141a0fea0  Havok/script/vm/virtualmachine/vm-aux.cpp:1395
namespace ns_hkbInternal_hksi_luaL_loadstring {
struct lua_State;
struct HksGlobal;

struct lua_State
{
    uint8_t pad0[0x10];
    HksGlobal* m10; // +0x10
};

struct HksGlobal
{
    uint8_t pad0[0x558];
    unsigned char m558; // +0x558
};

void hkbInternal_hksi_hksL_loadstring(lua_State*, void*, void*);

void hkbInternal_hksi_luaL_loadstring(lua_State* s, void* str)
{
    hkbInternal_hksi_hksL_loadstring(s, &s->m10->m558, str);
}
}   // namespace ns_hkbInternal_hksi_luaL_loadstring

// @f4 0x141a0fec0  Havok/script/vm/virtualmachine/vm-aux.cpp:864
namespace ns_hkbInternal_luaL_newmetatable {
namespace hkbInternal
{
struct lua_State;


struct HksObject
{
    unsigned int typeTag;
    union
    {
        void* ptr;
        float number;
        bool boolean;
    } v;
};

namespace hks
{

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};


struct HksGlobal
{
    char unk000[0x1c8];
    HksObject m_registry;
};
}


struct lua_State
{
    char unk00[0x10];
    hks::HksGlobal* m_global;
    char unk18[0x30];
    hks::ApiStack m_apistack;
    char unk68[0xe8 - 0x68];
};

void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 len);
void hksi_lua_setfield(lua_State* s, int index, const char* k);
HksObject hks_obj_getfield(lua_State* s, HksObject t, HksObject k);
void lua_createtable(lua_State* s, int narr, int nrec);

int luaL_newmetatable(lua_State* s, const char* tname);
}


int hkbInternal::luaL_newmetatable(lua_State* s, const char* tname)
{

    HksObject registry = s->m_global->m_registry;
    if (!tname)
    {
        hks::ApiStack& a = s->m_apistack;
        HksObject* slot = a.top;
        slot->typeTag = 0;
        a.top = slot + 1;
    }
    else
        hksi_lua_pushlstring(s, tname, strlen(tname));
    HksObject result = hks_obj_getfield(s, registry, s->m_apistack.top[-1]);
    HksObject* top = s->m_apistack.top;
    s->m_apistack.top = top - 1;
    top--;
    *top++ = result;
    s->m_apistack.top = top;


    HksObject* value = s->m_apistack.top - 1;
    if (value < s->m_apistack.base || (value->typeTag & 0xf) != 0)
        return 0;
    s->m_apistack.top = value;

    lua_createtable(s, 0, 0);
    HksObject* newTop = s->m_apistack.top;
    newTop[0] = newTop[-1];
    s->m_apistack.top = newTop + 1;
    hksi_lua_setfield(s, -10000, tname);
    return 1;
}
}   // namespace ns_hkbInternal_luaL_newmetatable

// @f4 0x141a0ffd0  Havok/script/vm/virtualmachine/vm-aux.cpp:886
namespace ns_hkbInternal_luaL_newstate {
// src: PC_PDB_2019 0x141a0ffd0
// hkbInternal::luaL_newstate

namespace hkbInternal {

class lua_State;

class HksStateSettings
{
public:
    unsigned char m_state[0x88];
};

extern "C" void hkbInternal_HksStateSettings_ctor(HksStateSettings* self);
extern "C" lua_State* hkbInternal_hks_newstate(const HksStateSettings& settings);

lua_State* luaL_newstate();

lua_State* luaL_newstate()
{
    HksStateSettings settings;
    hkbInternal_HksStateSettings_ctor(&settings);
    return hkbInternal_hks_newstate(settings);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_luaL_newstate

// @f4 0x141a10000  Havok/script/vm/virtualmachine/vm-aux.cpp:927
namespace ns_hkbInternal_luaL_optinteger {
namespace hkbInternal {
    struct lua_State;
}

namespace hkbInternal {
    int luaL_optinteger(hkbInternal::lua_State*, int, int);
}

namespace hkbInternal {
    // src: PC_PDB_2019 0x141a51ee0
    int hksi_lua_isnone(hkbInternal::lua_State*, int);

    // src: PC_PDB_2019 0x141a51e00
    int hksi_lua_isnil(hkbInternal::lua_State*, int);

    // src: PC_PDB_2019 0x141a0f620
    int luaL_checkinteger(hkbInternal::lua_State*, int);
}

// src: PC_PDB_2019 0x141a10000 (function name)
// src: PDB 1.10.155 (parameter names)
int hkbInternal::luaL_optinteger(hkbInternal::lua_State* s, int narg, int d)
{
    int value;

    value = hkbInternal::hksi_lua_isnone(s, narg);
    if (value == 0)
    {
        value = hkbInternal::hksi_lua_isnil(s, narg);
        if (value == 0)
        {
            value = hkbInternal::luaL_checkinteger(s, narg);
            return value;
        }
    }
    return d;
}
}   // namespace ns_hkbInternal_luaL_optinteger

// @f4 0x141a10060  Havok/script/vm/virtualmachine/vm-aux.cpp:955
namespace ns_hkbInternal_luaL_optlstring {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_luaL_optlstring(lua_State* s, int narg, const char* d, size_t* len);

    // src: PC_PDB_2019 0x141a10060
    const char* luaL_optlstring(lua_State* s, int narg, const char* d, size_t* l)
    {
        return hksi_luaL_optlstring(s, narg, d, l);
    }
}
}   // namespace ns_hkbInternal_luaL_optlstring

// @f4 0x141a10070  Havok/script/vm/virtualmachine/vm-aux.cpp:939
namespace ns_hkbInternal_hksi_luaL_optlstring {
namespace hkbInternal
{
struct lua_State;
int hksi_lua_isnone(lua_State* s, int idx);
int hksi_lua_isnil(lua_State* s, int idx);
const char* hksi_luaL_checklstring(lua_State* s, int narg, unsigned __int64* l);

// src: PC_PDB_2019 0x141a10070
const char* hksi_luaL_optlstring(lua_State* s, int narg, const char* d, unsigned __int64* l)
{
    if (hksi_lua_isnone(s, narg) || hksi_lua_isnil(s, narg))
    {
        if (l && d)
            *l = strlen(d);
        return d;
    }
    return hksi_luaL_checklstring(s, narg, l);
}
}
}   // namespace ns_hkbInternal_hksi_luaL_optlstring

// @f4 0x141a100f0  Havok/script/vm/virtualmachine/vm-aux.cpp:963
namespace ns_hkbInternal_luaL_optnumber {
namespace hkbInternal {
    struct lua_State;
}

namespace hkbInternal {
    float luaL_optnumber(hkbInternal::lua_State*, int, float);
}

namespace hkbInternal {
    // src: PC_PDB_2019 0x141a51ee0
    int hksi_lua_isnone(hkbInternal::lua_State*, int);

    // src: PC_PDB_2019 0x141a51e00
    int hksi_lua_isnil(hkbInternal::lua_State*, int);

    // src: PC_PDB_2019 0x141a0f6e0
    float luaL_checknumber(hkbInternal::lua_State*, int);
}

// src: PC_PDB_2019 0x141a100f0 (function name)
// src: PDB 1.10.155 (parameter names)
float hkbInternal::luaL_optnumber(hkbInternal::lua_State* s, int narg, float d)
{
    int value;
    float amount;

    value = hkbInternal::hksi_lua_isnone(s, narg);
    if (value == 0)
    {
        value = hkbInternal::hksi_lua_isnil(s, narg);
        if (value == 0)
        {
            amount = hkbInternal::luaL_checknumber(s, narg);
            return amount;
        }
    }
    return d;
}
}   // namespace ns_hkbInternal_luaL_optnumber

// @f4 0x141a10150  Havok/script/vm/virtualmachine/vm-aux.cpp:989
void hkbInternal_hksi_luaL_prepbuffer();

void hkbInternal_luaL_prepbuffer(void)
{
    hkbInternal_hksi_luaL_prepbuffer();
    return;
}

// @f4 0x141a10160  Havok/script/vm/virtualmachine/vm-aux.cpp:975
namespace ns_hkbInternal_hksi_luaL_prepbuffer {
struct luaL_Buffer;

struct luaL_Buffer
{
    void* p; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

void hkbInternal_hksi_bufferToStack(luaL_Buffer*);

void* hkbInternal_hksi_luaL_prepbuffer(luaL_Buffer* b)
{
    if (b->p != &b->m18)
    {
        hkbInternal_hksi_bufferToStack(b);
    }
    return &b->m18;
}
}   // namespace ns_hkbInternal_hksi_luaL_prepbuffer

// @f4 0x141a10190  Havok/script/vm/virtualmachine/vm-aux.cpp:276
namespace ns_hkbInternal_luaL_pushresult {
void hkbInternal_hksi_luaL_pushresult();

void hkbInternal_luaL_pushresult(void)
{
    hkbInternal_hksi_luaL_pushresult();
    return;
}
}   // namespace ns_hkbInternal_luaL_pushresult

// @f4 0x141a101a0  Havok/script/vm/virtualmachine/vm-aux.cpp:267
namespace ns_hkbInternal_hksi_luaL_pushresult {
struct luaL_Buffer;

struct luaL_Buffer
{
    uint8_t pad0[0x8];
    int lvl; // +0x8
    uint8_t padc[0x4];
    void* L; // +0x10
};

void hkbInternal_hksi_lua_concat(void*, int);
void hkbInternal_hksi_bufferToStack(void*);

void hkbInternal_hksi_luaL_pushresult(luaL_Buffer* b)
{
    hkbInternal_hksi_bufferToStack(b);
    hkbInternal_hksi_lua_concat(b->L, b->lvl);
}
}   // namespace ns_hkbInternal_hksi_luaL_pushresult

// @f4 0x141a101d0  Havok/script/vm/virtualmachine/vm-aux.cpp:1094
namespace ns_hkbInternal_luaL_ref {
namespace hkbInternal
{
    struct lua_State;
    int hksi_luaL_ref(lua_State* s, int t);

    // src: PC_PDB_2019 0x141a101d0
    int luaL_ref(lua_State* s, int t)
    {
        return hksi_luaL_ref(s, t);
    }
}
}   // namespace ns_hkbInternal_luaL_ref

// @f4 0x141a101e0  Havok/script/vm/virtualmachine/vm-aux.cpp:1034
namespace ns_hkbInternal_hksi_luaL_ref {
// Havok Script (hks) auxiliary library: luaL_ref, as Lua 5.1's lauxlib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        union
        {
            void* v;
        };
    };

    struct HksGlobal
    {
        uint8_t pad0000[0x1c8];
        HksObject m_registry;   // 0x1c8
    };

    struct HksClosure
    {
        uint8_t pad0000[0x18];
        void* m_env;            // 0x18
        uint8_t pad0020[0x10];
        HksObject m_upvals[1];  // 0x30
    };

    struct lua_State
    {
        uint8_t pad0000[0x10];
        HksGlobal* m_global;    // 0x10
        uint8_t pad0018[0x30];
        HksObject* m_top;       // 0x48
        HksObject* m_base;      // 0x50
        uint8_t pad0058[0x18];
        HksObject m_globals;    // 0x70
        HksObject m_env;        // 0x80
    };

    enum
    {
        LUA_TNIL = 0,
        LUA_TLIGHTUSERDATA = 2,
        LUA_TTABLE = 5,
        LUA_REGISTRYINDEX = -10000,
        LUA_ENVIRONINDEX = -10001,
        LUA_GLOBALSINDEX = -10002,
        LUA_REFNIL = -1,
        FREELIST_REF = 2
    };

    HksObject hks_obj_rawget_array(lua_State* L, const HksObject* t, int n);
    int hks_obj_markUsedForReffing(lua_State* L, const HksObject* t);
    size_t hksi_lua_rawlength(lua_State* L, int idx);
    void* hksi_lua_rawget_array_lud(lua_State* L, int idx, int n);
    void hksi_lua_rawset_array_lud(lua_State* L, int idx, int n, void* p);
    void hksi_lua_rawset_array(lua_State* L, int idx, int n);

    __forceinline HksObject* hks_index2adr(lua_State* L, int idx)
    {
        if (idx > LUA_REGISTRYINDEX)
        {
            if (idx > 0)
                return (L->m_base - 1) + idx;
            return L->m_top + idx;
        }
        if (idx == LUA_REGISTRYINDEX)
            return &L->m_global->m_registry;
        if (idx == LUA_GLOBALSINDEX)
            return &L->m_globals;
        if (idx == LUA_ENVIRONINDEX)
        {
            void* env = ((HksClosure*)L->m_base[-1].v)->m_env;
            L->m_env.t = LUA_TTABLE;
            L->m_env.v = env;
            return &L->m_env;
        }
        return &((HksClosure*)L->m_base[-1].v)->m_upvals[LUA_GLOBALSINDEX - 1 - idx];
    }

    __forceinline int hks_obj_type(HksObject o) { return o.t & 0xf; }
    __forceinline uint32_t hks_obj_lightuserdata(HksObject o) { return (uint32_t)(uintptr_t)o.v; }

    __forceinline unsigned hks_refvalue(lua_State* L, const HksObject* table, HksObject freelist)
    {
        if (hks_obj_type(freelist) == LUA_TLIGHTUSERDATA)
            return hks_obj_lightuserdata(freelist);
        return hks_obj_markUsedForReffing(L, table);
    }

    // src: PC_PDB_2019 0x141a101e0
    int hksi_luaL_ref(lua_State* s, int t)
    {
        HksObject* o = s->m_top - 1;
        if (o >= s->m_base && (o->t & 0xf) == LUA_TNIL)
        {
            s->m_top = o;   // remove from stack
            return LUA_REFNIL;   // 'nil' has a unique fixed reference
        }
        const HksObject* table = hks_index2adr(s, t);
        int ref = hks_refvalue(s, table, hks_obj_rawget_array(s, table, FREELIST_REF));
        if (ref == 0)   // no free elements
            ref = (int)hksi_lua_rawlength(s, t);   // create new reference
        else
        {
            if (t > LUA_REGISTRYINDEX && t <= 0)
                t = (int)(s->m_top - s->m_base) + t + 1;
            void* next = hksi_lua_rawget_array_lud(s, t, ref + 1);
            hksi_lua_rawset_array_lud(s, t, FREELIST_REF, next);   // (t)[FREELIST_REF] = t[ref]
        }
        hksi_lua_rawset_array(s, t, ref + 1);
        return ref + 1;
    }
}
}   // namespace ns_hkbInternal_hksi_luaL_ref

// @f4 0x141a10360  Havok/script/vm/virtualmachine/vm-aux.cpp:1193
namespace ns_hkbInternal_luaI_openlib {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {

struct lua_State;
struct luaL_Reg;

void hkbInternal_hksI_openlib(lua_State* state, const char* libraryName, const luaL_Reg* library, int nup, int upvalueCount);

void luaI_openlib(lua_State* s, const char* libname, const luaL_Reg* l, int nup)
{
    int upvalueCount = 0;
    hkbInternal_hksI_openlib(s, libname, l, nup, upvalueCount);
}

}
}   // namespace ns_hkbInternal_luaI_openlib

// @f4 0x141a10380  Havok/script/vm/virtualmachine/vm-aux.cpp:1198
// src: PC_PDB_2019 0x141a10380

void hkbInternal_hksI_openlib(void* L, const char* libname, const void* funcs, int unknown4, int unknown5);

void luaL_register(void* L, const char* libname, const void* funcs)
{
    hkbInternal_hksI_openlib(L, libname, funcs, 0, 0);
}

// @f4 0x141a103b0  Havok/script/vm/virtualmachine/vm-aux.cpp:1208
namespace ns_hkbInternal_hksi_luaL_typename {
extern void hkbInternal_hksi_lua_typename(uint64_t, uint64_t);
extern uint64_t hkbInternal_hksi_lua_type(void);

void hkbInternal_hksi_luaL_typename(uint64_t s)
{
  uint32_t type;

  type = (uint32_t)hkbInternal_hksi_lua_type();
  hkbInternal_hksi_lua_typename((uint64_t)(s), (uint64_t)(type));
  return;
}
}   // namespace ns_hkbInternal_hksi_luaL_typename

// @f4 0x141a103e0  Havok/script/vm/virtualmachine/vm-aux.cpp:1233
void hkbInternal_hksi_luaL_typerror();

void hkbInternal_luaL_typerror(void)
{
    hkbInternal_hksi_luaL_typerror();
    return;
}

// @f4 0x141a103f0  Havok/script/vm/virtualmachine/vm-aux.cpp:1223
namespace ns_hkbInternal_hksi_luaL_typerror {
extern uint64_t hkbInternal_hksi_lua_pushfstring(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hksi_luaL_argerror(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbInternal_hksi_luaL_typename(void);

void hkbInternal_hksi_luaL_typerror(uint64_t s,uint32_t narg,uint64_t tname)
{
  uint64_t value1;

  value1 = hkbInternal_hksi_luaL_typename();
  value1 = hkbInternal_hksi_lua_pushfstring((uint64_t)(s), (uint64_t)("%s expected, got %s"), (uint64_t)(tname), (uint64_t)(value1));
  hkbInternal_hksi_luaL_argerror((uint64_t)(s), (uint64_t)(narg), (uint64_t)(value1));
  return;
}
}   // namespace ns_hkbInternal_hksi_luaL_typerror

// @f4 0x141a10450  Havok/script/vm/virtualmachine/vm-aux.cpp:1126
namespace ns_hkbInternal_luaL_unref {
namespace hkbInternal
{
    struct lua_State;
    void hksi_luaL_unref(lua_State* s, int t, int ref);

    // src: PC_PDB_2019 0x141a10450
    void luaL_unref(lua_State* s, int t, int ref)
    {
        hksi_luaL_unref(s, t, ref);
    }
}
}   // namespace ns_hkbInternal_luaL_unref

// @f4 0x141a10460  Havok/script/vm/virtualmachine/vm-aux.cpp:1102
namespace ns_hkbInternal_hksi_luaL_unref {
struct lua_State
{
    uint8_t unk00[0x48];
    uint64_t end;
    uint64_t begin;
};

void* hkbInternal_hksi_lua_rawget_array_lud(lua_State* container, int index, int mode);
void hkbInternal_hksi_lua_rawset_array_lud(lua_State* container, int index, int mode, int64_t value);

void hkbInternal_hksi_luaL_unref(lua_State* s, int t, int ref)
{
    if (ref < 0)
        return;

    int slot = t;
    if ((uint32_t)(t + 9999) <= 9999)
    {
        slot = t + 1;
        slot += (int)((int64_t)(s->end - s->begin) >> 4);
    }

    void* element = hkbInternal_hksi_lua_rawget_array_lud(s, slot, 2);
    hkbInternal_hksi_lua_rawset_array_lud(s, slot, ref, (int64_t)element);
    hkbInternal_hksi_lua_rawset_array_lud(s, slot, 2, (int64_t)(ref - 1));
}
}   // namespace ns_hkbInternal_hksi_luaL_unref

// @f4 0x141a104f0  Havok/script/vm/virtualmachine/vm-aux.cpp:1260
namespace ns_hkbInternal_luaL_where {
namespace hkbInternal
{
    struct lua_State;
    void hksi_luaL_where(lua_State* s, int lvl);

    // src: PC_PDB_2019 0x141a104f0
    void luaL_where(lua_State* s, int lvl)
    {
        hksi_luaL_where(s, lvl);
    }
}
}   // namespace ns_hkbInternal_luaL_where

// @f4 0x141a10500  Havok/script/vm/virtualmachine/vm-aux.cpp:1241
namespace ns_hkbInternal_hksi_luaL_where {
namespace hkbInternal {

struct lua_State;

struct lua_Debug {
    int event;
    const char* name;
    const char* namewhat;
    const char* what;
    const char* source;
    int currentline;
    int nups;
    int nparams;
    int flags;
    int linedefined;
    int lastlinedefined;
    char short_src[512];
    int i_ci;
    int tailcalls;
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);
const char* hksi_lua_pushfstring(lua_State* s, const char* fmt, ...);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

// src: PC_PDB_2019 0x141a10500
void hksi_luaL_where(lua_State* s, int lvl)
{
    lua_Debug ar;
    if (hksi_lua_getstack(s, lvl, &ar)) {
        hksi_lua_getinfo(s, "Sl", &ar);
        if (ar.currentline > 0) {
            hksi_lua_pushfstring(s, "%s:%d: ", ar.short_src, ar.currentline);
            return;
        }
    }
    hksi_lua_pushlstring(s, "", 0);
}

}
}   // namespace ns_hkbInternal_hksi_luaL_where

// @f4 0x141a10580  Havok/script/vm/virtualmachine/vm-aux.cpp:1330
void hkbInternal_hksi_hks_traceback();

void hkbInternal_hks_traceback(void)
{
    hkbInternal_hksi_hks_traceback();
    return;
}

// @f4 0x141a10590  Havok/script/vm/virtualmachine/vm-aux.cpp:1267
namespace ns_hkbInternal_hksi_hks_traceback {
// src: PC_PDB_2019 0x141a10590
namespace hkbInternal {
struct lua_State;

struct HksObject {
  long long type;
  long long value;
};

namespace hks {
struct HksGlobal;
struct CallSite;
struct UpValue;
struct InternString;

struct CallStack {
  void* base;
  void* top;
  void* last;
  void* current;
  void* extra;
  void* reserved;
  void growApiStack(lua_State* state, int count);
};

struct ApiStack {
  HksObject* top;
  HksObject* bottom;
  HksObject* last;
  void* reserved;
};
}  // namespace hks

struct lua_Debug {
  int event;
  const char* name;
  const char* namewhat;
  const char* what;
  const char* source;
  int currentline;
  int nups;
  int nparams;
  int isvararg;
  int linedefined;
  int lastlinedefined;
  char short_src[512];
  int i_ci;
};

struct lua_State {
  char header[16];
  hks::HksGlobal* m_global;
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
  hks::UpValue* pending;
  HksObject globals;
  HksObject m_cEnv;
  hks::CallSite* m_callsites;
  int m_numberOfCCalls;
  void* m_context;
  hks::InternString* m_name;
  lua_State* m_next;
  lua_State* m_nextStateStack;
  int m_status;
  int m_error;
};

void hksi_lua_pushlstring(lua_State* state, const char* str, unsigned long long len);
int hksi_lua_getstack(lua_State* state, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* state, const char* what, lua_Debug* ar);
const char* hksi_lua_pushfstring(lua_State* state, const char* fmt, ...);
void hksi_lua_concat(lua_State* state, int count);

void hksi_hks_traceback(lua_State* targetstate, lua_State* tracedstate, int startlvl, int maxlevels) {
  lua_Debug ar;
  int status = tracedstate->m_status;
  int code = status > 0 ? (status > 2 ? (status != 3 ? (status == 4 ? tracedstate->m_error : 0) : -2) : 0) : 0;
  if (startlvl < 0 || (code != -2 && code != 0 && code != -100)) {
    hksi_lua_pushlstring(targetstate, "stack traceback:\n", 0x11);
    return;
  }
  int base = (int)(targetstate->m_apistack.top - targetstate->m_apistack.bottom);
  if (targetstate->m_apistack.top + 4 > targetstate->m_apistack.last)
    targetstate->m_callStack.growApiStack(targetstate, 4);
  hksi_lua_pushlstring(targetstate, "stack traceback:", 16);
  for (int level = startlvl; level < maxlevels; level++) {
    if (!hksi_lua_getstack(tracedstate, level, &ar))
      break;
    if (!hksi_lua_getinfo(tracedstate, "nSl", &ar))
      break;
    hksi_lua_pushfstring(targetstate, "\n\t%s:", ar.short_src);
    if (ar.currentline > 0)
      hksi_lua_pushfstring(targetstate, "%d:", ar.currentline);
    if (ar.name && *ar.name)
      hksi_lua_pushfstring(targetstate, " in function '%s'", ar.name);
    else {
      switch (*ar.what) {
        case 'C':
        case 't':
          hksi_lua_pushlstring(targetstate, " ?", 2);
          break;
        case 'm':
          hksi_lua_pushlstring(targetstate, " in main chunk", 14);
          break;
        default:
          hksi_lua_pushfstring(targetstate, " in function <%s:%d>", ar.short_src, ar.linedefined);
          break;
      }
    }
    hksi_lua_concat(targetstate, (int)(targetstate->m_apistack.top - targetstate->m_apistack.bottom) - base);
  }
}
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_hks_traceback

// @f4 0x141a10790  Havok/script/vm/virtualmachine/vm-aux.cpp:842
namespace ns_hkbInternal_hksL_loadbuffer {
void hkbInternal_hksi_hksL_loadbuffer();

void hkbInternal_hksL_loadbuffer(void)
{
    hkbInternal_hksi_hksL_loadbuffer();
    return;
}
}   // namespace ns_hkbInternal_hksL_loadbuffer

// @f4 0x141a107a0  Havok/script/vm/virtualmachine/vm-aux.cpp:811
namespace ns_hkbInternal_hksi_hksL_loadbuffer {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_hksL_loadbuffer@hkbInternal@@YAHPEAUlua_State@1@AEBUHksCompilerSettings@1@PEBD_K2@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	struct HksCompilerSettings
	{
		enum BytecodeSharingFormat {};
		enum IntLiteralOptions {};
		int m_emitStructCode;
		const char** m_stripNames;
		int m_emitGlobalMemoization;
		int _m_isHksGlobalMemoTestingMode;
		hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
		hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
		void* m_debugMap;
	};
}
namespace hkbInternal {
	int hksi_hks_load(hkbInternal::lua_State * s, hkbInternal::HksCompilerSettings const & options, char const * (__cdecl*)(hkbInternal::lua_State *,void *,unsigned __int64 *), void * readerData, char const * chunkName);
}
// ref: Lua 5.1.5 lauxlib.c luaL_loadbuffer (MIT), the base of Havok Script
namespace hkbInternal {
const char* bufferReader(lua_State* s, void* ud, unsigned __int64* size);
static void cleanFileName(const char* src, char* dst)
{
    char* start = dst;
    char* slash = dst;
    while (*src != '\0')
    {
        char c = *src++;
        if (c == '\\')
        {
            c = '/';
        }
        if (c == '/' && dst > start && dst[-1] == '/')
        {
            continue;
        }
        if (c == '.' && (dst == start || dst[-1] == '/'))
        {
            char next = *src;
            if (next == '/' || next == '\\' || next == '\0')
            {
                if (next != '\0')
                {
                    ++src;
                }
                continue;
            }
            if (next == '.' && (src[1] == '/' || src[1] == '\\' || src[1] == '\0'))
            {
                if (src[1] != '\0')
                {
                    src += 2;
                }
                else
                {
                    ++src;
                }
                if (slash > start)
                {
                    dst = slash;
                    while (dst > start && dst[-1] != '/')
                    {
                        --dst;
                    }
                    slash = dst;
                }
                continue;
            }
        }
        if (c == '/')
        {
            slash = dst;
        }
        *dst++ = c;
    }
    *dst = '\0';
}
struct LoadBufferData { const char* buff; unsigned __int64 sz; };
int hkbInternal_hksi_hksL_loadbuffer(lua_State* s, const HksCompilerSettings& options, const char* buff, unsigned __int64 sz, const char* name)
{
    LoadBufferData readerData;
    readerData.buff = buff;
    readerData.sz = sz;
    char cleanedFilename[259];
    const char* chunkName = name;
    char* dst = cleanedFilename;
    if (name != buff && strlen(name) < 259)
    {
        if (*name != '=' && *name != '@')
        {
            cleanedFilename[0] = '@';
            dst = cleanedFilename + 1;
        }
        cleanFileName(name, dst);
        chunkName = cleanedFilename;
    }
    return hksi_hks_load(s, options, bufferReader, &readerData, chunkName);
}
}
}   // namespace ns_hkbInternal_hksi_hksL_loadbuffer

// @f4 0x141a10830  Havok/script/vm/virtualmachine/vm-aux.cpp:783
extern uint8_t str_s_10[];
extern void hkbInternal_hkss_stringPrint(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hksL_loadbuffer(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hksL_loadnamedstring(uint64_t s,uint64_t options,uint64_t buff,uint64_t sz, uint64_t chunkName)
{
  uint8_t buffer118 [272];

  hkbInternal_hkss_stringPrint((uint64_t)(buffer118), (uint64_t)(0x104), (uint64_t)(str_s_10), (uint64_t)(chunkName));
  hkbInternal_hksL_loadbuffer((uint64_t)(s), (uint64_t)(options), (uint64_t)(buff), (uint64_t)(sz), (uint64_t)(buffer118));
  return;
}

// @f4 0x141a108c0  Havok/script/vm/virtualmachine/vm-aux.cpp:1379
namespace ns_hkbInternal_hksi_hksL_loadstring {
namespace hkbInternal {
struct lua_State { };
struct HksCompilerSettings { };

extern "C" int hkbInternal_hksi_hksL_loadbuffer(lua_State* s, const HksCompilerSettings& options,
                             const char* str, size_t len, const char* chunkName);

// Reads the string as a byte sequence through a field that starts one byte
// into the wrapper, then loads it with the same name used for the chunk.
// src: PC_PDB_2019 0x141a108c0
int hksi_hksL_loadstring(lua_State* s, const HksCompilerSettings& options,
                         const char* str)
{
    struct Bytes {
        char prefix;
        char data[1];
    };
    const Bytes* bytes = (const Bytes*)(str - 1);
    size_t n = (size_t)-1;
    do { ++n; } while (bytes->data[n] != 0);
    return hkbInternal_hksi_hksL_loadbuffer(s, options, str, n, str);
}
}
}   // namespace ns_hkbInternal_hksi_hksL_loadstring

// @f4 0x141a108f0  Havok/script/vm/virtualmachine/vm-aux.cpp:721
namespace ns_hkbInternal_hksL_loadfile {
// Stand-in types: only the members this function touches.
namespace hkbInternal
{
    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    struct HksFile;
    struct HksCompilerSettings;

    namespace hks
    {
        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
        };
    }

    struct lua_State
    {
        char pad0[0x48];
        hks::ApiStack m_apistack;
    };

    typedef void* (*lua_Alloc)(void* ud, void* ptr, unsigned __int64 osize, unsigned __int64 nsize);
    typedef const char* (*lua_Reader)(lua_State* s, void* data, unsigned __int64* size);

    // Reader state handed to the chunk loader.
    struct FileReaderData
    {
        int offset;
        HksFile* file;
        char buffer[0x800];
    };

    HksFile* hksf_fopen(const char* filename, const char* mode, lua_Alloc allocator, void* allocatorUD);
    int hksf_fclose(HksFile* file, bool freeFile);
    int return_file_error(lua_State* s, const char* filename);
    void cleanFileName(const char* filename, char* cleaned);
    const char* lua_pushfstring(lua_State* s, const char* fmt, ...);
    void lua_remove(lua_State* s, int index);
}

hkbInternal::lua_Alloc hkbInternal_lua_getallocf(hkbInternal::lua_State* s, void** ud);
int hkbInternal_getSourceOffset(hkbInternal::HksFile* file);
const char* hkbInternal_fileReader(hkbInternal::lua_State* s, void* data, unsigned __int64* size);
int hkbInternal_hks_load(hkbInternal::lua_State* s, const hkbInternal::HksCompilerSettings& options, hkbInternal::lua_Reader reader, void* data, const char* chunkname);
extern const char str_rb[];
extern const char str_s_9[];

namespace hkbInternal
{
    // src: PC_PDB_2019 0x141a108f0
    // Opens a script file, loads it as a chunk named "@<cleaned name>" and closes it again.
    int hksL_loadfile(lua_State* s, const HksCompilerSettings& options, const char* filename)
    {
        void* allocatorUD;
        lua_Alloc allocator = hkbInternal_lua_getallocf(s, &allocatorUD);
        HksFile* file = hksf_fopen(filename, str_rb, allocator, allocatorUD);
        if (!file)
            return return_file_error(s, filename);

        char cleanedFilename[0x110];
        cleanFileName(filename, cleanedFilename);
        const char* chunkname = lua_pushfstring(s, str_s_9, cleanedFilename);
        int top = (int)(s->m_apistack.top - s->m_apistack.base);

        FileReaderData fileReaderData;
        fileReaderData.file = file;
        fileReaderData.offset = hkbInternal_getSourceOffset(file);
        int result = hkbInternal_hks_load(s, options, hkbInternal_fileReader, &fileReaderData, chunkname);
        lua_remove(s, top);
        hksf_fclose(file, true);
        return result;
    }
}
}   // namespace ns_hkbInternal_hksL_loadfile

// @f4 0x141a109f0  Havok/script/vm/virtualmachine/vm-aux.cpp:438
namespace ns_hkbInternal_hksL_checktable {
void hkbInternal_hksi_hksL_checktable();

void hkbInternal_hksL_checktable(void)
{
    hkbInternal_hksi_hksL_checktable();
    return;
}
}   // namespace ns_hkbInternal_hksL_checktable

// @f4 0x141a10a00  Havok/script/vm/virtualmachine/vm-aux.cpp:421
void hkbInternal_hksi_luaL_typerror(void*, int, const char*);
int hkbInternal_hksi_lua_type(void*, int);

void hkbInternal_hksi_hksL_checktable(void* apArg1, int apArg2)
{
    if (hkbInternal_hksi_lua_type(apArg1, apArg2) != 5)
    {
        if (hkbInternal_hksi_lua_type(apArg1, apArg2) != 0xc)
        {
            hkbInternal_hksi_luaL_typerror(apArg1, apArg2, "table/struct");
        }
    }
}

// @f4 0x141a10a50  Havok/script/vm/virtualmachine/vm-aux.cpp:1460
namespace ns_hkbInternal_hksL_totable {
// Havok Script (hks) auxiliary library: hksL_totable, replaces the table (or struct) on top of the stack
// by a plain-table copy of it, keeping its metatable.
namespace hkbInternal
{
    struct lua_State;

    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* L, int extra);
        };

        struct HashPart
        {
            uint8_t pad0000[0x1c];
            unsigned int m_hashMask;   // 0x1c
            uint8_t pad0020[0x10];
            int m_arraySize;           // 0x30
        };

        struct TableHeader
        {
            uint8_t pad0000[0x18];
            int* m_size;          // 0x18
            void* m_sentinel;     // 0x20
            HashPart* m_extra;    // 0x28
        };
    }

    struct lua_State
    {
        uint8_t pad0000[0x18];
        hks::CallStack m_callStack;   // 0x18
        uint8_t pad0019[0x2f];
        HksObject* m_top;             // 0x48
        HksObject* m_base;            // 0x50
        HksObject* m_stackEnd;        // 0x58
    };

    enum
    {
        LUA_TNIL = 0,
        HKS_TTABLE_OR_STRUCT = 12
    };

    void luaL_checktype(lua_State* L, int narg, int t);   // luaL_checktype
    void lua_createtable(lua_State* L, int narr, int nrec);
    int hksi_lua_next(lua_State* L, int idx);
    void hksi_lua_rawset(lua_State* L, int idx);
    int hksi_lua_getmetatable(lua_State* L, int idx);
    int hksi_lua_setmetatable(lua_State* L, int idx);

    __forceinline int hksi_lua_gettop(lua_State* L)
    {
        return (int)(L->m_top - L->m_base);
    }

    __forceinline void hksi_lua_pushvalue(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        *top = top[idx];
        L->m_top = top + 1;
    }

    __forceinline void hksi_lua_pushnil(lua_State* L)
    {
        HksObject* top = L->m_top;
        top++->t = LUA_TNIL;
        L->m_top = top;
    }

    __forceinline void hksi_lua_remove(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        if (idx > 0)
            idx = idx - (int)(top - L->m_base) - 1;   // as an index from the top
        ptrdiff_t n = idx;
        if (idx < 0)
        {
            HksObject* p = top + n;
            __movsq((unsigned __int64*)p, (unsigned __int64*)(p + 1), ((size_t)(-n) << 4) >> 3);
        }
        L->m_top = top - 1;
    }

    // src: PC_PDB_2019 0x141a10a50
    void hksL_totable(lua_State* s)
    {
        if (s->m_top + 5 > s->m_stackEnd)
            s->m_callStack.growApiStack(s, 5);
        luaL_checktype(s, -1, HKS_TTABLE_OR_STRUCT);
        int t = hksi_lua_gettop(s);
        const hks::TableHeader* h = (const hks::TableHeader*)s->m_top[-1].v;
        int narr = 0;
        int nrec = *h->m_size;
        if (h->m_sentinel != 0)
            --nrec;
        if (const hks::HashPart* extra = h->m_extra)
        {
            nrec += ((extra->m_hashMask + 1) >> 1) - 1;
            narr = extra->m_arraySize;
        }
        lua_createtable(s, narr, nrec);
        int copy = hksi_lua_gettop(s);
        hksi_lua_pushnil(s);
        while (hksi_lua_next(s, t))
        {
            hksi_lua_pushvalue(s, -2);
            hksi_lua_pushvalue(s, -2);
            hksi_lua_rawset(s, copy);
            s->m_top -= 1;
        }
        if (hksi_lua_getmetatable(s, t))
            hksi_lua_setmetatable(s, copy);
        hksi_lua_remove(s, t);
    }
}
}   // namespace ns_hkbInternal_hksL_totable

// @f4 0x141a10be0  Havok/script/vm/virtualmachine/vm-aux.cpp:1203
namespace ns_hkbInternal_hksL_register {
void hkbInternal_hksI_openlib(void* apState, const char* apLibName, const void* apRegs, int aiFlag, int aiIsHksFunc);

// src: PC_PDB_2019 0x141a10be0
void hkbInternal_hksL_register(void* s, const char* libname, const void* l, int isHksFunc)
{
    hkbInternal_hksI_openlib(s, libname, l, 0, isHksFunc);
}
}   // namespace ns_hkbInternal_hksL_register

// @f4 0x141a10c00  Havok/script/vm/virtualmachine/vm-aux.cpp:1409
namespace ns_hkbInternal_hksL_tostring {
extern const char str_false[];
extern const char str_true[];
extern const char str_none[];
extern const unsigned char str_nil[3];
extern const char str_0x_8_8x_8_8x[];
extern const char str_s_p[];

namespace hkbInternal
{
    struct HksObject;
    struct lua_State;
    struct lua_Debug;

    namespace hks
    {
        struct HksGlobal;
        struct UpValue;
        struct CallSite;
        struct InternString;

        struct CallStack
        {
            unsigned __int64 unknown_00;
            unsigned __int64 unknown_08;
            unsigned __int64 unknown_10;
            unsigned __int64 unknown_18;
            unsigned __int64 unknown_20;
            unsigned __int64 unknown_28;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        struct DebugHook
        {
            void (*m_callback)(lua_State*, lua_Debug*);
            int m_mask;
            int m_count;
            int m_counter;
            bool m_inuse;
            const void* m_prevPC;
        };
    }

    union HksValue
    {
        void* ptr;
        float number;
        unsigned int native;
        int boolean;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State
    {
        unsigned __int64 unknown_00;
        unsigned __int64 unknown_08;
        hks::HksGlobal* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
        hks::UpValue* pending;
        HksObject globals;
        HksObject m_cEnv;
        hks::CallSite* m_callsites;
        int m_numberOfCCalls;
        int unknown_9c;
        void* m_context;
        hks::InternString* m_name;
        lua_State* m_next;
        lua_State* m_nextStateStack;
        int m_status;
        int m_error;
        hks::DebugHook m_debugHook;
    };

    void hksL_tostring(lua_State* s, int index);
    int hksi_lua_type(lua_State* s, int index);
    HksObject hks_obj_newlstringhashed(lua_State* s, const char* text, unsigned __int64 length, unsigned int hash);
    void hksi_lua_pushlstring(lua_State* s, const char* text, unsigned __int64 length);
    void hksi_lua_pushvalue(lua_State* s, int index);
    int hksi_lua_toboolean(lua_State* s, int index);
    const void* hksi_lua_topointer(lua_State* s, int index);
    const char* hks_obj_tolstring(lua_State* s, HksObject* value, unsigned __int64* length);
    const char* lua_typename(lua_State* s, int type);
    const char* lua_pushfstring(lua_State* s, const char* format, ...);

    __forceinline void push_lstring_hashed(lua_State* s, const char* str, unsigned __int64 len, unsigned int hash)
    {
        HksObject val = hks_obj_newlstringhashed(s, str, len, hash);
        HksObject* top = s->m_apistack.top;
        *top = val;
        s->m_apistack.top = top + 1;
    }
}

void hkbInternal::hksL_tostring(hkbInternal::lua_State* s, int index) // src: PC_PDB_2019 0x141a10c00
{
    using namespace hkbInternal;
    int type = hksi_lua_type(s, index);
    switch (type)
    {
    case -1:
        push_lstring_hashed(s, str_none, 4, 0x8D0E7465u);
        return;
    case 0:
    {
        const unsigned char* k = str_nil;
        unsigned int len = 3;
        unsigned int a = 0x6B6F7268u;
        unsigned int b = 0x6B6F7268u;
        unsigned int c = 0x6B6F7268u;
        switch (len)
        {
        case 3: a += static_cast<unsigned int>(k[2]) << 8;
        case 2: a += static_cast<unsigned int>(k[1]) << 16;
        case 1: a += static_cast<unsigned int>(k[0]) << 24;
        }
        c ^= b; c -= _rotl(b, 14);
        a ^= c; a -= _rotl(c, 11);
        b ^= a; b -= _rotr(a, 7);
        c ^= b; c -= _rotl(b, 16);
        a ^= c; a -= _rotl(c, 4);
        b ^= a; b -= _rotl(a, 14);
        c ^= b; c -= _rotr(b, 8);
        push_lstring_hashed(s, reinterpret_cast<const char*>(str_nil), 3, c);
        return;
    }
    case 1:
    {
        unsigned __int64 length;
        const char* text = hksi_lua_toboolean(s, index) ? str_true : str_false;
        if (text == nullptr)
        {
            HksObject* top = s->m_apistack.top;
            top->t = 0;
            s->m_apistack.top = top + 1;
            return;
        }
        length = strlen(text);
        hksi_lua_pushlstring(s, text, length);
        return;
    }
    case 3:
        hksi_lua_pushvalue(s, index);
        {
            HksObject* top = s->m_apistack.top - 1;
            if (top >= s->m_apistack.base)
            {
                hks_obj_tolstring(s, top, nullptr);
            }
        }
        return;
    case 4:
        hksi_lua_pushvalue(s, index);
        return;
    case 11:
        lua_pushfstring(s, str_0x_8_8x_8_8x, 0, 0);
        return;
    default:
    {
        const void* value = hksi_lua_topointer(s, index);
        const char* typeName = lua_typename(s, type);
        lua_pushfstring(s, str_s_p, typeName, value);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        return;
    }
    }
}
}   // namespace ns_hkbInternal_hksL_tostring

// @f4 0x141a10e60  Havok/script/vm/debugger/Breakpoint.cpp:227
namespace ns_hkbInternal_hks_Breakpoint_Create {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?Create@Breakpoint@hks@hkbInternal@@SAPEAV123@PEAVDebugger@23@PEBDH@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	class Breakpoint;
}}
namespace hkbInternal { namespace hks {
	class BreakpointList;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class Debugger;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal { namespace hks {
	class Breakpoint
	{
	public:
		enum bpStates {};
		enum expressionTypes {};
		static hkbInternal::hks::Breakpoint * Create(hkbInternal::hks::Debugger * parent, char const * file, int line);
		char m_file[512];
		char m_expression[512];
		hkbInternal::hks::Breakpoint* m_next;
		hkbInternal::hks::Breakpoint* m_nextInChain;
		hkbInternal::lua_State* m_coroutine;
		int m_targetHitCount;
		int m_hitCount;
		int m_line;
		int m_refCount;
		hkbInternal::hks::Breakpoint::bpStates m_bpState;
		hkbInternal::hks::Breakpoint::expressionTypes m_hitCountExpression;
	};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal { namespace hks {
	class BreakpointList
	{
	public:
		hkbInternal::hks::Breakpoint* m_list[128];
		hkbInternal::hks::Debugger* m_parent;
		hkbInternal::hks::Breakpoint* m_first;
	};
}}
namespace hkbInternal { namespace hks {
	class Debugger
	{
	public:
		enum RunMode {};
		virtual ~Debugger();
		void * Allocate(void * ptr, unsigned __int64 oSize, unsigned __int64 nSize);
		const hkbInternal::hksInstruction* m_entryPC;
		hkbInternal::hks::Debugger::RunMode m_runMode;
		int m_targetCallstackLevel;
		hkbInternal::lua_State* m_targetState;
		int m_stackLevelLineNumTracking[64];
		void* m_allocatorFunction;
		void* m_allocatorUserData;
		unsigned __int64 m_allocated;
		hkbInternal::hks::BreakpointList m_breakpoints;
		hkbInternal::hks::DebugInstance* m_head;
		hkbInternal::lua_State* m_profilerState;
		unsigned __int64 m_lastTime;
		int m_ToggleProfile;
	};
}}
namespace hkbInternal {
	void hkss_stringCopy(char * destination, unsigned __int64 destinationSize, char const * source);
}
namespace hkbInternal { namespace hks {
Breakpoint* Breakpoint::Create(Debugger* parent, const char* file, int line)
{
    Breakpoint* bp = (Breakpoint*)parent->Allocate(0, 0, sizeof(Breakpoint));
    hkss_stringCopy(bp->m_file, 512, file);
    bp->m_expression[0] = 0;
    bp->m_next = 0;
    bp->m_nextInChain = 0;
    bp->m_coroutine = 0;
    bp->m_targetHitCount = 0;
    bp->m_hitCount = 0;
    bp->m_line = line;
    bp->m_refCount = 0;
    bp->m_bpState = (bpStates)0;
    bp->m_hitCountExpression = (expressionTypes)2;
    return bp;
}
}}
}   // namespace ns_hkbInternal_hks_Breakpoint_Create

// @f4 0x141a10ef0  Havok/script/vm/debugger/Breakpoint.cpp:234
void hkbInternal_hks_Debugger_Allocate(void*, void*, int, int);

void hkbInternal_hks_Breakpoint_Destroy(void* apArg1, void* apArg2)
{
    hkbInternal_hks_Debugger_Allocate(apArg2, apArg1, 0x430, 0);
}

// @f4 0x141a10f80  Havok/script/vm/debugger/Breakpoint.cpp:162
namespace ns_hkbInternal_hks_Breakpoint_containedInMethod {
extern uint64_t hkbInternal_hks_Breakpoint_SameFileAs(uint64_t, uint64_t);

uint64_t hkbInternal_hks_Breakpoint_containedInMethod(int64_t self,int64_t method)
{
  int value1;
  int64_t value2;
  char sameFileAs;
  int *value4;
  uint32_t index;

  value2 = *(int64_t *)(method + 0x48);
  value1 = *(int *)(self + 0x420);
  if (value2 != 0) {
    sameFileAs = (char)hkbInternal_hks_Breakpoint_SameFileAs((uint64_t)(self), (uint64_t)(*(int64_t *)(value2 + 0x28) + 0x14));
    if (sameFileAs != '\0') {
      index = 0;
      if (*(uint32_t *)(value2 + 8) != 0) {
        value4 = *(int **)(value2 + 0x10);
        do {
          if (*value4 == value1) {
            return 1;
          }
          index = index + 1;
          value4 = value4 + 1;
        } while (index < *(uint32_t *)(value2 + 8));
      }
    }
  }
  return 0;
}
}   // namespace ns_hkbInternal_hks_Breakpoint_containedInMethod

// @f4 0x141a10ff0  Havok/script/vm/debugger/Breakpoint.cpp:14
namespace ns_hkbInternal_hks_BreakpointList_Init {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {
namespace hks {

class Debugger;
class Breakpoint;

class BreakpointList
{
public:
    Breakpoint* m_list[128];
    Debugger* m_parent;
    Breakpoint* m_first;

    void Init(Debugger* parent);
};

}
}

void hkbInternal::hks::BreakpointList::Init(Debugger* parent)
{
    for (uint32_t index = 0; index < 128; ++index)
        m_list[index] = nullptr;
    m_parent = parent;
    m_first = nullptr;
}
}   // namespace ns_hkbInternal_hks_BreakpointList_Init

// @f4 0x141a11040  Havok/script/vm/debugger/Breakpoint.cpp:78
namespace ns_hkbInternal_hks_BreakpointList_Add {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal { namespace hks {

struct Breakpoint
{
    uint8_t unknown000[0x400];
    Breakpoint* unknown400;
    Breakpoint* unknown408;
    uint8_t unknown410[0x10];
    int32_t unknown420;
    uint8_t unknown424[4];
    uint32_t unknown428;
};

struct BreakpointList
{
    Breakpoint* unknown000[128];
    uint8_t unknown400[8];
    Breakpoint* unknown408;
};

}}

void hkbInternal_hks_BreakpointList_Add(hkbInternal::hks::BreakpointList* object, hkbInternal::hks::Breakpoint* bp)
{
    int32_t index = bp->unknown420 % 128;
    hkbInternal::hks::Breakpoint** slot = &object->unknown000[index];
    bp->unknown400 = *slot;
    *slot = bp;
    bp->unknown428 = 1;
    hkbInternal::hks::Breakpoint* next = object->unknown408;
    object->unknown408 = bp;
    bp->unknown408 = next;
}
}   // namespace ns_hkbInternal_hks_BreakpointList_Add

// @f4 0x141a11090  Havok/script/vm/debugger/Breakpoint.cpp:118
namespace ns_hkbInternal_hks_BreakpointList_Remove {
// src: PC_PDB_2019 0x141a11090
namespace hkbInternal { namespace hks {

class Debugger;

class Breakpoint
{
public:
    char m_data[0x400];
    Breakpoint* m_next;     // +0x400
    char pad408[0x18];
    int m_line;             // +0x420
    void Destroy(Debugger* debugger);
};

class BreakpointList
{
public:
    Breakpoint* m_buckets[128];
    Debugger* m_debugger;   // +0x400
    void Remove(Breakpoint* bp);
private:
    int RemoveFromList(Breakpoint* bp);
};

void BreakpointList::Remove(Breakpoint* bp)
{
    RemoveFromList(bp);
    Breakpoint** bucket = &m_buckets[bp->m_line % 128];
    Breakpoint* prev = 0;
    for (Breakpoint* cur = *bucket; cur; prev = cur, cur = cur->m_next)
    {
        if (cur == bp)
        {
            if (prev)
                prev->m_next = cur->m_next;
            if (*bucket == cur)
                *bucket = cur->m_next;
            cur->Destroy(m_debugger);
            return;
        }
    }
}

} }
}   // namespace ns_hkbInternal_hks_BreakpointList_Remove

// @f4 0x141a11130  Havok/script/vm/debugger/Breakpoint.cpp:146
extern void hkbInternal_hks_Breakpoint_Destroy(uint64_t, uint64_t);

void hkbInternal_hks_BreakpointList_DeleteAll(int64_t self)
{
  int64_t value1;
  int64_t value2;
  int64_t index;

  index = 0;
  do {
    value2 = *(int64_t *)(self + index * 8);
    while (value2 != 0) {
      value1 = *(int64_t *)(value2 + 0x400);
      hkbInternal_hks_Breakpoint_Destroy((uint64_t)(value2), (uint64_t)(*(uint64_t *)(self + 0x400)));
      value2 = value1;
    }
    *(uint64_t *)(self + index * 8) = 0;
    index = index + 1;
  } while (index < 0x80);
  *(uint64_t *)(self + 0x408) = 0;
  return;
}

// @f4 0x141a111b0  Havok/script/vm/debugger/Breakpoint.cpp:66
namespace ns_hkbInternal_hks_BreakpointList_Find {
extern uint64_t hkbInternal_hks_Breakpoint_SameFileAs(uint64_t, uint64_t);

int64_t hkbInternal_hks_BreakpointList_Find(int64_t self,uint64_t file,int line)
{
  int64_t value1;
  char value2;
  uint32_t value3;

  value3 = line & 0x8000007f;
  if ((int)value3 < 0) {
    value3 = (value3 - 1 | 0xffffff80) + 1;
  }
  value1 = *(int64_t *)(self + (int64_t)(int)value3 * 8);
  while( true ) {
    if (value1 == 0) {
      return 0;
    }
    if ((line == *(uint32_t *)(value1 + 0x420)) &&
       (value2 = (char)hkbInternal_hks_Breakpoint_SameFileAs((uint64_t)(value1), (uint64_t)(file)), value2 != '\0')) break;
    value1 = *(int64_t *)(value1 + 0x400);
  }
  return value1;
}
}   // namespace ns_hkbInternal_hks_BreakpointList_Find

// @f4 0x141a11250  Havok/script/vm/debugger/Breakpoint.cpp:184
namespace ns_hkbInternal_hks_BreakpointList_ValidateContainedBreakpoints {
struct BreakpointList;
struct Object2;
struct Debugger;

struct BreakpointList
{
    uint8_t pad0[0x400];
    Debugger* m_parent;
    void* m_first;
    int ValidateContainedBreakpoints(bool apArg2, void* apArg3);
};

struct Object2
{
    uint8_t pad0[0x408];
    void* m408;
    uint8_t pad410[0x14];
    int m424;
};

struct Debugger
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
    virtual void vf16(void*, int);
};

extern "C" int hkbInternal_hks_Breakpoint_containedInMethod(void*, void*);

int BreakpointList::ValidateContainedBreakpoints(bool setValidity, void* method)
{
    int value6 = 0;
    unsigned char value2 = setValidity;
    Object2* value5 = (Object2*)m_first;
    while (value5 != 0)
    {
        if (hkbInternal_hks_Breakpoint_containedInMethod(value5, method) != 0)
        {
            if (value2 != 0)
            {
                ++value5->m424;
                m_parent->vf16(value5, value2);
                value6 = 1;
            }
            else
            {
                if (value5->m424 > 0)
                {
                    --value5->m424;
                }
                if (value5->m424 > 0)
                {
                    value6 = 1;
                }
                else
                {
                    m_parent->vf16(value5, 0);
                    value6 = 1;
                }
            }
        }
        value5 = (Object2*)value5->m408;
    }
    return value6;
}
}   // namespace ns_hkbInternal_hks_BreakpointList_ValidateContainedBreakpoints

// @f4 0x141a11380  Havok/script/vm/virtualmachine/kernel/Method.cpp:19
extern void hkbInternal_hks_GarbageCollector_writeBarrier(uint64_t, uint64_t);

void hkbInternal_hks_Method_setName(int64_t self,int64_t gc,int64_t str)
{
  *(uint64_t *)(*(int64_t *)(self + 0x48) + 0x30) = *(uint64_t *)(str + 8);
  if (*(int *)(gc + 0x60) == 1) {
    hkbInternal_hks_GarbageCollector_writeBarrier((uint64_t)(gc), (uint64_t)(self));
    return;
  }
  return;
}

// @f4 0x141a113b0  Havok/script/vm/debugger/DebugInstance.cpp:386
namespace ns_hkbInternal_hks_DebugInstance_Poll {
extern void hkbInternal_hks_DebugInstance_SaveStateForDebugging(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_DebugInstance_RestoreStateAfterDebugging(uint64_t, uint64_t);
extern uint64_t hkbInternal_hks_Debugger_OnPoll(uint64_t, uint64_t);
extern void hkbInternal_hks_Debugger_OnPaused(uint64_t, uint64_t);

void hkbInternal_hks_DebugInstance_Poll(int64_t self,int64_t s,uint64_t PC,uint64_t *fp)
{
  int onPoll;

  if (*(int *)(self + 0x20) == 0) {
    *(int64_t *)(self + 8) = s;
    *(uint32_t *)(self + 0x20) = 1;
    *(uint64_t *)(self + 0x48) = PC;
    onPoll = (int)hkbInternal_hks_Debugger_OnPoll((uint64_t)(*(uint64_t *)(self + 0x18)), (uint64_t)(self));
    if (onPoll != 0) {
      hkbInternal_hks_DebugInstance_SaveStateForDebugging((uint64_t)(self), (uint64_t)(s), (uint64_t)(PC));
      hkbInternal_hks_Debugger_OnPaused((uint64_t)(*(uint64_t *)(self + 0x18)), (uint64_t)(self));
      hkbInternal_hks_DebugInstance_RestoreStateAfterDebugging((uint64_t)(self), (uint64_t)(s));
      *fp = *(uint64_t *)(s + 0x50);
    }
    *(int *)(self + 0x20) = *(int *)(self + 0x20) + -1;
    *(uint64_t *)(self + 8) = 0;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_Poll

// @f4 0x141a11450  Havok/script/vm/debugger/DebugInstance.cpp:254
namespace ns_hkbInternal_hks_DebugInstance_SteppingTest {
namespace hkbInternal {
struct lua_State;

namespace hks {

class Debugger {
public:
    enum CallBackActions { Continue, StepInto, StepOut, StepOver };

    char prefix[0x10];
    CallBackActions stepMode;
    int stepDepth;
    lua_State* stepThread;
};

class DebugInstance {
public:
    bool SteppingTest(lua_State* state, int line);

private:
    char prefix[0x18];
    Debugger* debugger;
    char debugState[0x18];
    int stepStartLine;
};

// src: PC_PDB_2019 0x141a11450
bool DebugInstance::SteppingTest(lua_State* s, int line)
{
    switch (debugger->stepMode) {
    case Debugger::StepInto:
        return true;
    case Debugger::StepOut:
        if (debugger->stepDepth <= 0 && (!debugger->stepThread || debugger->stepThread == s))
            return true;
        break;
    case Debugger::StepOver:
        if (debugger->stepDepth <= 0 && (!debugger->stepThread || debugger->stepThread == s) && line != stepStartLine)
            return true;
        break;
    default:
        break;
    }
    return false;
}

}
}
}   // namespace ns_hkbInternal_hks_DebugInstance_SteppingTest

// @f4 0x141a114b0  Havok/script/vm/debugger/DebugInstance.cpp:297
namespace ns_hkbInternal_hks_DebugInstance_CFunctionCall {
struct DebugInstance;

struct DebugInstance
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    int m20; // +0x20
    void CFunctionCall(void* apArg2, void* apArg3, void* apArg4);
};

void hkbInternal_hks_DebugInstance_SaveStateForDebugging(DebugInstance*, void*, void*);
void hkbInternal_hks_DebugInstance_RestoreStateAfterDebugging(DebugInstance*, void*);
void hkbInternal_hks_DebugInstance_SteppingCallHandler(DebugInstance*, void*, void*, void*);
int hkbInternal_hks_Debugger_OnCFunctionCall(void*, DebugInstance*, void*);
void hkbInternal_hks_Debugger_OnPaused(void*, DebugInstance*);

void DebugInstance::CFunctionCall(void* s, void* PC, void* cc)
{
    if (m20 == 0)
    {
        hkbInternal_hks_DebugInstance_SteppingCallHandler(this, s, PC, cc);
        void* value = m18;
        ++m20;
        m8 = s;
        if ((hkbInternal_hks_Debugger_OnCFunctionCall(value, this, cc)) != 0)
        {
            hkbInternal_hks_DebugInstance_SaveStateForDebugging(this, s, PC);
            hkbInternal_hks_Debugger_OnPaused(m18, this);
            hkbInternal_hks_DebugInstance_RestoreStateAfterDebugging(this, s);
        }
        --m20;
        m8 = 0;
    }
}
}   // namespace ns_hkbInternal_hks_DebugInstance_CFunctionCall

// @f4 0x141a11560  Havok/script/vm/debugger/DebugInstance.cpp:353
namespace ns_hkbInternal_hks_DebugInstance_Return {
// src: PC_PDB_2019 0x141a11560

namespace hkbInternal {

namespace hks {

struct ActivationRecord {
    uint8_t data[24];
};

struct CallStack {
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
};

} // namespace hks

struct lua_State {
    uint8_t pad_00[0x18];
    hks::CallStack m_callStack;
};

namespace hks {

class Debugger {
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual int IsActive();

    uint8_t pad_08[0x08];
    int m_stepping;
    int m_stepDepth;
    lua_State* m_stepState;
    int m_callLines[64];
};

class DebugInstance {
public:
    uint8_t pad_00[0x18];
    Debugger* m_owner;
    int m_DebuggerLevel;

    void Return(lua_State* s, bool isYield);
};

void DebugInstance::Return(lua_State* s, bool isYield) {
    if (m_DebuggerLevel != 0) {
        return;
    }
    if (!m_owner->IsActive()) {
        return;
    }
    if (m_owner->m_stepping == 0) {
        return;
    }
    int depth = static_cast<int>(s->m_callStack.m_current - s->m_callStack.m_records);
    if (depth != 0) {
        int idx = (depth - 1) % 64;
        m_owner->m_callLines[idx] = -m_owner->m_callLines[idx];
    }
    if (m_owner->m_stepState == 0 || s == m_owner->m_stepState) {
        --m_owner->m_stepDepth;
        if (m_owner->m_stepDepth < 0 && !isYield) {
            m_owner->m_stepState = 0;
        }
    }
}

} // namespace hks

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_DebugInstance_Return

// @f4 0x141a117d0  Havok/script/vm/debugger/DebugInstance.cpp:172
namespace ns_hkbInternal_hks_DebugInstance_Assertion {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

namespace hks {

class CallStack
{
public:
    bool containsAnyLua(lua_State* s) const;

    char pad00[0x30];
};

class Debugger;

class DebugInstance
{
public:
    bool Assertion(lua_State* s, const char* errorMessage);
    void SaveStateForDebugging(lua_State* s, const hksInstruction* pc);
    void RestoreStateAfterDebugging(lua_State* s);

    int m_savedObjects;
    int m_keepAliveObjects;
    lua_State* m_activeState;       // 0x08
    lua_State* m_mainState;         // 0x10
    Debugger* m_owner;              // 0x18
    int m_DebuggerLevel;            // 0x20
};

class Debugger
{
public:
    enum RunMode { RUN_NONE = 0, RUN_STOP = 1 };
    friend class DebugInstance;

    void* vptr;
    const hksInstruction* m_entryPC;    // 0x08
    RunMode m_runMode;                  // 0x10

private:
    void OnLuaAssertion(DebugInstance* instance, const char* message);
};

}

struct lua_State
{
    char pad00[0x18];
    hks::CallStack m_callStack;     // 0x18
};

}

// src: PC_PDB_2019 0x141a117d0
bool hkbInternal::hks::DebugInstance::Assertion(lua_State* s, const char* errorMessage)
{
    if (m_DebuggerLevel == 0)
    {
        if (s->m_callStack.containsAnyLua(s))
        {
            m_DebuggerLevel = 1;
            m_activeState = s;
            SaveStateForDebugging(s, 0);
            m_owner->OnLuaAssertion(this, errorMessage);
            RestoreStateAfterDebugging(s);
            if (m_owner->m_runMode == Debugger::RUN_STOP)
            {
                m_activeState = 0;
                m_DebuggerLevel--;
                return false;
            }
            m_activeState = 0;
            m_DebuggerLevel--;
        }
        return true;
    }
    return false;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_Assertion

// @f4 0x141a11870  Havok/script/vm/debugger/DebugInstance.cpp:151
extern uint64_t hkbInternal_hks_CallStack_containsAnyLua(uint64_t);
extern void hkbInternal_hks_DebugInstance_SaveStateForDebugging(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_DebugInstance_RestoreStateAfterDebugging(uint64_t, uint64_t);
extern void hkbInternal_hks_Debugger_OnLuaException(uint64_t, uint64_t, uint32_t, uint64_t);

void hkbInternal_hks_DebugInstance_Exception(int64_t self,int64_t s,uint32_t errorCode,uint64_t errorMessage)
{
  char containsAnyLua;

  if (*(int *)(self + 0x20) == 0) {
    containsAnyLua = (char)hkbInternal_hks_CallStack_containsAnyLua((uint64_t)(s + 0x18));
    if (containsAnyLua != '\0') {
      *(uint32_t *)(self + 0x20) = 1;
      *(int64_t *)(self + 8) = s;
      hkbInternal_hks_DebugInstance_SaveStateForDebugging((uint64_t)(self), (uint64_t)(s), (uint64_t)(0));
      hkbInternal_hks_Debugger_OnLuaException((uint64_t)(*(uint64_t *)(self + 0x18)), (uint64_t)(self), (uint32_t)(errorCode), (uint64_t)(errorMessage));
      hkbInternal_hks_DebugInstance_RestoreStateAfterDebugging((uint64_t)(self), (uint64_t)(s));
      *(int *)(self + 0x20) = *(int *)(self + 0x20) + -1;
      *(uint64_t *)(self + 8) = 0;
    }
  }
  return;
}

// @f4 0x141a11900  Havok/script/vm/debugger/DebugInstance.cpp:116
namespace ns_hkbInternal_hks_DebugInstance_SendRuntimeProfileStats {
struct RuntimeProfilerStats
{
    int32_t hksTime;
    int32_t callbackTime;
    int32_t gcTime;
    int32_t cFinalizerTime;
    uint64_t marker;
    uint64_t value0;
    uint64_t value1;
};

struct RuntimeProfileData
{
    uint8_t unk00[0x18];
    uint64_t frameStats_hksTime;
    uint64_t frameStats_callbackTime;
    uint64_t frameStats_gcTime;
    uint64_t frameStats_cFinalizerTime;
    uint8_t unk38[0x18];
    uint32_t value0;
    uint8_t unk54[0x04];
    uint32_t value1;
};

struct HksGlobal
{
    uint8_t unk00[0x18];
    uint64_t marker;
    uint8_t unk20[0x488];
    RuntimeProfileData m_runProfilerData;
};

struct lua_State
{
    uint8_t unk00[0x10];
    HksGlobal* inner;
};

struct DebugInstance
{
    uint8_t unk00[0x08];
    void* current;
    uint8_t unk10[0x08];
    void* callback;
    int32_t guard;
    uint8_t unk24[0x2c];
    int32_t count;
    uint8_t unk54[0x04];
    RuntimeProfilerStats records[30];
    void SendRuntimeProfileStats(lua_State* source);
};

void hkbInternal_hks_Debugger_OnRuntimeProfileStats(void* callback, DebugInstance* context, RuntimeProfilerStats* records);
double hkbInternal_hks_calculateFrequency();

static inline double UnsignedToDouble(uint64_t value)
{
    return (double)value;
}

void DebugInstance::SendRuntimeProfileStats(lua_State* s)
{
    if (guard != 0)
        return;

    current = s;

    if (count == 30)
    {
        guard = 1;
        hkbInternal_hks_Debugger_OnRuntimeProfileStats(callback, this, records);
        --guard;
        count = 0;
    }

    RuntimeProfileData* counters = &s->inner->m_runProfilerData;
    double frequency = hkbInternal_hks_calculateFrequency();
    uint64_t first = counters->frameStats_hksTime;
    double scale = 1.0 / frequency;

    records[count].hksTime = (int32_t)(UnsignedToDouble(first) * scale * 1000.0);
    records[count].callbackTime = (int32_t)(UnsignedToDouble(counters->frameStats_callbackTime) * scale * 1000.0);
    records[count].gcTime = (int32_t)(UnsignedToDouble(counters->frameStats_gcTime) * scale * 1000.0);
    records[count].cFinalizerTime = (int32_t)(UnsignedToDouble(counters->frameStats_cFinalizerTime) * scale * 1000.0);

    records[count].marker = s->inner->marker;
    records[count].value0 = counters->value0;
    records[count].value1 = counters->value1;

    ++count;
    current = 0;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_SendRuntimeProfileStats

// @f4 0x141a11a90  Havok/script/vm/debugger/DebugInstance.cpp:213
namespace ns_hkbInternal_hks_DebugInstance_FileLoadEvent {
struct DebugInstance {
    uint64_t unk00;
    void* value;
    uint64_t unk10;
    void* target;
    int depth;
    void FileLoadEvent(void* value);
};

void hkbInternal_hks_Debugger_OnFileLoad(void* target, DebugInstance* holder);

void DebugInstance::FileLoadEvent(void* s) {
    int depth = this->depth;
    if (depth <= 0) {
        this->value = s;
        this->depth = depth + 1;
        hkbInternal_hks_Debugger_OnFileLoad(target, this);
        --this->depth;
        this->value = 0;
    }
}
}   // namespace ns_hkbInternal_hks_DebugInstance_FileLoadEvent

// @f4 0x141a11ad0  Havok/script/vm/debugger/DebugInstance.cpp:199
extern void hkbInternal_hks_Debugger_OnLoadNamedString(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_DebugInstance_loadNamedString(int64_t self,uint64_t s,uint64_t buff,uint64_t sz, uint64_t chunkName,uint64_t nameBuff,uint64_t nameBuffSz)
{
  int *value1;

  *(int *)(self + 0x20) = *(int *)(self + 0x20) + 1;
  if (*(int *)(self + 0x20) == 1) {
    *(uint64_t *)(self + 8) = s;
  }
  hkbInternal_hks_Debugger_OnLoadNamedString((uint64_t)(*(uint64_t *)(self + 0x18)), (uint64_t)(self), (uint64_t)(buff), (uint64_t)(sz), (uint64_t)(chunkName), (uint64_t)(nameBuff), (uint64_t)(nameBuffSz));
  value1 = (int *)(self + 0x20);
  *value1 = *value1 + -1;
  if (*value1 == 0) {
    *(uint64_t *)(self + 8) = 0;
  }
  return;
}

// @f4 0x141a11b30  Havok/script/vm/debugger/DebugInstance.cpp:104
typedef void (*Callback2V)(uint64_t, uint64_t);

void hkbInternal_hks_DebugInstance_Tick(int64_t self,uint64_t s)
{
  if (*(int *)(self + 0x20) == 0) {
    *(uint64_t *)(self + 8) = s;
    *(uint32_t *)(self + 0x20) = 1;
    ((Callback2V)(*(uint64_t *)(**(int64_t **)(self + 0x18) + 0x18)))((uint64_t)(*(int64_t **)(self + 0x18)), (uint64_t)(self));
    *(int *)(self + 0x20) = *(int *)(self + 0x20) + -1;
    *(uint64_t *)(self + 8) = 0;
  }
  return;
}

// @f4 0x141a11b70  Havok/script/vm/debugger/DebugInstance.cpp:225
struct Handler {
    virtual void unk00(void* arg);
};

struct Dispatcher {
    int64_t unk00;
    void* current;
    int64_t unk10;
    Handler* handler;
    uint32_t depth;
};

void hkbInternal_hks_DebugInstance_OnRegister(Dispatcher* self, void* arg)
{
    ++self->depth;
    self->current = arg;
    self->handler->unk00(self);
    --self->depth;
    self->current = 0;
}

// @f4 0x141a11bd0  Havok/script/vm/debugger/DebugInstance.cpp:318
namespace ns_hkbInternal_hks_DebugInstance_MethodCreated {
struct Method { unsigned long long opaque; };
struct DebugInstance;

// Debugger virtual interface; the released callback is vtable slot 13 (0x68).
class Debugger {
public:
    virtual void OnRegisterCallBack();
    virtual void OnUnRegisterCallBack();
    virtual void OnPollCallback();
    virtual void OnTick();
    virtual void OnFileLoadCallback();
    virtual void OnLoadNamedStringCallback();
    virtual void OnPrintCallBack();
    virtual void OnPausedCallBack();
    virtual void OnSteppingCallBack();
    virtual void OnCFunctionCallBack();
    virtual void OnBreakpointCallBack();
    virtual void OnLuaExceptionCallBack();
    virtual void OnRuntimeProfileStatsCallBack();
    virtual void OnMethodCreated(DebugInstance* instance, LuaState* s, Method* method);
};

struct DebugInstance {
    unsigned char pad00[0x18];   // +0x00 .. +0x17
    Debugger* m_owner;           // +0x18
    int m_DebuggerLevel;         // +0x20
    void MethodCreated(LuaState* s, Method* method);
};

// src: PC_PDB_2019 0x141a11bd0
void DebugInstance::MethodCreated(LuaState* s, Method* method)
{
    ++m_DebuggerLevel;
    m_owner->OnMethodCreated(this, s, method);
    --m_DebuggerLevel;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_MethodCreated

// @f4 0x141a11c00  Havok/script/vm/debugger/DebugInstance.cpp:327
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_DebugInstance_MethodReleased(int64_t self,uint64_t s,uint64_t method)
{
  *(int *)(self + 0x20) = *(int *)(self + 0x20) + 1;
  ((Callback4V)(*(uint64_t *)(**(int64_t **)(self + 0x18) + 0x70)))((uint64_t)(*(int64_t **)(self + 0x18)), (uint64_t)(self), (uint64_t)(s), (uint64_t)(method));
  *(int *)(self + 0x20) = *(int *)(self + 0x20) + -1;
  return;
}

// @f4 0x141a11c30  Havok/script/vm/debugger/DebugInstance.cpp:233
void hkbInternal_hks_Debugger_OnPrint(void* target, void* source);

struct Waiter
{
    uint64_t unk00;
    void* callback;
    uint64_t unk10;
    void* target;
    uint32_t depth;
};

void hkbInternal_hks_DebugInstance_DebugPrintEvent(Waiter* self, void* callback)
{
    uint32_t oldDepth = self->depth;
    int nested = (oldDepth != 0) ? 1 : 0;

    if (!nested)
        self->callback = callback;

    self->depth = oldDepth + 1;
    hkbInternal_hks_Debugger_OnPrint(self->target, self);
    --self->depth;

    if (!nested)
        self->callback = 0;
}

// @f4 0x141a120a0  Havok/script/vm/debugger/DebugInstance.cpp:55
namespace ns_hkbInternal_hks_DebugInstance_SaveStateForDebugging {
namespace hkbInternal
{

struct hksInstruction
{
    unsigned int code;
};

struct lua_State;

namespace hks
{

struct CallStack
{
    char* m_records;
    char pad08[8];
    char* m_current;
    char pad18[8];
    const hkbInternal::hksInstruction* m_hook_return_addr;
    int m_hook_level;

    const hkbInternal::hksInstruction* getPC(hkbInternal::lua_State* s, int level) const;
};

struct DebugHook
{
    char pad00[20];
    bool m_inuse;
};

class DebugInstance
{
public:
    char pad00[32];
    int m_DebuggerLevel;
    int stored_Hook_level;
    bool m_clearHook;
    char pad29[7];
    const hkbInternal::hksInstruction* stored_Hook_return_addr;

    // src: PC_PDB_2019 0x141a120a0
    void SaveStateForDebugging(hkbInternal::lua_State* s, const hkbInternal::hksInstruction* PC);
};

}

struct lua_State
{
    char pad00[24];
    hks::CallStack m_callStack;
    char pad48[128];
    hks::DebugHook m_debugHook;
};

namespace hks
{

// src: PC_PDB_2019 0x141a120a0
void DebugInstance::SaveStateForDebugging(hkbInternal::lua_State* s, const hkbInternal::hksInstruction* PC)
{
    hks::CallStack* callStack = &s->m_callStack;
    if (callStack->m_hook_level != -2)
    {
        stored_Hook_return_addr = callStack->m_hook_return_addr;
        stored_Hook_level = callStack->m_hook_level;
        callStack->m_hook_return_addr = 0;
        callStack->m_hook_level = -2;
    }
    if (!s->m_debugHook.m_inuse)
    {
        m_clearHook = true;
        s->m_debugHook.m_inuse = true;
    }
    if (PC == 0)
    {
        __int64 level = (callStack->m_current - callStack->m_records) / 24;
        if ((int)level > -1)
        {
            PC = callStack->getPC(s, (int)level);
        }
    }
    __int64 level = (callStack->m_current - callStack->m_records) / 24;
    callStack->m_hook_return_addr = PC;
    callStack->m_hook_level = (int)level;
    ++m_DebuggerLevel;
}

}
}
}   // namespace ns_hkbInternal_hks_DebugInstance_SaveStateForDebugging

// @f4 0x141a12170  Havok/script/vm/debugger/DebugInstance.cpp:81
extern void hkbInternal_hksi_luaL_unref(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_DebugInstance_RestoreStateAfterDebugging(uint32_t *self,int64_t s)
{
  *(uint32_t *)(s + 0x40) = 0xfffffffe;
  *(uint64_t *)(s + 0x38) = 0;
  if (self[9] != -2) {
    *(uint64_t *)(s + 0x38) = *(uint64_t *)(self + 0xc);
    *(uint32_t *)(s + 0x40) = self[9];
    self[9] = 0xfffffffe;
    *(uint64_t *)(self + 0xc) = 0;
  }
  if (*(char *)(self + 10) != '\0') {
    *(uint8_t *)(self + 10) = 0;
    *(uint8_t *)(s + 0xdc) = 0;
  }
  hkbInternal_hksi_luaL_unref((uint64_t)(s), (uint64_t)(0xffffd8f0), (uint64_t)(*self));
  self[8] = self[8] + -1;
  *self = 0xfffffffe;
  return;
}

// @f4 0x141a121e0  Havok/script/vm/debugger/DebugInstance.cpp:336
namespace ns_hkbInternal_hks_DebugInstance_SteppingCallHandler {
void hkbInternal_hks_DebugInstance_SteppingCallHandler(int64_t self,int64_t s)
{
  int64_t value1;
  uint32_t value2;

  value2 = (uint32_t)((*(int64_t *)(s + 0x28) - *(int64_t *)(s + 0x18)) / 0x18) &
          0x8000003f;
  if ((int)value2 < 0) {
    value2 = (value2 - 1 | 0xffffffc0) + 1;
  }
  *(uint32_t *)(*(int64_t *)(self + 0x18) + 0x20 + (int64_t)(int)value2 * 4) = 0;
  if (((*(int *)(self + 0x20) == 0) &&
      (value1 = *(int64_t *)(self + 0x18), *(int *)(value1 + 0x10) != 0)) &&
     ((*(int64_t *)(value1 + 0x18) == 0 || (s == *(int64_t *)(value1 + 0x18))))) {
    *(int *)(value1 + 0x14) = *(int *)(value1 + 0x14) + 1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_SteppingCallHandler

// @f4 0x141a12260  Havok/script/vm/debugger/DebugInstance.cpp:38
namespace ns_hkbInternal_hks_DebugInstance_ctor {
namespace hkbInternal {
struct lua_State;
void hksi_lua_createtable(lua_State* L, int narr, int nrec);
int hksi_luaL_ref(lua_State* L, int t);
namespace hks {
class Debugger;
class DebugInstance {
    DebugInstance(Debugger* parent, lua_State* state);
public:
    int m_breakpointsRef;    // 00
    int m_tableRef;          // 04
    void* m_currentFrame;    // 08
    lua_State* m_state;      // 10
    Debugger* m_parent;      // 18
    int m_stepDepth;         // 20
    int m_callbackRef;       // 24
    bool m_paused;           // 28
    void* m_hook;            // 30
    int m_lastLine;          // 38
    int m_lastLinePad;       // 3c
    uint64_t m_unk40, m_unk48;
    int m_unk50;             // 50
};
}}

using namespace hkbInternal;

// src: PC_PDB_2019 0x141a12260
hks::DebugInstance::DebugInstance(Debugger* parent, lua_State* state)
    : m_breakpointsRef(-2), m_currentFrame(0), m_state(state), m_parent(parent), m_stepDepth(0), m_callbackRef(-2), m_paused(false), m_hook(0), m_lastLine(-1), m_unk50(0) {
    hksi_lua_createtable(state, 0, 1);
    m_tableRef = hksi_luaL_ref(state, -10000);
}
}   // namespace ns_hkbInternal_hks_DebugInstance_ctor

// @f4 0x141a122e0  Havok/script/vm/debugger/DebugInstance.cpp:47
extern void hkbInternal_hksi_luaL_unref(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_DebugInstance_dtor(int64_t self)
{
  if (*(int64_t *)(self + 0x10) == 0) {
    return;
  }
  hkbInternal_hksi_luaL_unref((uint64_t)(*(int64_t *)(self + 0x10)), (uint64_t)(0xffffd8f0), (uint64_t)(*(uint32_t *)(self + 4)));
  return;
}
