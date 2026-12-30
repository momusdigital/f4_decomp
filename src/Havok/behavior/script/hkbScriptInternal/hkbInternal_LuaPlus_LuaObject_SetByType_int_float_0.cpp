#include "f4_common.h"

namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    union
    {
        float n;
        void* p;
    } v;
};

struct lua_State;

namespace hks {
struct CallStack
{
    void growApiStack(lua_State* s, int n);
};
}

struct lua_State
{
    char header[0x18];
    hks::CallStack callStack;   // 0x18
    char pad[0x48 - 0x18 - 1];
    HksObject* top;             // 0x48
    char pad2[0x58 - 0x50];
    HksObject* limit;           // 0x58

};

void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

// Havok Script API-stack pushes (type 3 = number).
inline void hksi_pushobject(lua_State* s, const HksObject& o)
{
    HksObject* top = s->top;
    *top = o;
    s->top = top + 1;
}

inline void hksi_pushnumber(lua_State* s, float n)
{
    HksObject* top = s->top;
    top->t = 3;
    top->v.n = n;
    s->top = top + 1;
}

namespace LuaPlus {

class LuaObject
{
public:
    template <class K, class V, int N> void SetByType(K key, V val);

    lua_State* m_state;         // 0x00
    HksObject m_object;         // 0x08
    LuaObject* m_next;          // 0x18
    LuaObject* m_prev;          // 0x20
};

// src: PC_PDB_2019 0x141a44190
template <>
void LuaObject::SetByType<const int, const float, 0>(const int key, const float val)
{
    lua_State* s = m_state;
    if (s->top + 3 > s->limit)
        s->callStack.growApiStack(s, 3);
    hksi_pushobject(s, m_object);
    hksi_pushnumber(s, (float)key);
    hksi_pushnumber(s, val);
    hks_obj_settable(s, s->top - 3, s->top - 2, s->top - 1);
    s->top -= 3;
}

}
}
