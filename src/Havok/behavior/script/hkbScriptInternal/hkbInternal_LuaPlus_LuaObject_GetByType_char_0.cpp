#include "f4_common.h"
#include <string.h>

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

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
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

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key);
    void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            LuaObject(LuaState* state, int stackIndex);
            LuaObject(const LuaObject& src);
            ~LuaObject();

            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, int N>
            LuaObject GetByType(const KeyT key) const;

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Returns this[key] (a raw get when N is 1).
// src: PC_PDB_2019 0x141a43fe0
template<typename KeyT, int N>
hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::GetByType(const KeyT key) const
{
    lua_State* L = GetCState();
    hks_checkstack(L, 2);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    if (N)
    {
        hks_obj_rawget(L, L->m_apistack.top - 2, L->m_apistack.top - 1, L->m_apistack.top - 1);
    }
    else
    {
        const HksObject* keySlot = L->m_apistack.top - 1;
        L->m_apistack.top[-1] = hks_obj_gettable(L, L->m_apistack.top[-2], keySlot);
    }
    LuaObject obj(m_state, -1);
    L->m_apistack.top -= 2;
    return obj;
}

template hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::GetByType<const char*, 0>(const char* const key) const;

