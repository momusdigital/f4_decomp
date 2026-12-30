// src: PC_PDB_2019 0x141a44f20
#include "f4_common.h"
#include <string.h>
namespace hkbInternal {
struct HksObject { int type; unsigned flags; void* value; };
struct lua_State;
namespace hks { class CallStack { char state[48]; public: void growApiStack(lua_State*,int); }; }
struct lua_State {
    char stateHeader[24]; hks::CallStack calls; HksObject* top; HksObject* base; HksObject* limit;
};
void hksi_lua_pushlstring(lua_State*,const char*,size_t);
void hks_obj_settable(lua_State*,const HksObject*,const HksObject*,const HksObject*);
namespace LuaPlus {
class LuaObject {
    lua_State* state;
    HksObject object;
    template<class K,class V,int mode> void SetByType(const K,const V);
};
template<> void LuaObject::SetByType<const char*,void*,0>(const char* const key,void* const val) {
    lua_State* s = state;
    if (s->top + 3 > s->limit) s->calls.growApiStack(s,3);
    HksObject* top = s->top;
    *top = object;
    s->top = top+1;
    if (!key) { top=s->top; top->type = 0; s->top=top+1; }
    else hksi_lua_pushlstring(s,key,strlen(key));
    top=s->top;
    top->value = val;
    top->type = 2;
    s->top = top+1;
    hks_obj_settable(s,s->top-3,s->top-2,s->top-1);
    s->top -= 3;
}
} }
