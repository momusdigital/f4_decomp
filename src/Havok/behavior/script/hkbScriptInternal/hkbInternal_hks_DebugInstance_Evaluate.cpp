#include "f4_common.h"
#include <string.h>

extern const char str_KDB[];
extern const char str_fu[];

// The side-effect runner is declared with the script state types at global scope, as the symbol map names it.
struct lua_State;
struct lua_Debug;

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
        class Debugger;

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

    struct hksInstruction;

    void hksi_luaL_checkstack(lua_State* s, int size, const char* message);
    int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);
    int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);
    void hksi_lua_pushlstring(lua_State* s, const char* text, unsigned __int64 length);
    void hksi_lua_concat(lua_State* s, int count);
    const char* hks_obj_tolstring(lua_State* s, HksObject* value, unsigned __int64* length);
    int hksi_luaL_loadbuffer(lua_State* s, const char* buffer, unsigned __int64 size, const char* name);
    int hks_obj_setfenv(lua_State* s, const HksObject* function, const HksObject* environment);
    int hksi_lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);

    // Q14: stand-ins for the script API's forced-inline stack helpers
    __forceinline int lua_gettop(lua_State* s)
    {
        return static_cast<int>(s->m_apistack.top - s->m_apistack.base);
    }

    __forceinline void lua_settop(lua_State* s, int index)
    {
        if (index >= 0)
        {
            HksObject* newTop = s->m_apistack.base + index;
            HksObject* top = s->m_apistack.top;
            while (top < newTop)
            {
                top->t = 0;
                ++top;
            }
            s->m_apistack.top = newTop;
        }
        else
        {
            s->m_apistack.top += index + 1;
        }
    }

    __forceinline void lua_pop(lua_State* s, int count)
    {
        s->m_apistack.top -= count;
    }

    __forceinline void lua_pushnil(lua_State* s)
    {
        HksObject* top = s->m_apistack.top;
        top->t = 0;
        s->m_apistack.top = top + 1;
    }

    __forceinline void lua_pushstring(lua_State* s, const char* text)
    {
        if (text == 0)
            lua_pushnil(s);
        else
            hksi_lua_pushlstring(s, text, strlen(text));
    }

    __forceinline bool lua_isfunction(lua_State* s, int index)
    {
        HksObject* value = s->m_apistack.top + index;
        return value >= s->m_apistack.base && (value->t & 0xf) - 9 <= 1;
    }

    __forceinline const char* lua_tostring(lua_State* s, int index)
    {
        HksObject* value = s->m_apistack.top + index;
        if (value < s->m_apistack.base)
            return 0;
        return hks_obj_tolstring(s, value, 0);
    }

    __forceinline void lua_remove(lua_State* s, int index)
    {
        HksObject* top = s->m_apistack.top;
        if (index > 0)
            index -= static_cast<int>(top - s->m_apistack.base) + 1;
        while (index < 0)
        {
            top[index] = top[index + 1];
            ++index;
        }
        s->m_apistack.top = top - 1;
    }

    __forceinline void lua_insert(lua_State* s, int index)
    {
        HksObject* top = s->m_apistack.top;
        HksObject held = top[-1];
        for (int i = -1; i > index; --i)
            top[i] = top[i - 1];
        top[index] = held;
        s->m_apistack.top = top;
    }

    __forceinline void lua_setfenv(lua_State* s, int index)
    {
        HksObject* function = s->m_apistack.top + index;
        if (function >= s->m_apistack.base)
            hks_obj_setfenv(s, function, s->m_apistack.top - 1);
        lua_pop(s, 1);
    }

    namespace hks
    {
        void createEnvironment(lua_State* s, void* stackEntry);
        void runSideEffects(::lua_State* s, ::lua_Debug* stackEntry, int functionIndex, int environmentIndex, int proxyIndex);

        class DebugInstance
        {
        public:
            int Evaluate(char const* expression, int& numRets, int stackLevel, int allowSideEffects);

            int m_savedObjects;
            int m_keepAliveObjects;
            lua_State* m_activeState;
            lua_State* m_mainState;
            Debugger* m_owner;
            int m_DebuggerLevel;
            int stored_Hook_level;
            bool m_clearHook;
            const hksInstruction* stored_Hook_return_addr;
            int m_debugStepLastLine;
            DebugInstance* m_next;
            const hksInstruction* m_activePC;
            int runtimeProfileSendBufferWritePosition;
        };
    }
}

// Q14: no symbol names this loader; it compiles the expression text as a chunk.
int hkbInternal_hksi_luaL_loadstring(hkbInternal::lua_State* s, const char* text);

// src: PC_PDB_2019 0x141a11c90
int hkbInternal::hks::DebugInstance::Evaluate(char const* expression, int& numRets, int stackLevel, int allowSideEffects)
{
    int iResult = 0;

    lua_State* s = m_activeState;
    hksi_luaL_checkstack(s, 10, str_KDB);
    int top = lua_gettop(s);
    lua_Debug stackEntry;
    int ret;
    if (hksi_lua_getstack(s, stackLevel, &stackEntry) == 1 && hksi_lua_getinfo(s, str_fu, &stackEntry) == 1 &&
        lua_isfunction(s, -1))
    {
        hksi_lua_pushlstring(s, "return ", 7);
        lua_pushstring(s, expression);
        hksi_lua_concat(s, 2);
        int status = hkbInternal_hksi_luaL_loadstring(s, lua_tostring(s, -1));
        {
            HksObject* t = s->m_apistack.top;
            for (int i = -2; i < 0; ++i)
                t[i] = t[i + 1];
            s->m_apistack.top = t - 1;
        }
        if (status != 0 && allowSideEffects != 0)
        {
            lua_pop(s, 1);
            status = hksi_luaL_loadbuffer(s, expression, strlen(expression), expression);
        }
        if (status == 0)
        {
            createEnvironment(s, &stackEntry);
            lua_setfenv(s, -4);
            lua_insert(s, -3);
            lua_insert(s, -3);
            int result = hksi_lua_pcall(s, 0, -1, 0);
            if (result == 0)
            {
                numRets = lua_gettop(s) - top - 3;
                if (allowSideEffects)
                    runSideEffects(reinterpret_cast<::lua_State*>(s), reinterpret_cast<::lua_Debug*>(&stackEntry), top + 1, top + 2,
                                   top + 3);
            }
            else
            {
                numRets = 1;
            }
            lua_remove(s, top + 1);
            lua_remove(s, top + 1);
            lua_remove(s, top + 1);
            iResult = result;
            goto done;
        }
        lua_remove(s, top + 1);
        numRets = 1;
        ret = status;
    }
    else
    {
        lua_settop(s, top);
        numRets = 0;
        ret = -1;
    }
    iResult = ret;
done:
    return iResult;
}
