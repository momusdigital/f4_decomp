// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <time.h>
#include "hkPlanarPrelude.h"
#include <limits.h>
#include <errno.h>
#include <atomic>
#include <type_traits>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include <cstdint>
#include "shared/LuaState.h"
#include "shared/Local.h"
#include "enums/hkbInternal_hks.h"

// @f4 0x141a39940  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:278
namespace ns_hkbInternal_hks_debug_getmetatable {
// src: PC_PDB_2019 0x141a39940
struct TValue { int type; int pad; float n; int pad2; };
struct lua_State { char pad[0x48]; TValue* top; TValue* base; };
void hkbInternal_luaL_checkany(lua_State* L, int idx);
int hkbInternal_hks_obj_getmetatable(lua_State* L, const TValue* obj, TValue* out);
int hkbInternal_hks_debug_getmetatable(lua_State* s) {
    hkbInternal_luaL_checkany(s, 1);
    TValue* base = s->base;
    TValue* top = s->top;
    if (base < top && hkbInternal_hks_obj_getmetatable(s, base, top)) {
        s->top = top + 1;
        return 1;
    }
    TValue* t = s->top;
    t->type = 0;
    s->top = t + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_debug_getmetatable

// @f4 0x141a399c0  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:288
namespace ns_hkbInternal_hks_debug_getregistry {
struct lua_State;
struct HksGlobal;
struct Object3;

struct lua_State
{
    uint8_t pad0[0x10];
    HksGlobal* m10; // +0x10
    uint8_t pad18[0x30];
    Object3* m48; // +0x48
};

struct HksGlobal
{
    uint8_t pad0[0x1c8];
    void* m1c8; // +0x1c8
    void* m1d0; // +0x1d0
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};


int hkbInternal_hks_debug_getregistry(lua_State* s)
{
    HksGlobal* value = s->m10;
    Object3* value2 = s->m48;
    s->m48->m0 = s->m10->m1c8;
    value2->m8 = value->m1d0;
    s->m48 = (Object3*)&value2->m10;
    return 1;
}
}   // namespace ns_hkbInternal_hks_debug_getregistry

// @f4 0x141a39a00  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:294
namespace ns_hkbInternal_hks_debug_getupvalue {
struct HksObject;
struct Object3;
struct TValue;

struct lua_State
{
    uint8_t pad0[0x48];
    Object3* m48;
    HksObject* m50;
};

struct HksObject
{
    int m0;
};

struct TValue
{
    void* value;
    void* type;
};

extern "C" {
const char* hkbInternal_lua_getupvalue(void*, int, int);
int hkbInternal_luaL_checkinteger(void*, int);
void* hkbInternal_luaL_checktype(void*, int, int) throw();
void hkbInternal_hksi_lua_pushlstring(void*, const char*, uint64_t);
}

int hkbInternal_hks_debug_getupvalue(lua_State* s)
{
    hkbInternal_luaL_checktype(s, 1, 5 + 1);
    int n = hkbInternal_luaL_checkinteger(s, 2);
    if (s->m50 < (void*)s->m48)
    {
        if ((0xf & s->m50->m0) == 0xa)
        {
            return 0;
        }
    }
    const char* name = hkbInternal_lua_getupvalue(s, 1, n);
    if (0 != name)
    {
        uint64_t length = strlen(name);
        hkbInternal_hksi_lua_pushlstring(s, name, length);
        Object3* top = (&s->m48)[0];
        auto t1 = (uint8_t*)top;
        TValue* slot = (TValue*)(t1 - 0x20);
        TValue tmp = *(slot + 1);
        slot[1] = slot[0];
        slot[0] = tmp;
        (&s->m48)[0] = top;
        return 2;
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_debug_getupvalue

// @f4 0x141a39ab0  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:322
namespace ns_hkbInternal_hks_debug_setlocal {
namespace hkbInternal {

struct HksObject {
    union {
        struct {
            unsigned int t;
            unsigned int pad;
        };
        long long w;
    };
    long long v;
};

struct lua_Debug {
    char data[0x250];
};

struct lua_State {
    char m_pad0[0x48];
    HksObject* m_top;
    HksObject* m_base;
};

int luaL_checkinteger(lua_State* s, int narg);
void luaL_checkany(lua_State* s, int narg);
int luaL_argerror(lua_State* s, int narg, const char* extramsg);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
int lua_getstack(lua_State* s, int level, lua_Debug* ar);
const char* lua_setlocal(lua_State* s, lua_Debug* ar, int n);

namespace hks {

// src: PC_PDB_2019 0x141a39ab0
int debug_setlocal(lua_State* s)
{
    lua_Debug ar;
    size_t len = (size_t)-1;
    HksObject* first = s->m_base;
    int type;
    if (first >= s->m_top) {
        type = -1;
    } else {
        int t = first->t & 0xf;
        type = ((unsigned)(t - 9) > 1) ? t : 6;
    }
    int arg = (type == 8);
    lua_State* L1;
    if (arg) {
        L1 = 0;
        if (first < s->m_top && (first->t & 0xf) == 8)
            L1 = (lua_State*)first->v;
    } else {
        L1 = s;
    }
    int level = luaL_checkinteger(s, arg + 1);
    int nvar = luaL_checkinteger(s, arg + 2);
    luaL_checkany(s, arg + 3);
    if (level < 0)
        return 0;
    if (!lua_getstack(L1, level, &ar))
        luaL_argerror(s, arg + 1, "(level out of range)");
    if (s != L1) {
        HksObject* src = s->m_top;
        HksObject* dst = L1->m_top;
        dst->w = src[-1].w;
        dst->v = src[-1].v;
        L1->m_top += 1;
        s->m_top -= 1;
    }
    const char* name = lua_setlocal(L1, &ar, nvar);
    if (!name) {
        L1->m_top -= 1;
        return 0;
    }
    do {
        ++len;
    } while (name[len]);
    hksi_lua_pushlstring(s, name, len);
    return 1;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_debug_setlocal

// @f4 0x141a39c10  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:370
namespace ns_hkbInternal_hks_debug_setmetatable {
namespace hkbInternal {

struct HksObject {
    unsigned int t;
    unsigned int pad4;
    int v;
    int padc;
};

struct lua_State {
    char pad0[0x48];
    HksObject* top;
    HksObject* base;
};

void luaL_checkany(lua_State* L, int narg);
void luaL_argcheck(lua_State* L, int cond, int numarg, const char* extramsg);
int hks_obj_setmetatable(lua_State* L, const HksObject* obj, const HksObject* mt);

static __forceinline bool hks_is_nil(const lua_State* L, int idx) {
    const HksObject* o = L->base + (idx - 1);
    return o < L->top && (o->t & 0xf) == 0;
}

static __forceinline bool hks_is_table(const lua_State* L, int idx) {
    const HksObject* o = L->base + (idx - 1);
    if (o < L->top) {
        unsigned int t = o->t & 0xf;
        if (t == 5 || t == 0xc) {
            return true;
        }
    }
    return false;
}

static __forceinline bool hks_is_struct(const lua_State* L, int idx) {
    const HksObject* o = L->base + (idx - 1);
    return o < L->top && (o->t & 0xf) == 0xc;
}

namespace hks {

// src: PC_PDB_2019 0x141a39c10
int debug_setmetatable(lua_State* s)
{
    luaL_checkany(s, 1);
    luaL_argcheck(s, hks_is_nil(s, 2) || hks_is_table(s, 2) || hks_is_struct(s, 2), 2, "nil, table or struct expected");

    HksObject* newTop = s->base + 2;
    for (HksObject* p = s->top; p < newTop; ++p) {
        p->t = 0;
    }
    s->top = newTop;

    if (s->base < s->top) {
        hks_obj_setmetatable(s, s->base, s->top - 1);
        s->top--;
    }

    HksObject* top = s->top;
    top->v = 1;
    top->t = 1;
    s->top = top + 1;
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_debug_setmetatable

// @f4 0x141a39cf0  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:383
namespace ns_hkbInternal_hks_debug_setupvalue {
struct lua_State;
struct Object2;
struct Object3;
struct Object4;

struct lua_State
{
    uint8_t pad0[0x48];
    Object4* m48;
    Object2* m50;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x2c];
    unsigned char m30;
};

struct Object3
{
    int m0;
};

struct Object4
{
    int m0;
    uint8_t pad4[0xc];
    unsigned char m10;
};

const char* hkbInternal_lua_setupvalue(void*, int, int);
void* hkbInternal_luaL_checkany(void*, int);
int hkbInternal_luaL_checkinteger(void*, int);
void* hkbInternal_luaL_checktype(void*, int, int);
void* hkbInternal_hksi_lua_pushlstring(void*, const char*, size_t);

int hkbInternal_hks_debug_setupvalue(lua_State* s)
{
    hkbInternal_luaL_checktype(s, 1, 1 + 5);
    int result2 = hkbInternal_luaL_checkinteger(s, 2);
    hkbInternal_luaL_checkany(s, 3);
    void* value7 = &s->m50->m30;
    if (s->m48 < (void*)&s->m50->m30)
    {
        void* value4 = s->m48;
        void* value5 = &s->m50->m30;
        Object3* cur = (Object3*)value4;
        do
        {
            cur->m0 = 0;
            cur = (Object3*)((uint8_t*)cur + 0x10);
        } while (((void*)(cur)) < value5);
        value7 = value5;
    }
    Object2* value8 = s->m50;
    s->m48 = (Object4*)value7;
    if (value8 < value7)
    {
        if ((value8->m0 & 0xf) == 0xa)
        {
            return 0;
        }
    }
    const char* result4 = hkbInternal_lua_setupvalue(s, 1, result2);
    if (result4 == 0)
    {
        Object4* value10 = s->m48;
        value10->m0 = 0;
        s->m48 = (Object4*)((uint8_t*)value10 + 0x10);
    }
    else
    {
        hkbInternal_hksi_lua_pushlstring(s, result4, strlen(result4));
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_debug_setupvalue

// @f4 0x141a39dd0  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:401
namespace ns_hkbInternal_hks_debug_traceback {
namespace hkbInternal {

// Script value slot (16 bytes): type tag in the low nibble of the first word.
struct HksObject {
    uint32_t type;
    uint64_t value;
};

struct lua_State {
    char header[0x48];
    HksObject* top;
    HksObject* base;
};

int luaL_optinteger(lua_State* L, int narg, int def);
HksObject hks_obj_newlstringhashed(lua_State* L, const char* str, size_t len, uint32_t hash);
void hks_traceback(lua_State* L, lua_State* L1, int msg, int level);
void lua_concat(lua_State* L, int n);

extern const char str_empty_12[];

// src: PC_PDB_2019 0x141a39dd0
int debug_traceback(lua_State* s)
{
    lua_State* L1 = s;
    HksObject* first = s->base;
    int firstType = first < s->top ? (int)(first->type & 0xf) : -1;
    if (firstType == 8) {
        L1 = (s->base < s->top && (s->base->type & 0xf) == 8) ? (lua_State*)s->base->value : 0;
        HksObject* top = s->top;
        int n = -(int)(top - s->base);
        for (int i = n; i < 0; i++)
            top[i] = top[i + 1];
        s->top = top - 1;
    }
    if (s->base < s->top && (unsigned)((s->base->type & 0xf) - 9) <= 1) {
        HksObject* end = s->base + 1;
        HksObject* top = s->top;
        while (top < end) {
            top->type = 0;
            top++;
        }
        s->top = end;
        return 1;
    }
    int level = luaL_optinteger(s, 2, s == L1);
    HksObject* top = s->top;
    HksObject* base = s->base;
    if (base < top && (unsigned)((base->type & 0xf) - 3) <= 1) {
        HksObject* end = s->base + 1;
        while (top < end) {
            top->type = 0;
            top++;
        }
        s->top = end;
        HksObject str = hks_obj_newlstringhashed(s, str_empty_12, 1, 0x6b36abba);
        HksObject* slot = s->top;
        *slot = str;
        s->top = slot + 1;
        hks_traceback(s, L1, level, 10);
        lua_concat(s, 3);
    } else {
        hks_traceback(s, L1, level, 10);
    }
    return 1;
}

}
}   // namespace ns_hkbInternal_hks_debug_traceback

// @f4 0x141a39f90  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:642
namespace ns_hkbInternal_hks_inspectPrintConstant {
struct Object;
struct Object2;
struct lua_State;
struct Object4;
struct Object5;

struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    uint64_t m8;
};

struct Object2
{
    uint64_t m8;
    uint64_t m14;
};

struct lua_State
{
    uint64_t m0;
    uint64_t m8;
    uint8_t pad10[0x38];
    uint64_t m48;
    uint64_t m50;
};

struct Object4
{
    uint32_t m0;
    uint8_t pad4[0x4];
    uint32_t m8;
    uint64_t m10;
};

struct Object5
{
    uint64_t m0;
};

extern char str_empty_41[];
extern char str_nil[];

extern "C" void hkbInternal_hksi_lua_pushlstring(void*, const char*, uint64_t);
extern "C" void hkbInternal_hks_obj_tolstring(void*, void*, uint64_t*);
extern "C" void hkbInternal_hksi_lua_pushfstring(void*, const char*, ...);

void hkbInternal_hks_inspectPrintConstant(lua_State* s, Object* k, unsigned __int64& sc)
{
    uint32_t type = *(uint32_t*)k & 0xf;
    if (type == 0)
    {
        hkbInternal_hksi_lua_pushlstring(s, str_nil, 3);
        ++sc;
        return;
    }
    if (type == 3)
    {
        uint32_t value = *(uint32_t*)((uint8_t*)k + 8);
        Object4* obj = *(Object4**)((uint8_t*)s + 0x48);
        obj->m8 = value;
        obj->m0 = 3;
        Object4* end = (Object4*)((uint8_t*)obj + 0x10);
        *(Object4**)((uint8_t*)s + 0x48) = end;
        Object4* begin = (Object4*)((uint8_t*)end - 0x10);
        if ((uint8_t*)begin >= *(uint8_t**)((uint8_t*)s + 0x50))
            hkbInternal_hks_obj_tolstring(s, begin, 0);
        ++sc;
        return;
    }
    if (type == 4)
    {
        Object2* str = *(Object2**)((uint8_t*)k + 8);
        uint64_t len = *(uint64_t*)((uint8_t*)str + 8) & 0x3fffffffffffffff;
        if (len <= 8)
        {
            hkbInternal_hksi_lua_pushfstring(s, "'%s'", k->m8 + 0x14);
            ++sc;
            return;
        }
        hkbInternal_hksi_lua_pushlstring(s, str_empty_41, 1);
        ++sc;
        hkbInternal_hksi_lua_pushlstring(s, (char*)k->m8 + 0x14, 8);
        ++sc;
        hkbInternal_hksi_lua_pushlstring(s, "...'", 4);
        ++sc;
        return;
    }
    if (type == 1)
    {
        if (*(uint32_t*)((uint8_t*)k + 8) != 0)
            hkbInternal_hksi_lua_pushlstring(s, "true", 4);
        else
            hkbInternal_hksi_lua_pushlstring(s, "false", 5);
        ++sc;
        return;
    }
    if (type == 2)
    {
        hkbInternal_hksi_lua_pushfstring(s, "LightUserData: %x", *(void**)((uint8_t*)k + 8));
    }
}
}   // namespace ns_hkbInternal_hks_inspectPrintConstant

// @f4 0x141a3a140  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:708
namespace ns_hkbInternal_hks_inspectPrintKBx {
namespace hkbInternal {

struct lua_State;
const char* hksi_lua_pushfstring(lua_State* L, const char* fmt, ...);

namespace hks {

struct HksValue { uint64_t a; uint64_t b; };

struct Proto
{
    char pad00[0x30];
    HksValue* constants;        // 0x30
};

}

}

void hkbInternal_hks_inspectPrintConstant(hkbInternal::lua_State* s, hkbInternal::hks::HksValue value, uint64_t* sc);

// src: PC_PDB_2019 0x141a3a140
void hkbInternal_hks_inspectPrintKBx(hkbInternal::lua_State* s, hkbInternal::hks::Proto* m, uint32_t val, unsigned __int64& sc)
{
    hkbInternal::hksi_lua_pushfstring(s, ", K(%d)#", val);
    ++sc;
    hkbInternal_hks_inspectPrintConstant(s, m->constants[val], &sc);
}
}   // namespace ns_hkbInternal_hks_inspectPrintKBx

// @f4 0x141a3a1b0  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:716
namespace ns_hkbInternal_hks_inspectPrintRK {
namespace hkbInternal {
struct lua_State;
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
const char* hksi_lua_pushfstring(lua_State* s, const char* fmt, ...);

namespace hks {
struct HkValue { uint64_t lo; uint64_t hi; };
struct HkStack { uint8_t pad[0x30]; HkValue* values; };
}
}

extern char str_empty_24[];
extern char str_K_d[];
extern char str_R_d[];

void hkbInternal_hks_inspectPrintConstant(hkbInternal::lua_State* s, hkbInternal::hks::HkValue value, size_t* sc);

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a3a1b0
void inspectPrintRK(lua_State* s, HkStack* m, uint32_t val, unsigned __int64& sc)
{
    hksi_lua_pushlstring(s, str_empty_24, 2);
    ++sc;

    if (val >= 0x100)
    {
        hksi_lua_pushfstring(s, str_K_d, (uint8_t)val);
        ++sc;

        hkbInternal_hks_inspectPrintConstant(s, m->values[(uint8_t)val], &sc);
    }
    else
    {
        hksi_lua_pushfstring(s, str_R_d, val);
        ++sc;
    }
}

}}
}   // namespace ns_hkbInternal_hks_inspectPrintRK

// @f4 0x141a3a940  Havok/script/vm/virtualmachine/lib/lib-havokscript.cpp:38
namespace ns_hkbInternal_hks_compiler_settings {
struct lua_State;
struct HksGlobal;

struct lua_State
{
    uint8_t pad0[0x10];
    HksGlobal* m10;
};

struct HksGlobal
{
    uint8_t pad0[0x558];
    int m558;
    uint8_t pad55c[0xc];
    int m568;
    uint8_t pad56c[0x4];
    int m570;
};

extern unsigned char s_options[];
extern unsigned char s_actions[];
extern unsigned char str_Attempt_to_change_bytecode_sharing_setti[];
int hkbInternal_luaL_checkoption(void*, int, int, void*);
int hkbInternal_luaL_error(void*, const char*, ...);

int hkbInternal_hks_compiler_settings(lua_State* s)
{
    int result = hkbInternal_luaL_checkoption(s, 1, 0, s_options);
    int result2 = hkbInternal_luaL_checkoption(s, 2, 0, s_actions);
    if (((unsigned int)(result - 2)) > 2)
    {
        switch (result)
        {
        case 0:
            s->m10->m558 = result2;
            break;
        case 1:
            s->m10->m568 = result2;
            break;
        case 2:
            s->m10->m570 = 1;
            break;
        case 3:
            s->m10->m570 = 2;
            break;
        case 4:
            s->m10->m570 = result - 4;
            break;
        default:
            return 0;
        }
        return 0;
    }
    return hkbInternal_luaL_error(s, (const char*)str_Attempt_to_change_bytecode_sharing_setti);
}
}   // namespace ns_hkbInternal_hks_compiler_settings

// @f4 0x141a3aa40  Havok/script/vm/virtualmachine/lib/lib-havokscript.cpp:76
namespace ns_hkbInternal_hks_set_garbage_collector_weights {
// Havok Script (hks) gc library: setgcweights, reads a { name = weight } table into HksGcWeights.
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
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    namespace hks
    {
        struct HksGcWeights
        {
            int32_t m_weights[12];   // 0x30 bytes

            void initialize();
        };
    }

    enum { LUA_TNIL = 0 };

    void hksL_checktable(lua_State* L, int narg);
    void hks_obj_next(lua_State* L, const HksObject* t, HksObject* key, HksObject* value);
    int hks_obj_isnumber(lua_State* L, const HksObject* o);
    float hks_obj_tonumber(lua_State* L, const HksObject* o);
    int luaL_checkoption(lua_State* L, int narg, const char* def, const char* const lst[]);
    int luaL_error(lua_State* L, const char* fmt, ...);
    void hks_setgcweights(lua_State* L, const hks::HksGcWeights& weights);

    __forceinline void hksi_lua_pushnil(lua_State* L)
    {
        HksObject* top = L->m_top;
        top++->t = LUA_TNIL;
        L->m_top = top;
    }

    // the next key/value pair of the table at a negative index, after the key on top
    __forceinline int hksi_lua_next(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        hks_obj_next(L, top + idx, top - 1, top);
        L->m_top = top + 1;
        if ((top[-1].t & 0xf) == LUA_TNIL)
        {
            L->m_top -= 2;
            return 0;
        }
        return 1;
    }

    __forceinline int hksi_lua_isnumber(lua_State* L, int idx)
    {
        const HksObject* o = L->m_top + idx;
        if (o < L->m_base)
            return 0;
        return hks_obj_isnumber(L, o);
    }

    __forceinline float hksi_lua_tonumber(lua_State* L, int idx)
    {
        const HksObject* o = L->m_top + idx;
        if (o < L->m_base)
            return 0.0f;
        return hks_obj_tonumber(L, o);
    }

    __forceinline int hksi_lua_tointeger(lua_State* L, int idx)
    {
        const HksObject* o = L->m_top + idx;
        if (o < L->m_base)
            return 0;
        return (int)hks_obj_tonumber(L, o);
    }
}

extern const char* const hkbInternal_hks_hksGcWeightNames[];   // the weight names
extern const int hkbInternal_hks_hksGcWeightMembers[];           // each weight's byte offset in HksGcWeights
extern const char str_Empty_table_provided_to_setgcweights[];          // "Empty table provided to setgcweights"
extern const char str_The_provided_weight_for_s_is_not_a_posit[];          // the bad-weight error format

// src: PC_PDB_2019 0x141a3aa40
int hkbInternal_hks_set_garbage_collector_weights(hkbInternal::lua_State* s)   // setgcweights
{
    using namespace hkbInternal;
    hksL_checktable(s, -1);
    hks::HksGcWeights weights;
    weights.initialize();
    hksi_lua_pushnil(s);   // first key
    if (!hksi_lua_next(s, -2))
        luaL_error(s, str_Empty_table_provided_to_setgcweights);
    do
    {
        int opt = luaL_checkoption(s, -2, 0, hkbInternal_hks_hksGcWeightNames);
        if (!hksi_lua_isnumber(s, -1) || !(hksi_lua_tonumber(s, -1) >= 0.0f))
            luaL_error(s, str_The_provided_weight_for_s_is_not_a_posit, hkbInternal_hks_hksGcWeightNames[opt]);
        *(int*)((char*)&weights + hkbInternal_hks_hksGcWeightMembers[opt]) = hksi_lua_tointeger(s, -1);
        s->m_top -= 1;   // remove value; keep key for next iteration
    } while (hksi_lua_next(s, -2));
    hks_setgcweights(s, weights);
    return 0;
}
}   // namespace ns_hkbInternal_hks_set_garbage_collector_weights

// @f4 0x141a3abc0  Havok/script/vm/virtualmachine/lib/lib-havokscript.cpp:110
namespace ns_hkbInternal_hks_get_garbage_collector_weights {
namespace hkbInternal {
struct HksObject {
    int type;
    union {
        float number;
        void* ptr;
    } value;
};
struct lua_State {
    char reserved[0x48];
    HksObject* top;
};
namespace hks {
struct HksGcWeights {
    int w[12];
};
}
void lua_createtable(lua_State* s, int narr, int nrec);
const hks::HksGcWeights& hks_getgcweights(lua_State* s);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void hks_obj_settable(lua_State* s, const HksObject* t, const HksObject* k, const HksObject* v);
}

extern const char* hkbInternal_hks_hksGcWeightNames[12];
extern int hkbInternal_hks_hksGcWeightMembers[12];

using namespace hkbInternal;

// src: PC_PDB_2019 0x141a3abc0
int hkbInternal_hks_get_garbage_collector_weights(lua_State* s)
{
    hks::HksGcWeights weights;
    lua_createtable(s, 0, 12);
    weights = hks_getgcweights(s);
    for (int i = 0; i < 12; i++) {
        const char* name = hkbInternal_hks_hksGcWeightNames[i];
        if (!name) {
            HksObject* nil = s->top;
            nil->type = 0;
            s->top = nil + 1;
        } else {
            hksi_lua_pushlstring(s, name, strlen(name));
        }
        int offset = hkbInternal_hks_hksGcWeightMembers[i];
        HksObject* value = s->top;
        value->type = 3;
        value->value.number = (float)*(const int*)((const char*)&weights + offset);
        HksObject* top = value + 1;
        s->top = top;
        hks_obj_settable(s, top - 3, top - 2, top - 1);
        s->top -= 2;
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_get_garbage_collector_weights

// @f4 0x141a3ad10  Havok/script/vm/virtualmachine/lib/lib-io.h:19
namespace ns_hkbInternal_hks_pushstrerror {
extern "C" __declspec(dllimport) int* __cdecl _errno(void);
extern "C" __declspec(dllimport) int __cdecl strerror_s(char*, size_t, int);

extern const char str_s_s_4[];

const char* hkbInternal_lua_pushfstring(void* state, const char* format, ...);
void hkbInternal_hksi_lua_pushlstring(void* state, const char* value, size_t length);

struct ErrorSlot {
    uint32_t kind;
    uint32_t pad0c;
    float value;
};

struct lua_State {
    char pad00[0x48];
    ErrorSlot* next;
};

// src: PC_PDB_2019 0x141a3ad10
void hkbInternal__hks__pushstrerror(lua_State* s, const char* filename)
{
    char message[0x50];
    int err = *_errno();
    strerror_s(message, 0x50, err);

    if (filename)
        hkbInternal_lua_pushfstring(s, str_s_s_4, filename, message);
    else
        hkbInternal_hksi_lua_pushlstring(s, message, strlen(message));

    ErrorSlot* slot = s->next;
    slot->kind = 3;
    slot->value = static_cast<float>(err);
    s->next = reinterpret_cast<ErrorSlot*>(reinterpret_cast<char*>(slot) + 0x10);
}
}   // namespace ns_hkbInternal_hks_pushstrerror

// @f4 0x141a3adc0  Havok/script/vm/virtualmachine/lib/lib-io.cpp:61
namespace ns_hkbInternal_hks_createFileHandle {
namespace hkbInternal {
    typedef struct {
        uint64_t a;
        uint64_t b;
    } HksObject;

    typedef struct {
        char pad0[0x48];
        HksObject* top;
        HksObject* base;
    } lua_State;

    void* lua_newuserdata(lua_State* s, size_t size);
    void luaL_getmetatable(lua_State* s, const char* name);
    int hks_obj_setmetatable(lua_State* s, const HksObject* obj, const HksObject* mt);

    namespace hks {
        typedef struct {
            void* f;
            int type;
        } FileHandle;

        // src: PC_PDB_2019 0x141a3adc0
        void createFileHandle(lua_State* s, void* f, int type)
        {
            FileHandle* h = (FileHandle*)lua_newuserdata(s, sizeof(FileHandle));
            h->f = f;
            h->type = type;
            luaL_getmetatable(s, "FILE*");
            HksObject* top = s->top;
            HksObject* obj = top - 2;
            if (obj >= s->base) {
                hks_obj_setmetatable(s, obj, top - 1);
                s->top--;
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_createFileHandle

// @f4 0x141a3ae30  Havok/script/vm/virtualmachine/lib/lib-io.cpp:70
namespace ns_hkbInternal_hks_setDefaultFile {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct lua_State;

    struct HksObject
    {
        uint32_t type;
        uint8_t unknown004[4];
        void* value;
    };

    void hks_obj_rawseti(lua_State* state, HksObject const* table, int index, HksObject const* value);
}

void hkbInternal_hks_createFileHandle(void* object, void* source, uint32_t value);

struct Allocator
{
    uint8_t unknown000[0x18];
    void* value;
};

struct lua_State
{
    uint8_t unknown000[0x48];
    hkbInternal::HksObject* stackTop;
    Allocator** allocators;
    uint8_t unknown058[0x80 - 0x58];
    hkbInternal::HksObject table;
};

void hkbInternal_hks_setDefaultFile(lua_State* s, void* f, int index, int extra)
{
    if (f != NULL)
    {
        hkbInternal_hks_createFileHandle(s, f, extra);
    }

    hkbInternal::HksObject* slot = s->stackTop;
    *slot++ = *(slot - 1);
    s->stackTop = slot;

    Allocator* allocator = s->allocators[-1];
    void* tableValue = allocator->value;
    s->table.type = 5;
    s->table.value = tableValue;

    hkbInternal::hks_obj_rawseti(
        (hkbInternal::lua_State*)s,
        &s->table,
        (int)index,
        slot - 1);

    s->stackTop -= 1;
}
}   // namespace ns_hkbInternal_hks_setDefaultFile

// @f4 0x141a3aeb0  Havok/script/vm/virtualmachine/lib/lib-io.cpp:80
namespace ns_hkbInternal_hks_getDefaultFile {
namespace hkbInternal {
struct HksEnvOwner {
    void* link0;
    void* link1;
    void* link2;
    void* env;
};

struct HksLightValue {
    void* file;
};

struct HksUserData {
    void* link0;
    void* link1;
    void* link2;
    void* link3;
    char bytes[8];
};

union HksValue {
    void* raw;
    HksEnvOwner* owner;
    HksLightValue* light;
    HksUserData* userData;
};

struct HksObject {
    unsigned int type;
    HksValue value;
};

struct lua_State {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void* reserved4;
    void* reserved5;
    void* reserved6;
    void* reserved7;
    void* reserved8;
    HksObject* top;
    HksObject* base;
    void* reserved10;
    void* reserved11;
    void* reserved12;
    void* reserved13;
    void* reserved14;
    HksObject scratch;
};

void hks_obj_rawgeti(lua_State* s, const HksObject* table, int index, HksObject* out);

namespace hks {
// src: PC_PDB_2019 0x141a3aeb0
void* getDefaultFile(lua_State* s, int index)
{
    HksObject* slot = s->top;
    s->scratch.value.raw = s->base[-1].value.owner->env;
    s->scratch.type = 5;
    hks_obj_rawgeti(s, &s->scratch, index, slot);
    s->top = slot + 1;
    HksObject* result = s->top - 1;
    if (result >= s->base) {
        unsigned int kind = result->type & 0xf;
        void** location;
        if (kind == 7)
            location = reinterpret_cast<void**>(result->value.userData->bytes);
        else if (kind == 2)
            location = &result->value.light->file;
        else
            location = nullptr;
        return *location;
    }
    void** missing = nullptr;
    return *missing;
}
}
}
}   // namespace ns_hkbInternal_hks_getDefaultFile

// @f4 0x141a3af50  Havok/script/vm/virtualmachine/lib/lib-io.cpp:91
namespace ns_hkbInternal_hks_write_file {
// src: PC_PDB_2019 0x141a3af50

namespace hkbInternal
{
struct HksFile;

struct HksObject
{
    int32_t t;
    int32_t pad04;
    int32_t v;
    int32_t pad0c;
};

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
    HksObject* top;
};

int luaL_error(lua_State* s, const char* fmt, ...);
void hksf_clearerr(HksFile* f);
const char* luaL_checklstring(lua_State* s, int numArg, size_t* l);
}

size_t hkbInternal_hksf_fwrite(const void* ptr, size_t size, size_t count, hkbInternal::HksFile* f);
void hkbInternal_hks_pushstrerror(hkbInternal::lua_State* s, int err);

namespace hkbInternal
{
namespace hks
{
int write_file(lua_State* s, HksFile* f, int index1, int index2)
{
    size_t expected = 0;
    size_t written = 0;
    int result;

    if (f == nullptr)
    {
        result = luaL_error(s, "can't write to a closed file");
    }
    else
    {
        hksf_clearerr(f);

        for (int index = index1; index <= index2; ++index)
        {
            size_t len = 0;
            const char* str = luaL_checklstring(s, index, &len);
            expected += len;
            written += hkbInternal_hksf_fwrite(str, 1, len, f);
        }

        if (expected == written)
        {
            HksObject* slot = s->top;
            slot->v = 1;
            slot->t = 1;
            s->top = slot + 1;
            result = 1;
        }
        else
        {
            HksObject* slot = s->top;
            slot->t = 0;
            s->top = slot + 1;
            hkbInternal_hks_pushstrerror(s, 0);
            result = 3;
        }
    }

    return result;
}
}
}
}   // namespace ns_hkbInternal_hks_write_file

// @f4 0x141a3b040  Havok/script/vm/virtualmachine/lib/lib-io.cpp:121
namespace ns_hkbInternal_hks_io_write_file {
extern uint64_t hkbInternal_luaL_checkudata(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_write_file(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_io_write_file(int64_t s)
{
  uint64_t *checkudata;

  checkudata = (uint64_t *)hkbInternal_luaL_checkudata((uint64_t)(s), (uint64_t)(1), (uint64_t)("FILE*"));
  hkbInternal_hks_write_file((uint64_t)(s), (uint64_t)(*checkudata), (uint64_t)(2), (uint64_t)((*(int64_t *)(s + 0x48) - *(int64_t *)(s + 0x50)) >> 4));
  return;
}
}   // namespace ns_hkbInternal_hks_io_write_file

// @f4 0x141a3b090  Havok/script/vm/virtualmachine/lib/lib-io.cpp:127
namespace ns_hkbInternal_hks_io_write {
struct lua_State
{
    uint64_t m_flags;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    int64_t end;
    int64_t begin;
};

void* hkbInternal_hks_getDefaultFile(lua_State* self, int mode);
void hkbInternal_hks_write_file(lua_State* self, void* item, int index, int count);

void hkbInternal_hks_io_write(lua_State* s)
{
    void* item = hkbInternal_hks_getDefaultFile(s, 2);
    int count = (int)((s->end - s->begin) >> 4) - 1;
    hkbInternal_hks_write_file(s, item, 1, count);
}
}   // namespace ns_hkbInternal_hks_io_write

// @f4 0x141a3b0d0  Havok/script/vm/virtualmachine/lib/lib-io.cpp:133
namespace ns_hkbInternal_hks_io_flush_file {
struct Object;

struct Object
{
    void* m0; // +0x0
};

Object* hkbInternal_luaL_checkudata(void*, int, const char*);
void hkbInternal_hksf_fflush(void*);

int hkbInternal_hks_io_flush_file(void* s)
{
    hkbInternal_hksf_fflush((hkbInternal_luaL_checkudata(s, 1, "FILE*"))->m0);
    return 0;
}
}   // namespace ns_hkbInternal_hks_io_flush_file

// @f4 0x141a3b100  Havok/script/vm/virtualmachine/lib/lib-io.cpp:140
extern void hkbInternal_hksf_fflush(uint64_t);
extern uint64_t hkbInternal_hks_getDefaultFile(uint64_t, uint64_t);

uint64_t hkbInternal_hks_io_flush(uint64_t s)
{
  uint64_t defaultFile;

  defaultFile = hkbInternal_hks_getDefaultFile((uint64_t)(s), (uint64_t)(2));
  hkbInternal_hksf_fflush((uint64_t)(defaultFile));
  return 0;
}

// @f4 0x141a3b130  Havok/script/vm/virtualmachine/lib/lib-io.cpp:147
namespace ns_hkbInternal_hks_io_close_file {
namespace hkbInternal {

struct HksObject {
    int t;
    int pad;
    int v;
    int pad2;
};

struct lua_State {
    char pad[0x48];
    HksObject* top;
};

struct HksFile;

struct HksFileSlot {
    HksFile* file;
    int kind;
};

void* luaL_checkudata(lua_State* s, int ud, const char* tname);
int luaL_error(lua_State* s, const char* fmt, ...);
int hksf_feof(HksFile* f);
int hksf_fclose(HksFile* f, bool b);
void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 len);

namespace hks {

extern "C" void hkbInternal_hks_pushstrerror(lua_State* s, int err);

// src: PC_PDB_2019 0x141a3b130
int io_close_file(lua_State* s) {
    HksFileSlot* slot = static_cast<HksFileSlot*>(luaL_checkudata(s, 1, "FILE*"));
    int res = 0;
    HksFile* f = slot->file;
    if (!f) {
        return luaL_error(s, "try to close a closed file");
    }
    switch (slot->kind) {
    case 0:
        res = hksf_fclose(f, true);
        break;
    case 1:
        res = hksf_feof(f);
        break;
    case 2: {
        HksObject* top = s->top;
        top->t = 0;
        s->top = top + 1;
        hksi_lua_pushlstring(s, "Cannot close std file.", 22);
        return 2;
    }
    case 3:
        res = hksf_fclose(f, true);
        break;
    }
    slot->file = 0;
    if (res == -1) {
        HksObject* top = s->top;
        top->t = 0;
        s->top = top + 1;
        hkbInternal_hks_pushstrerror(s, 0);
        return 3;
    }
    HksObject* top = s->top;
    top->v = 1;
    top->t = 1;
    s->top = top + 1;
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_io_close_file

// @f4 0x141a3b240  Havok/script/vm/virtualmachine/lib/lib-io.cpp:195
namespace ns_hkbInternal_hks_io_close {
struct HksObject
{
	uint64_t type;   // 00
	uint64_t value;  // 08
};

// src: reasoned - Havok script VM state: makes sure the value stack has room, then continues with the next step.
struct lua_State
{
	void hkbInternal_hks_getDefaultFile(int32_t a_slots);
	void hkbInternal_hks_io_close_file();
	void hkbInternal_hks_io_close();

	uint8_t unk00[0x48];
	HksObject* top;   // 48
	HksObject* base;  // 50
};

void lua_State::hkbInternal_hks_io_close()
{
	const int32_t count = static_cast<int32_t>(top - base);
	if (count == 0)
		hkbInternal_hks_getDefaultFile(count + 2);
	hkbInternal_hks_io_close_file();
}
}   // namespace ns_hkbInternal_hks_io_close

// @f4 0x141a3b280  Havok/script/vm/virtualmachine/lib/lib-io.cpp:204
namespace ns_hkbInternal_hks_io_gc {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};

Object* hkbInternal_luaL_checkudata(void*, int, const char*);
void hkbInternal_hksf_fclose(void*, int);
void hkbInternal_hks_io_close_file(void*);

int hkbInternal_hks_io_gc(void* s)
{
    Object* result = hkbInternal_luaL_checkudata(s, 1, "FILE*");
    if (result->m0 != 0)
    {
        if (result->m8 == 2)
        {
            hkbInternal_hksf_fclose(result->m0, 0);
            return 0;
        }
        hkbInternal_hks_io_close_file(s);
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_io_gc

// @f4 0x141a3b2d0  Havok/script/vm/virtualmachine/lib/lib-io.cpp:223
namespace ns_hkbInternal_hks_io_readline {
namespace hkbInternal
{
union HksValue
{
    void* ptr;
    int b;
    float n;
};

struct HksObject
{
    unsigned t;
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

struct HksGlobal;

// Call stack: 0x30 bytes, not used here.
struct CallStack
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
};

struct HksFile;
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

enum { TNIL = 0 };
enum { LUAL_BUFFERSIZE = 512 };

// Size from the caller's frame; field names guessed (only the first one is used, by luaL_addsize).
struct luaL_Buffer
{
    char* p;
    uint64_t uiUnknown08;   // meaning unknown
    lua_State* L;           // guessed
    char buffer[LUAL_BUFFERSIZE];   // the line buffer handed to the reader
    uint64_t uiUnknown218;  // meaning unknown
};

void luaL_buffinit(lua_State* s, luaL_Buffer* b);                  // src: PC_PDB_2019 0x141a0f540
char* luaL_prepbuffer(luaL_Buffer* b);   // luaL_prepbuffer; the stock map gives this address the name luaL_pushresult
void luaL_addsize(luaL_Buffer* b, size_t n);                       // src: PC_PDB_2019 0x141a0f260
void luaL_pushresult(luaL_Buffer* b);   // luaL_pushresult (unnamed in the map)
size_t hks_obj_objlen(lua_State* s, const HksObject* o);           // src: PC_PDB_2019 0x141a0ba90

// src: PC_PDB_2019 0x141a56580 (body equal to the game out-of-line copy)
inline void lua_settop(lua_State* s, int idx)
{
    if (idx >= 0)
    {
        HksObject* newTop = s->m_apistack.base + idx;
        for (HksObject* o = s->m_apistack.top; o < newTop; o += 1)
            o->t = TNIL;
        s->m_apistack.top = newTop;
    }
    else
    {
        s->m_apistack.top += idx + 1;
    }
}

namespace hks
{
char* hkbInternal_hksf_fgets(char* buffer, int size, HksFile* f);   // reads one line from the file (fgets)

// src: PC_PDB_2019 0x141a3b2d0
int io_readline(lua_State* s, HksFile* f)
{
    luaL_Buffer b;
    luaL_buffinit(s, &b);
    char* p = luaL_prepbuffer(&b);
    while (hkbInternal_hksf_fgets(p, LUAL_BUFFERSIZE, f) != 0)
    {
        size_t l = strlen(p);
        if (l >= 1 && p[l - 1] == '\n')
        {
            luaL_addsize(&b, l - 1);
            luaL_pushresult(&b);
            return 0;
        }
        luaL_addsize(&b, l);
        p = luaL_prepbuffer(&b);
    }
    luaL_pushresult(&b);
    const HksObject* top = s->m_apistack.top - 1;
    if (top >= s->m_apistack.base && hks_obj_objlen(s, top) != 0)
        return 0;
    lua_settop(s, -2);
    HksObject* slot = (&s->m_apistack.top)[0];
    slot->t = TNIL;
    (&s->m_apistack.top)[0] = 1 + slot;
    return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_io_readline

// @f4 0x141a3b3f0  Havok/script/vm/virtualmachine/lib/lib-io.cpp:256
namespace ns_hkbInternal_hks_io_readnchar {
// src: PC_PDB_2019 0x141a3b3f0
namespace hkbInternal {
struct lua_State;
struct HksFile;
struct luaL_Buffer { char* cursor; int level; lua_State* state; char buffer[512]; };
void luaL_buffinit(lua_State*, luaL_Buffer*);
char* luaL_prepbuffer(luaL_Buffer*);
size_t hksf_fread(void*, size_t, size_t, HksFile*);
void luaL_addsize(luaL_Buffer*,size_t);
void luaL_pushresult(luaL_Buffer*);
namespace hks {
void io_readnchar(lua_State* s,HksFile* f,size_t nchar) {
    size_t chunk = 512;
    size_t read;
    luaL_Buffer b;
    luaL_buffinit(s,&b);
    do {
        char* out = luaL_prepbuffer(&b);
        chunk = chunk < nchar ? chunk : nchar;
        read = hksf_fread(out,1,chunk,f);
        luaL_addsize(&b,read);
        nchar -= read;
    } while (nchar && read == chunk);
    luaL_pushresult(&b);
}
}
}
}   // namespace ns_hkbInternal_hks_io_readnchar

// @f4 0x141a3b490  Havok/script/vm/virtualmachine/lib/lib-io.cpp:277
namespace ns_hkbInternal_hks_io_readnumber {
struct lua_State;
struct Object2;

struct lua_State
{
    char pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    float m8; // +0x8
    uint8_t padc[4u];
    unsigned char m10; // +0x10
};

void hkbInternal_hksf_clearerr(void*) throw();
int hkbInternal_hksf_readFloat(void*, void*) throw();
void hkbInternal_hks_io_readnumber(lua_State* s, void* f)
{
    float d;
    hkbInternal_hksf_clearerr(f);
    if (1 == hkbInternal_hksf_readFloat(f, &d))
    {
        Object2* __restrict value = s->m48;
        value->m8 = d;
        s->m48->m0 = 3;
        s->m48 = (Object2*)&value->m10;
        return;
    }
    Object2* __restrict value2 = s->m48;
    s->m48->m0 = 0;
    s->m48 = (Object2*)&value2->m10;
    hkbInternal_hksf_clearerr(f);
}
}   // namespace ns_hkbInternal_hks_io_readnumber

// @f4 0x141a3b510  Havok/script/vm/virtualmachine/lib/lib-io.cpp:295
namespace ns_hkbInternal_hks_io_read_file {
namespace hkbInternal {

struct HksFile;

struct HksObject {
    uint32_t t;
    uint32_t extra;
    uint64_t v;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
};

struct lua_State {
    uint64_t aHeader[9];
    ApiStack m_apistack;
};

void* luaL_checkudata(lua_State* s, int ud, const char* tname);
int luaL_error(lua_State* s, const char* fmt, ...);
const char* luaL_optlstring(lua_State* s, int numArg, const char* def, size_t* l);
int hksi_lua_isnumber(lua_State* s, int idx);
int hksi_lua_tointeger(lua_State* s, int idx);
int hksf_ftell(HksFile* f);
int hksf_ungetc(int c, HksFile* f);
int hksf_fgetc(HksFile* f);
size_t hks_obj_objlen(lua_State* s, const HksObject* obj);

int hksf_ferror(HksFile* f);

static inline int hksi_lua_gettop(lua_State* s) {
    return static_cast<int>(s->m_apistack.top - s->m_apistack.base);
}

static inline void hksi_lua_remove(lua_State* s, int index) {
    HksObject* top = s->m_apistack.top;
    int i = index - 1 - static_cast<int>(top - s->m_apistack.base);
    for (; i < 0; ++i) {
        top[i] = top[i + 1];
    }
    s->m_apistack.top = top - 1;
}

static inline void hksi_lua_pop(lua_State* s, int n) {
    HksObject*& top = s->m_apistack.top;
    top -= n;
}

static inline void hksi_lua_pushnil(lua_State* s) {
    HksObject* top = s->m_apistack.top;
    top->t = 0;
    s->m_apistack.top = top + 1;
}

namespace hks {

void io_readnchar(lua_State* s, HksFile* f, size_t n);
void io_readline(lua_State* s, HksFile* f);
void hkbInternal_hks_io_readnumber(lua_State* s, HksFile* f);

// src: PC_PDB_2019 0x141a3b510
int io_read_file(lua_State* s) {
    HksFile* f = *static_cast<HksFile**>(luaL_checkudata(s, 1, "FILE*"));
    if (!f) {
        return luaL_error(s, "can't read a closed file");
    }

    hksi_lua_remove(s, 1);

    int nargs = hksi_lua_gettop(s);
    if (nargs > 0) {
        for (int i = 1; i <= nargs; ++i) {
            if (hksi_lua_isnumber(s, i)) {
                size_t n = static_cast<size_t>(static_cast<intptr_t>(hksi_lua_tointeger(s, i)));
                hksf_ungetc(hksf_ftell(f), f);
                io_readnchar(s, f, n);
                if (hksf_fgetc(f) != 0) {
                    const HksObject* topObj = s->m_apistack.top - 1;
                    if (topObj < s->m_apistack.base || hks_obj_objlen(s, topObj) == 0) {
                        hksi_lua_pop(s, 1);
                        hksi_lua_pushnil(s);
                    }
                }
            } else {
                const char* p = luaL_optlstring(s, i, "*l", 0);
                if (p[0] != '*') {
                    return luaL_error(s, "wrong argument (\"*l\", \"*a\", \"*n\", number");
                }
                if (p[1] == 'l') {
                    io_readline(s, f);
                } else if (p[1] == 'a') {
                    io_readnchar(s, f, static_cast<size_t>(-1));
                    if (hksf_ferror(f) != 0) {
                        hksi_lua_pop(s, 1);
                        hksi_lua_pushnil(s);
                    }
                } else if (p[1] == 'n') {
                    hkbInternal_hks_io_readnumber(s, f);
                }
            }
        }
        for (int i = 1; i <= nargs; ++i) {
            hksi_lua_remove(s, 1);
        }
    } else {
        io_readline(s, f);
    }

    return hksi_lua_gettop(s);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_io_read_file

// @f4 0x141a3b760  Havok/script/vm/virtualmachine/lib/lib-io.cpp:370
namespace ns_hkbInternal_hks_io_read {
struct lua_State;

extern "C" int hkbInternal_luaL_error(lua_State* s, const char* message, ...);
extern "C" void* hkbInternal_hks_getDefaultFile(lua_State* s, int index);
extern "C" int hkbInternal_hks_io_read_file(lua_State* s);

extern const char str_wrong_1_argument_l_a_n_number[];

namespace hkbInternal
{
namespace hks
{

struct LuaStackValue
{
    uint32_t type;
    uint8_t pad04[4];
    uint64_t value;
};

struct IoState
{
    uint8_t pad00[0x48];
    LuaStackValue* top;
    LuaStackValue* bottom;
};

// src: PC_PDB_2019 0x141a3b760
int io_read(lua_State* s)
{
    IoState* state = (IoState*)s;
    LuaStackValue* top = state->top;
    LuaStackValue* bottom = state->bottom;
    int count = (int)((top - bottom));
    if (count > 0 && bottom < top)
    {
        int type = (int)(bottom->type & 0xf);
        if (type == 7 || type == 2)
            return hkbInternal_luaL_error(s, str_wrong_1_argument_l_a_n_number);
    }

    hkbInternal_hks_getDefaultFile(s, 1);

    LuaStackValue* currentTop = state->top;
    uint64_t* dst = (uint64_t*)currentTop - 2;
    uint64_t saved0 = dst[0];
    uint64_t saved1 = dst[1];
    int64_t remaining = (int64_t)(int)((currentTop - state->bottom));
    if (remaining > 1)
    {
        uint64_t i = (uint64_t)remaining - 1;
        do
        {
            dst[0] = dst[-2];
            dst[1] = dst[-1];
            dst -= 2;
            --i;
        } while (i != 0);
    }

    ((uint64_t*)currentTop)[-(remaining * 2)] = saved0;
    ((uint64_t*)currentTop)[-(remaining * 2) + 1] = saved1;
    state->top = currentTop;
    return hkbInternal_hks_io_read_file(s);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_io_read

// @f4 0x141a3b840  Havok/script/vm/virtualmachine/lib/lib-io.cpp:382
namespace ns_hkbInternal_hks_io_lines_iterator {
// src: PC_PDB_2019 0x141a3b840

namespace hkbInternal {

struct lua_State;

struct HksObject {
    int type;
    int reserved0;
    union {
        float number;
        void* pointer;
    } value;
};

struct HksFile;

struct FileUserData {
    char reserved[0x20];
    HksFile* file;
};

namespace hks {

class ChunkHeader {
public:
    char reserved[0x30];
    HksObject handle;
    HksObject control;
};

}  // namespace hks

struct lua_State {
    char reserved[0x48];
    HksObject* top;
    hks::ChunkHeader** argumentTop;
};

float hks_obj_tonumber(lua_State* L, const HksObject* o);
void hks_obj_gc_write_barrier(lua_State* L, hks::ChunkHeader* chunk, const HksObject* o);
int luaL_error(lua_State* L, const char* fmt, ...);
int hksf_fclose(HksFile* file, bool closeFile);

namespace hks {

int io_readline(lua_State* L, HksFile* file);

inline void lua_pushnumber(lua_State* L, float v)
{
    HksObject* top = L->top;
    top->value.number = v;
    top->type = 3;
    L->top = top + 1;
}

// src: PC_PDB_2019 0x141a3b840
int io_lines_iterator(lua_State* s)
{
    hks::ChunkHeader* chunk = s->argumentTop[-1];
    HksFile** fileSlot;
    const int kind = chunk->handle.type & 0xF;
    if (kind == 7) {
        fileSlot = &((FileUserData*)chunk->handle.value.pointer)->file;
    } else if (kind == 2) {
        fileSlot = (HksFile**)chunk->handle.value.pointer;
    } else {
        fileSlot = 0;
    }
    float index = hks_obj_tonumber(s, &chunk->control);
    HksFile* f = *fileSlot;
    int n = (int)index;
    if (n == -1) {
        return luaL_error(s, "already at the end of the iterator");
    }
    if (!f) {
        return luaL_error(s, "file already closed");
    }
    if (!io_readline(s, f)) {
        return 1;
    }
    if (n != 0) {
        hksf_fclose(f, true);
        *fileSlot = 0;
    }
    lua_pushnumber(s, -1.0f);
    HksObject* result = s->top - 1;
    s->argumentTop[-1]->control = *result;
    hks_obj_gc_write_barrier(s, s->argumentTop[-1], result);
    s->top = result;
    return 1;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_io_lines_iterator

// @f4 0x141a3b950  Havok/script/vm/virtualmachine/lib/lib-io.cpp:411
namespace ns_hkbInternal_hks_io_lines_file {
struct TValue
{
    int32_t tt;
    int32_t pad;
    union
    {
        double d;
        float f;
    } value;
};

struct lua_State
{
    uint8_t pad0[0x48];
    TValue* top;
    TValue* base;
};

void hkbInternal_hks_pushcclosure(lua_State*, int (*)(lua_State*), int, const char*, int, int);
int hkbInternal_hks_io_lines_iterator(lua_State*);

int hkbInternal_hks_io_lines_file(lua_State* s)
{
    TValue* base = s->base;
    TValue* top = s->top;
    *top = *base;
    s->top = top + 1;
    TValue* end = s->base + 1;
    TValue* o = top + 1;
    while (o < end)
    {
        o->tt = 0;
        o = o + 1;
    }
    end->value.f = 0.0f;
    end->tt = 3;
    s->top = end + 1;
    hkbInternal_hks_pushcclosure(s, hkbInternal_hks_io_lines_iterator, 2, "io_lines_iterator", 1, 0);
    return 1;
}
}   // namespace ns_hkbInternal_hks_io_lines_file

// @f4 0x141a3b9e0  Havok/script/vm/virtualmachine/lib/lib-io.cpp:422
namespace ns_hkbInternal_hks_io_lines {
namespace hkbInternal {

struct HksFile;

struct HksObject {
    uint32_t t;
    uint32_t pad;
    union {
        float number;
        uint32_t u32;
        void* ptr;
    } v;
};

struct lua_State {
    uint8_t pad0[0x48];
    HksObject* top;
    HksObject* base;
};

typedef void* (*lua_Alloc)(void*, void*, size_t, size_t);

const char* luaL_checklstring(lua_State* s, int numArg, size_t* l);
HksFile* hksf_fopen(const char* filename, const char* mode, lua_Alloc alloc, void* ud);
const char* hks_obj_tolstring(lua_State* s, HksObject* obj, size_t* l);
void hks_pushcclosure(lua_State* s, int (*fn)(lua_State*), int n, const char* name, int unk1, int unk2);

namespace hks {
void createFileHandle(lua_State* s, void* file, int unk);
int io_lines_iterator(lua_State* s);
int io_lines(lua_State* s);
}

}

extern "C" {
extern const char str_r[];
extern const char str_io_lines_iterator[];
hkbInternal::lua_Alloc hkbInternal_lua_getallocf(hkbInternal::lua_State* s, void** ud);
int hkbInternal_luaL_error(hkbInternal::lua_State* s, const char* fmt);
void hkbInternal_hks_pushstrerror(hkbInternal::lua_State* s, const char* filename);
void hkbInternal_hks_getDefaultFile(hkbInternal::lua_State* s, int idx);
}

// src: PC_PDB_2019 0x141a3b9e0
int hkbInternal::hks::io_lines(lua_State* s) {
    if ((int)(s->top - s->base) > 0) {
        const char* filename;
        HksFile* f;
        {
            void* allocatorUD;
            lua_Alloc alloc = hkbInternal_lua_getallocf(s, &allocatorUD);
            filename = luaL_checklstring(s, 1, 0);
            f = hksf_fopen(filename, str_r, alloc, allocatorUD);
        }
        if (!f) {
            hkbInternal_hks_pushstrerror(s, filename);
            HksObject* obj = s->top - 2;
            const char* msg = (obj < s->base) ? 0 : hks_obj_tolstring(s, obj, 0);
            return hkbInternal_luaL_error(s, msg);
        }
        HksObject* p = s->top;
        HksObject* base = s->base;
        while (p < base) {
            p->t = 0;
            ++p;
        }
        s->top = base;
        createFileHandle(s, f, 0);
        HksObject* top = s->top;
        top->v.number = 1.0f;
        top->t = 3;
        s->top = top + 1;
    } else {
        hkbInternal_hks_getDefaultFile(s, 1);
        HksObject* top = s->top;
        top->v.u32 = 0;
        top->t = 3;
        s->top = top + 1;
    }
    hks_pushcclosure(s, io_lines_iterator, 2, str_io_lines_iterator, 1, 0);
    return 1;
}
}   // namespace ns_hkbInternal_hks_io_lines

// @f4 0x141a3bb50  Havok/script/vm/virtualmachine/lib/lib-io.cpp:451
namespace ns_hkbInternal_hks_io_input_or_output {
namespace hkbInternal
{
struct lua_State;
struct HksFile;

union HksValue
{
    void* ptr;
};

struct HksObject
{
    int t;
    HksValue v;
};

namespace hks
{

class GenericChunkHeader
{
    uint64_t m_flags;
};

class ChunkHeader : public GenericChunkHeader
{
    ChunkHeader* m_next;
};

struct HksGlobal;

class CallStack
{
    struct ActivationRecord;
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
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

void* getDefaultFile(lua_State* s, int index);
}

struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

static_assert(sizeof(HksObject) == 16, "HksObject size");
static_assert(offsetof(lua_State, m_apistack) == 0x48, "API stack");
static_assert(offsetof(hks::ApiStack, base) == 8, "API stack base");

typedef void* (*lua_Alloc)(void* ud, void* ptr, size_t osize, size_t nsize);

lua_Alloc lua_getallocf(lua_State* s, void** allocatorUD);
const char* hks_obj_tolstring(lua_State* L, HksObject* obj, size_t* len);
HksFile* hksf_fopen(const char* filename, const char* mode, lua_Alloc alloc, void* ud);
void* luaL_checkudata(lua_State* L, int narg, const char* tname);
int luaL_error(lua_State* L, const char* fmt, ...);

// src: PC_PDB_2019 hks::pushstrerror
void hkbInternal_hks_pushstrerror(lua_State* L, const char* filename);

// src: PC_PDB_2019 hks::setDefaultFile
void hkbInternal_hks_setDefaultFile(lua_State* L, HksFile* file, int index, bool isStandardFile);

namespace hks
{
// Only nonnegative stack sizes are needed here.
inline void lua_settop(lua_State* s, int count)
{
    HksObject* value = s->m_apistack.top;
    HksObject* newTop = s->m_apistack.base + count;
    for (; value < newTop; ++value)
        value->t = 0;
    s->m_apistack.top = newTop;
}

// src: PC_PDB_2019 0x141a3bb50
int io_input_or_output(lua_State* s, int index, const char* mode)
{
    ApiStack& stack = s->m_apistack;
    HksObject* base = stack.base;

    // Q14: Keep the count, type check and filename lookup as separate
    // read-only views of the stack bound, all before the allocator call.
    int argumentCount;
    {
        HksObject* const* __restrict limit = &s->m_apistack.top;
        argumentCount = static_cast<int>(*limit - base);
    }
    if (argumentCount == 0)
    {
        getDefaultFile(s, index);
        return 1;
    }

    enum { NUMBER = 3, STRING = 4 };
    HksObject* __restrict typeLimit;
    {
        const ApiStack* __restrict api = &stack;
        typeLimit = api->top;
    }
    if (base < typeLimit &&
        ((base->t & 15) == STRING || (base->t & 15) == NUMBER))
    {
        HksObject* filenameLimit;
        {
            HksObject* const* __restrict limit = &stack.top;
            filenameLimit = *limit;
        }
        void* allocatorUD;
        lua_Alloc allocator = lua_getallocf(s, &allocatorUD);
        const char* filename = base >= filenameLimit
            ? 0 : hks_obj_tolstring(s, base, 0);
        HksFile* file = hksf_fopen(filename, mode, allocator, allocatorUD);
        if (file == 0)
        {
            hkbInternal_hks_pushstrerror(s, filename);
            HksObject* errorObject = s->m_apistack.top - 2;
            const char* error = errorObject >= s->m_apistack.base
                ? hks_obj_tolstring(s, errorObject, 0) : 0;
            return luaL_error(s, error);
        }

        lua_settop(s, 0);
        hkbInternal_hks_setDefaultFile(s, file, index, 0);
        return 1;
    }

    if (luaL_checkudata(s, 1, "FILE*"))
    {
        hkbInternal_hks_setDefaultFile(s, 0, index, 0);
        lua_settop(s, 1);
        return 1;
    }

    lua_settop(s, 0);
    return luaL_error(s, "wrong # 1 argument (file handle or filename");
}
}
}

static_assert(offsetof(hkbInternal::HksObject, t) == 0, "tag");
static_assert(offsetof(hkbInternal::HksObject, v) == 8, "payload");
static_assert(offsetof(hkbInternal::hks::ApiStack, top) == 0, "stack top");
static_assert(sizeof(hkbInternal::hks::ApiStack) == 0x20, "stack bounds");
}   // namespace ns_hkbInternal_hks_io_input_or_output

// @f4 0x141a3bd00  Havok/script/vm/virtualmachine/lib/lib-io.cpp:491
namespace ns_hkbInternal_hks_io_input {
void hkbInternal_hks_io_input_or_output(void*, int, const char*);

void hkbInternal_hks_io_input(void* s)
{
    hkbInternal_hks_io_input_or_output(s, 1, "r");
}
}   // namespace ns_hkbInternal_hks_io_input

// @f4 0x141a3bd20  Havok/script/vm/virtualmachine/lib/lib-io.cpp:496
void hkbInternal_hks_io_input_or_output(void*, int, const char*);

void hkbInternal_hks_io_output(void* apArg1)
{
    hkbInternal_hks_io_input_or_output(apArg1, 2, "w");
}

// @f4 0x141a3bd40  Havok/script/vm/virtualmachine/lib/lib-io.cpp:501
namespace ns_hkbInternal_hks_io_type {
namespace hkbInternal
{
// src: PDB 1.10.155 (object types and layout)
enum HksObjectType
{
    TNIL = 0,
    TLIGHTUSERDATA = 2,
    TUSERDATA = 7
};

namespace hks
{
struct HksGlobal;
struct HashTable;
struct Metatable;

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

struct UserData : ChunkHeader
{
    HashTable* m_env;
    Metatable* m_meta;
    FILE* m_data; // src: reasoned from the file handle in userdata
};
}

union HksValue
{
    void* ptr;
    hks::UserData* userData;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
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
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    // src: reasoned from the observed stack offset, intervening members unresolved
    uint64_t unknownStateSlotA;
    uint64_t unknownStateSlotB;
    uint64_t unknownStateSlotC;
    uint64_t unknownStateSlotD;
    uint64_t unknownStateSlotE;
    uint64_t unknownStateSlotF;
    hks::ApiStack m_apistack;
};

// src: PC_PDB_2019 0x141a0f5e0
void luaL_checkany(lua_State* s, int index);
// src: PC_PDB_2019 0x141a0fb10
void luaL_getmetatable(lua_State* s, const char* name);
// src: PC_PDB_2019 0x141a0b410
int hks_obj_getmetatable(lua_State* s, const HksObject* object, HksObject* result);
// src: PC_PDB_2019 0x141a0b2a0
int hks_obj_rawequal(lua_State* s, const HksObject* left, const HksObject* right);
// src: PC_PDB_2019 0x141a52750
void hksi_lua_pushlstring(lua_State* s, const char* text, size_t length);

// src: PC_PDB_2019 0x141a511f0
inline void* hks_obj_touserdata(const HksObject* object)
{
    unsigned int type = object->t & 0xf;
    if (type == TUSERDATA)
        return &object->v.userData->m_data;
    if (type == TLIGHTUSERDATA)
        return object->v.ptr;
    return 0;
}

// src: PC_PDB_2019 0x141a53ff0
inline void* hksi_lua_touserdata(lua_State* s, int index)
{
    const HksObject* object = s->m_apistack.base + (index - 1);
    if (object >= s->m_apistack.top)
        return 0;
    return hks_obj_touserdata(object);
}

namespace hks
{
// src: PC_PDB_2019 0x141a3bd40
int io_type(lua_State* s)
{
    luaL_checkany(s, 1);
    FILE** file = static_cast<FILE**>(hksi_lua_touserdata(s, 1));

    luaL_getmetatable(s, "FILE*");
    if (file)
    {
        const HksObject* object = s->m_apistack.base;
        HksObject* top = s->m_apistack.top;
        if (object < top && hks_obj_getmetatable(s, object, top))
        {
            HksObject* base = s->m_apistack.base;
            s->m_apistack.top = ++top;

            const HksObject* objectMetatable = top - 1;
            int missingObjectMetatable;
            if (objectMetatable >= base)
                missingObjectMetatable = 0;
            else
            {
                missingObjectMetatable = 1;
                objectMetatable = 0;
            }

            const HksObject* fileMetatable = top - 2;
            int missingFileMetatable;
            if (fileMetatable >= base)
                missingFileMetatable = 0;
            else
            {
                missingFileMetatable = 1;
                fileMetatable = 0;
            }

            if (!missingObjectMetatable && !missingFileMetatable &&
                hks_obj_rawequal(s, objectMetatable, fileMetatable))
            {
                for (; top < base; ++top)
                    top->t = TNIL;
                s->m_apistack.top = base;

                if (*file == 0)
                    hksi_lua_pushlstring(s, "closed file", sizeof("closed file") - 1);
                else
                    hksi_lua_pushlstring(s, "file", sizeof("file") - 1);
                return 1;
            }
        }
    }

    HksObject* top = s->m_apistack.top;
    HksObject* base = s->m_apistack.base;
    for (; top < base; ++top)
        top->t = TNIL;
    base->t = TNIL;
    s->m_apistack.top = base + 1;
    return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_io_type

// @f4 0x141a3beb0  Havok/script/vm/virtualmachine/lib/lib-io.cpp:530
namespace ns_hkbInternal_hks_io_tmpfile {
struct lua_State;
struct Object2;

struct lua_State
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    unsigned char m10; // +0x10
};

void* hkbInternal_lua_getallocf(void*, void*);
void* hkbInternal_hksf_tmpfile(void*, void*);
void hkbInternal_hks_pushstrerror(void*, int);
void hkbInternal_hks_createFileHandle(void*, void*, int);

int hkbInternal_hks_io_tmpfile(lua_State* s)
{
    void* allocatorUD;
    void* result = hkbInternal_lua_getallocf(s, &allocatorUD);
    void* result2 = hkbInternal_hksf_tmpfile(result, allocatorUD);
    if (result2 == 0)
    {
        Object2* value3 = s->m48;
        s->m48->m0 = 0;
        s->m48 = (Object2*)&value3->m10;
        hkbInternal_hks_pushstrerror(s, 0);
        return 3;
    }
    hkbInternal_hks_createFileHandle(s, result2, 3);
    return 1;
}
}   // namespace ns_hkbInternal_hks_io_tmpfile

// @f4 0x141a3bf20  Havok/script/vm/virtualmachine/lib/lib-io.cpp:547
namespace ns_hkbInternal_hks_io_open {
struct Object2
{
    int m0;
    uint8_t pad4[0xc];
    unsigned char m10;
};

struct lua_State
{
    uint8_t pad0[0x48];
    Object2* m48;
};

void* hkbInternal_lua_getallocf(void*, void*);
void* hkbInternal_luaL_checklstring(void*, int, int);
void* hkbInternal_luaL_optlstring(void*, int, const char*, int);
void* hkbInternal_hksf_fopen(void*, void*, void*, void*);
void hkbInternal_hks_pushstrerror(void*, void*);
void hkbInternal_hks_createFileHandle(void*, void*, int);

int hkbInternal_hks_io_open(lua_State* s)
{
    void* allocatorUD;
    void* result = hkbInternal_luaL_checklstring(s, 1, 0);
    void* result2 = hkbInternal_luaL_optlstring(s, 2, "r", 0);
    void* result3 = hkbInternal_lua_getallocf(s, &allocatorUD);
    void* result4 = hkbInternal_hksf_fopen(result, result2, result3, allocatorUD);
    if (result4 == 0)
    {
        Object2* value5 = s->m48;
        value5->m0 = 0;
        s->m48 = (Object2*)&value5->m10;
        hkbInternal_hks_pushstrerror(s, result);
        return 3;
    }
    hkbInternal_hks_createFileHandle(s, result4, 0);
    return 1;
}
}   // namespace ns_hkbInternal_hks_io_open

// @f4 0x141a3bfe0  Havok/script/vm/virtualmachine/lib/lib-io.cpp:566
namespace ns_hkbInternal_hks_io_seek_file {
namespace hkbInternal {
struct lua_State {
    char pad00[0x48];
    char* stackTop;
    char* stackEnd;
};
struct HksFile {};

void* luaL_checkudata(lua_State* L, int idx, const char* name);
typedef const char* const* ConstStringArray;
int luaL_checkoption(lua_State* L, int idx, const char* def, ConstStringArray opts);
int luaL_optinteger(lua_State* L, int idx, int def);
int luaL_error(lua_State* L, const char* fmt, ...);
void hksf_clearerr(HksFile* f);
int hksf_fseek(HksFile* f, long offset, int whence);
}

void hkbInternal_hks_pushstrerror(hkbInternal::lua_State* L, bool value);
int hkbInternal_hksf_ftell(hkbInternal::HksFile* f);

extern const char s_io_seek_file_whencelist[];
extern const char str_cur[];
extern const int s_io_seek_file_mode[];

// src: PC_PDB_2019 0x141a3bfe0
int hkbInternal_hks_io_seek_file(hkbInternal::lua_State* s)
{
    hkbInternal::HksFile** ud = (hkbInternal::HksFile**)hkbInternal::luaL_checkudata(s, 1, "FILE*");
    hkbInternal::HksFile* file = ud[0];
    int opt = luaL_checkoption(s, 2, str_cur, (const char* const*)s_io_seek_file_whencelist);
    int offset = hkbInternal::luaL_optinteger(s, 3, 0);

    if (!file) {
        return hkbInternal::luaL_error(s, "try to seek a closed file");
    }

    hkbInternal::hksf_clearerr(file);
    int whence = s_io_seek_file_mode[opt];
    int result = hkbInternal::hksf_fseek(file, offset, whence);

    char* p = s->stackTop;
    char* end = s->stackEnd;
    if (p < end) {
        do {
            *(int*)p = 0;
            p += 0x10;
        } while (p < end);
    }
    s->stackTop = end;

    if (result) {
        *(int*)end = 0;
        s->stackTop = end + 0x10;
        hkbInternal_hks_pushstrerror(s, false);
        return 3;
    }

    int pos = hkbInternal_hksf_ftell(file);
    char* slot = s->stackTop;
    *(int*)slot = 3;
    slot += 0x10;
    *(float*)(slot - 8) = (float)pos;
    s->stackTop = slot;
    return 1;
}
}   // namespace ns_hkbInternal_hks_io_seek_file

// @f4 0x141a3c100  Havok/script/vm/virtualmachine/lib/lib-io.cpp:599
namespace ns_hkbInternal_hks_io_setvbuf_file {
namespace hkbInternal {

struct HksFile;

// A value recorded in the state's setvbuf result area. src: PC_PDB_2019 layout (16-byte slots).
struct VbufResult {
    int kind;
    int unused0;
    int number;
    int unused1;
};

struct lua_State {
    char unused[0x48];
    VbufResult* results;
    VbufResult* resultsEnd;
};

void* luaL_checkudata(lua_State* L, int idx, const char* name);
int luaL_checkoption(lua_State* L, int idx, const char* def, const char* const* const lst);
int luaL_optinteger(lua_State* L, int idx, int def);
int luaL_error(lua_State* L, const char* fmt, ...);
int hksf_setVbuf(HksFile* file, char* buffer, int mode, size_t size);

}

extern const char* const s_io_setvbuf_file_modenames[];   // setvbuf mode names
extern int s_io_setvbuf_file_modes[];                 // setvbuf mode values

void hkbInternal_hks_pushstrerror(hkbInternal::lua_State* L, int code);

// src: PC_PDB_2019 0x141a3c100
int hkbInternal_hks_io_setvbuf_file(hkbInternal::lua_State* s)
{
    hkbInternal::HksFile* file = *(hkbInternal::HksFile**)hkbInternal::luaL_checkudata(s, 1, "FILE*");
    const int option = hkbInternal::luaL_checkoption(s, 2, 0, s_io_setvbuf_file_modenames);
    const int amount = hkbInternal::luaL_optinteger(s, 3, 512);
    if (!file)
        return hkbInternal::luaL_error(s, "file already closed");

    hkbInternal::VbufResult* it = s->results;
    hkbInternal::VbufResult* const end = s->resultsEnd;
    for (; it < end; ++it)
        it->kind = 0;
    s->results = end;

    const int status = hkbInternal::hksf_setVbuf(file, 0, s_io_setvbuf_file_modes[option], amount);
    hkbInternal::VbufResult* out = s->results;
    if (status) {
        out->kind = 0;
        ++out;
        s->results = out;
        hkbInternal_hks_pushstrerror(s, 0);
        return 3;
    }
    out->number = 1;
    out->kind = 1;
    ++out;
    s->results = out;
    return 1;
}
}   // namespace ns_hkbInternal_hks_io_setvbuf_file

// @f4 0x141a3c210  Havok/script/vm/virtualmachine/lib/lib-io.cpp:625
namespace ns_hkbInternal_hks_io_tostring {
struct HksObject
{
    int m_type;
    uint8_t m_pad0[4];
    uint64_t m_value;
};

struct FileUserdata
{
    void* m_file;
};

struct lua_State
{
    uint8_t m_pad0[0x48];
    HksObject* m_top;
    HksObject* m_end;
};

struct Object2
{
    int m0;
};

extern "C" FileUserdata* hkbInternal_luaL_checkudata(lua_State*, int, const char*);
extern "C" HksObject hkbInternal_hks_obj_newlstringhashed(lua_State*, const char*, size_t, unsigned int);
extern "C" const char* hkbInternal_lua_pushfstring(lua_State*, const char*, ...);

int hkbInternal_hks_io_tostring(lua_State* s)
{
    FileUserdata* userdata = hkbInternal_luaL_checkudata(s, 1, "FILE*");

    void* endValue = s->m_end;
    if (s->m_top < s->m_end)
    {
        void* beginValue = s->m_top;
        void* finalValue = s->m_end;
        Object2* current = (Object2*)beginValue;
        do
        {
            current->m0 = 0;
            current = (Object2*)((uint8_t*)current + 0x10);
        } while (current < finalValue);
        endValue = finalValue;
    }
    s->m_top = (HksObject*)endValue;

    if (userdata->m_file == 0)
    {
        HksObject value = hkbInternal_hks_obj_newlstringhashed(s, "file (closed)", 13, 0x377b9582u);
        HksObject* top = s->m_top;
        *top++ = value;
        s->m_top = top;
        return 1;
    }

    hkbInternal_lua_pushfstring(s, "file (%p)", userdata);
    return 1;
}
}   // namespace ns_hkbInternal_hks_io_tostring

// @f4 0x141a3c2c0  Havok/script/vm/virtualmachine/lib/lib-io.cpp:641
namespace ns_hkbInternal_hks_io_popen {
namespace hkbInternal
{
    struct TValue
    {
        int tt;
        char pad04[0xc];
    };

    struct lua_State
    {
        char pad00[0x48];
        TValue* top;            // 0x48
    };

    struct HksFile;

    typedef void* (*lua_Alloc)(void* ud, void* ptr, unsigned __int64 osize, unsigned __int64 nsize);

    const char* luaL_checklstring(lua_State* L, int idx, unsigned __int64* len);
    const char* luaL_optlstring(lua_State* L, int idx, const char* def, unsigned __int64* len);
    HksFile* hksf_popen(const char* name, const char* mode, lua_Alloc alloc, void* ud);
}

extern const char str_r[];
hkbInternal::lua_Alloc hkbInternal_lua_getallocf(hkbInternal::lua_State* L, void** ud);
void hkbInternal_hks_pushstrerror(hkbInternal::lua_State* L, const char* name);
void hkbInternal_hks_createFileHandle(hkbInternal::lua_State* L, hkbInternal::HksFile* file, int isPipe);

namespace hkbInternal
{
    namespace hks
    {
        // src: PC_PDB_2019 0x141a3c2c0
        int io_popen(lua_State* s)
        {
            const char* name = luaL_checklstring(s, 1, 0);
            const char* mode = luaL_optlstring(s, 2, str_r, 0);
            void* allocatorUD;
            lua_Alloc alloc = hkbInternal_lua_getallocf(s, &allocatorUD);
            HksFile* file = hksf_popen(name, mode, alloc, allocatorUD);
            if (!file)
            {
                TValue* top = s->top;
                top->tt = 0;
                s->top = top + 1;
                hkbInternal_hks_pushstrerror(s, name);
                return 3;
            }
            hkbInternal_hks_createFileHandle(s, file, 1);
            return 1;
        }
    }
}
}   // namespace ns_hkbInternal_hks_io_popen

// @f4 0x141a3c380  Havok/script/vm/virtualmachine/lib/lib-math.cpp:100
namespace ns_hkbInternal_hks_math_deg {
// src: PC_PDB_2019 0x141a3c380
struct TValue { int type; int pad; float n; int pad2; };
struct lua_State { char pad[0x48]; TValue* top; };
float hkbInternal_luaL_checknumber(lua_State* L, int idx);
int hkbInternal_hks_math_deg(lua_State* s) {
    float x = hkbInternal_luaL_checknumber(s, 1);
    TValue* t = s->top;
    t->type = 3;
    t->n = x * 57.29578f;
    s->top = t + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_math_deg

// @f4 0x141a3c3d0  Havok/script/vm/virtualmachine/lib/lib-math.cpp:129
namespace ns_hkbInternal_hks_math_frexp {
struct PairBuilder;

struct LuaValue
{
    int type;
    uint32_t unk04;
    float number;
    uint32_t unk0c;
    int type2;
    uint32_t unk14;
    float number2;
    uint32_t unk1c;
};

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
    LuaValue* top;
};
float hkbInternal_luaL_checknumber(PairBuilder*,int);
extern "C" double (*imp_frexp)(double value, int* exponent);

// src: PC_PDB_2019 0x141a3c3d0
int hkbInternal_hks_math_frexp(lua_State* state)
{
    int exponent;
    float s = hkbInternal_luaL_checknumber((PairBuilder*)state, 1);
    float mantissaFloat = (float)imp_frexp((double)s, &exponent);

    LuaValue* slot = state->top;
    slot->type = 3;
    slot->number = mantissaFloat;
    float exponentFloat = (float)exponent;
    (&slot->type2)[0] = 3;
    slot->number2 = exponentFloat;
    state->top = slot + 1;
    return 2;
}
}   // namespace ns_hkbInternal_hks_math_frexp

// @f4 0x141a3c440  Havok/script/vm/virtualmachine/lib/lib-math.cpp:140
namespace ns_hkbInternal_hks_math_ldexp {
struct PairBuilder;

struct lua_State
{
    uint8_t unk00[0x48];
    uint8_t* cursor;
};
float hkbInternal_luaL_checknumber(PairBuilder*,int);
int hkbInternal_luaL_checkinteger(lua_State* context, int mode);

extern "C" double (*imp_ldexp)(double value, int exponent);

int hkbInternal_hks_math_ldexp(lua_State* s)
{
    float mantissa = hkbInternal_luaL_checknumber((PairBuilder*)s, 1);
    int exponent = hkbInternal_luaL_checkinteger(s, 2);
    float stored = (float)imp_ldexp((double)mantissa, exponent);

    uint8_t* cursor = s->cursor;
    *(int*)cursor = 3;
    cursor += 0x10;
    *(float*)(cursor - 8) = stored;
    s->cursor = cursor;
    return 1;
}
}   // namespace ns_hkbInternal_hks_math_ldexp

// @f4 0x141a3c4b0  Havok/script/vm/virtualmachine/lib/lib-math.cpp:162
namespace ns_hkbInternal_hks_math_max {
struct PairBuilder;

struct HksObject {
    int type;
    uint32_t unk04;
    float value;
    uint32_t unk0c;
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
    HksObject* writeCursor;
    HksObject* base;
};
float hkbInternal_luaL_checknumber(PairBuilder*,int);

int hkbInternal_hks_math_max(lua_State* s)
{
    int count = (int)(s->writeCursor - s->base);
    float best = hkbInternal_luaL_checknumber((PairBuilder*)s, 1);
    for (int i = 2; i <= count; ++i) {
        float candidate = hkbInternal_luaL_checknumber((PairBuilder*)s, i);
        if (candidate > best)
            best = candidate;
    }
    HksObject* record = s->writeCursor;
    record->value = best;
    record->type = 3;
    s->writeCursor = record + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_math_max

// @f4 0x141a3c540  Havok/script/vm/virtualmachine/lib/lib-math.cpp:177
namespace ns_hkbInternal_hks_math_min {
struct PairBuilder;

struct HksObject {
    uint32_t type;
    uint32_t unk04;
    float value;
    uint32_t unk0c;
};

struct lua_State {
    uint64_t m_flags;
    uint64_t unk08;
    uint64_t m_global;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    HksObject* writePtr;
    HksObject* base;
};
float hkbInternal_luaL_checknumber(PairBuilder*,int);

int hkbInternal_hks_math_min(lua_State* s)
{
    int count = (int)(s->writePtr - s->base);
    float best = hkbInternal_luaL_checknumber((PairBuilder*)s, 1);
    for (int i = 2; i <= count; ++i) {
        float value = hkbInternal_luaL_checknumber((PairBuilder*)s, i);
        if (value >= best)
            continue;
        best = value;
    }
    HksObject* entry = s->writePtr;
    entry->value = best;
    entry->type = 3;
    s->writePtr = entry + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_math_min

// @f4 0x141a3c5d0  Havok/script/vm/virtualmachine/lib/lib-math.cpp:192
namespace ns_hkbInternal_hks_math_modf {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t unk04;
    float number;
    uint32_t unk0C;
};

namespace hks {

struct HksGlobal;

struct ChunkHeader
{
    uint64_t unk00;
    uint64_t unk08;
};

struct CallStack
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct ApiStack
{
    HksObject* top;
    HksObject* bottom;
    HksObject* base;
    HksObject* end;
};

} // namespace hks

struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

float luaL_checknumber(lua_State* s, int index);

namespace hks {

inline void pushnumber(lua_State* s, float n)
{
    HksObject* top = s->m_apistack.top;
    top->t = 3;
    top->number = n;
    s->m_apistack.top = top + 1;
}

// src: PC_PDB_2019 0x141a3c5d0
int math_modf(lua_State* s)
{
    float integral;
    float fraction = modff(luaL_checknumber(s, 1), &integral);
    pushnumber(s, integral);
    pushnumber(s, fraction);
    return 2;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_math_modf

// @f4 0x141a3c630  Havok/script/vm/virtualmachine/lib/lib-math.cpp:215
namespace ns_hkbInternal_hks_math_rad {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad04;
    union {
        float number;
        uint64_t raw;
    } v;
};

namespace hks {

struct ApiStack {
    HksObject* top;
};

} // namespace hks

struct lua_State {
    uint8_t pad00[0x48];
    hks::ApiStack m_apistack;
};

float luaL_checknumber(lua_State* s, int narg);

namespace hks {

// src: PC_PDB_2019 0x141a3c630
int math_rad(lua_State* s) {
    float deg = luaL_checknumber(s, 1);
    HksObject* top = s->m_apistack.top;
    top->t = 3;
    top->v.number = deg * 0.017453292519943295f;
    s->m_apistack.top = top + 1;
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_math_rad

// @f4 0x141a3c820  Havok/script/vm/virtualmachine/lib/lib-math.cpp:254
namespace ns_hkbInternal_hks_math_randomseed {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

int hkbInternal_luaL_checkinteger(void*, int);
extern "C" __declspec(dllimport) void* __stdcall srand(int);

// src: PC_PDB_2019 0x141a3c820
int math_randomseed(void* s)
{
    int result = hkbInternal_luaL_checkinteger(s, 1);
    srand(result);
    return 0;
}
}   // namespace ns_hkbInternal_hks_math_randomseed

// @f4 0x141a3c8a0  Havok/script/vm/virtualmachine/lib/lib-math.cpp:50
namespace ns_hkbInternal_hks_math_acos {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
struct StackValue
{
    uint32_t type;
    uint8_t unknown004[4];
    float number;
    uint8_t unknown00c[4];
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stack;
};

float luaL_checknumber(lua_State* state, int index);
}

int hkbInternal_hks_math_acos(hkbInternal::lua_State* s)
{
    float value = hkbInternal::luaL_checknumber(s, 1);
    float result = acosf(value);
    hkbInternal::StackValue* stack = s->stack;
    int count = 1;
    stack->type = 3;
    stack->number = result;
    s->stack = stack + 1;
    return count;
}
}   // namespace ns_hkbInternal_hks_math_acos

// @f4 0x141a3c8e0  Havok/script/vm/virtualmachine/lib/lib-math.cpp:57
namespace ns_hkbInternal_hks_math_asin {
// src: placeholder name hkbInternal_hks_math_asin (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_asin(hkbInternal::lua_State *s)
{
	float result = asinf(hkbInternal::luaL_checknumber(s, 1));
	hkbInternal::TValue *top = s->top;
	top->type = 3;
	top->number = result;
	s->top = top + 1;
	return 1;
}
}   // namespace ns_hkbInternal_hks_math_asin

// @f4 0x141a3c920  Havok/script/vm/virtualmachine/lib/lib-math.cpp:64
namespace ns_hkbInternal_hks_math_atan {
// src: placeholder name hkbInternal_hks_math_atan (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_atan(hkbInternal::lua_State *s)
{
	float result = atanf(hkbInternal::luaL_checknumber(s, 1));
	hkbInternal::TValue *top = s->top;
	top->type = 3;
	top->number = result;
	s->top = top + 1;
	return 1;
}
}   // namespace ns_hkbInternal_hks_math_atan

// @f4 0x141a3c960  Havok/script/vm/virtualmachine/lib/lib-math.cpp:71
namespace ns_hkbInternal_hks_math_atan2 {
extern "C" float atan2f(float y, float x);

struct HksObject
{
    int tag;
    uint32_t unk04;
    float value;
    uint32_t unk0c;
};

struct lua_State
{
    uint8_t unk00[0x48];
    HksObject* cursor;
};

float hkbInternal_luaL_checknumber(lua_State* builder, int index);

int hkbInternal_hks_math_atan2(lua_State* s)
{
    float first = hkbInternal_luaL_checknumber(s, 1);
    float second = hkbInternal_luaL_checknumber(s, 2);
    float angle = atan2f(first, second);

    HksObject* entry = s->cursor;
    entry->tag = 3;
    entry->value = angle;
    s->cursor = entry + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_math_atan2

// @f4 0x141a3ca30  Havok/script/vm/virtualmachine/lib/lib-math.cpp:86
namespace ns_hkbInternal_hks_math_cos {
// src: placeholder name hkbInternal_hks_math_cos (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_cos(hkbInternal::lua_State *s)
{
	float result = cosf(hkbInternal::luaL_checknumber(s, 1));
	hkbInternal::TValue *top = s->top;
	top->type = 3;
	top->number = result;
	s->top = top + 1;
	return 1;
}
}   // namespace ns_hkbInternal_hks_math_cos

// @f4 0x141a3ca70  Havok/script/vm/virtualmachine/lib/lib-math.cpp:93
namespace ns_hkbInternal_hks_math_cosh {
// src: placeholder name hkbInternal_hks_math_cosh (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_cosh(hkbInternal::lua_State *s)
{
	float result = coshf(hkbInternal::luaL_checknumber(s, 1));
	hkbInternal::TValue *top = s->top;
	top->type = 3;
	top->number = result;
	s->top = top + 1;
	return 1;
}
}   // namespace ns_hkbInternal_hks_math_cosh

// @f4 0x141a3cab0  Havok/script/vm/virtualmachine/lib/lib-math.cpp:107
namespace ns_hkbInternal_hks_math_exp {
// addr: 0x141a3cab0
// src: reasoned

extern "C" float hkbInternal_luaL_checknumber(void* context, int value);
extern "C" float expf_2(float x);

struct HksObject
{
    int kind;
    int unk04;
    float result;
    uint32_t unk0c;
};

struct lua_State
{
    uint8_t pad[0x48];
    HksObject* entries;
};

int hkbInternal_hks_math_exp(lua_State* s)
{
    float val = expf_2(hkbInternal_luaL_checknumber(s, 1));
    HksObject* entry = s->entries;
    entry->kind = 3;
    entry->result = val;
    s->entries = entry + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_math_exp

// @f4 0x141a3cb60  Havok/script/vm/virtualmachine/lib/lib-math.cpp:121
namespace ns_hkbInternal_hks_math_fmod {
// src: PC_PDB_2019 0x141a3cb60
namespace hkbInternal {
struct HksObject { unsigned int t; union { float f; unsigned long long u; } v; };
struct lua_State { char pad[0x48]; HksObject* top; };
float hkbInternal_luaL_checknumber(lua_State* L, int n);
int hkbInternal_hks_math_fmod(lua_State* s)
{
  float a = hkbInternal_luaL_checknumber(s, 1);
  float b = hkbInternal_luaL_checknumber(s, 2);
  float r = fmodf(a, b);
  HksObject* t = s->top;
  t->t = 3;
  t->v.f = r;
  s->top = t + 1;
  return 1;
}
}
}   // namespace ns_hkbInternal_hks_math_fmod

// @f4 0x141a3cbc0  Havok/script/vm/virtualmachine/lib/lib-math.cpp:148
namespace ns_hkbInternal_hks_math_log {
namespace hkbInternal {
struct HksObject { unsigned t; unsigned pad; float n; unsigned pad2; };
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
    HksObject* m_top;   // 48
};
float luaL_checknumber(lua_State* L, int narg);
inline void lua_pushnumber(lua_State* L, float n) {
    HksObject* top = L->m_top;
    top->t = 3;
    top->n = n;
    L->m_top = top + 1;
}
}

using namespace hkbInternal;

// unnamed: hks math library log (math_log)
int hkbInternal_hks_math_log(lua_State* s) {
    lua_pushnumber(s, logf(luaL_checknumber(s, 1)));
    return 1;
}
}   // namespace ns_hkbInternal_hks_math_log

// @f4 0x141a3cc00  Havok/script/vm/virtualmachine/lib/lib-math.cpp:155
namespace ns_hkbInternal_hks_math_log10 {
// src: placeholder name hkbInternal_hks_math_log10 (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_log10(hkbInternal::lua_State *s)
{
	float result = log10f(hkbInternal::luaL_checknumber(s, 1));
	hkbInternal::TValue *top = s->top;
	top->type = 3;
	top->number = result;
	s->top = top + 1;
	return 1;
}
}   // namespace ns_hkbInternal_hks_math_log10

// @f4 0x141a3cc40  Havok/script/vm/virtualmachine/lib/lib-math.cpp:207
namespace ns_hkbInternal_hks_math_pow {
// src: PC_PDB_2019 0x141a3cc40
namespace hkbInternal {
struct HksObject { unsigned int t; union { float f; unsigned long long u; } v; };
struct lua_State { char pad[0x48]; HksObject* top; };
float hkbInternal_luaL_checknumber(lua_State* L, int n);
int hkbInternal_hks_math_pow(lua_State* s)
{
  float a = hkbInternal_luaL_checknumber(s, 1);
  float b = hkbInternal_luaL_checknumber(s, 2);
  float r = powf(a, b);
  HksObject* t = s->top;
  t->t = 3;
  t->v.f = r;
  s->top = t + 1;
  return 1;
}
}
}   // namespace ns_hkbInternal_hks_math_pow

// @f4 0x141a3cca0  Havok/script/vm/virtualmachine/lib/lib-math.cpp:260
namespace ns_hkbInternal_hks_math_sin {
// src: placeholder name hkbInternal_hks_math_sin (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_sin(hkbInternal::lua_State *s)
{
	float result = sinf(hkbInternal::luaL_checknumber(s, 1));
	hkbInternal::TValue *top = s->top;
	top->type = 3;
	top->number = result;
	s->top = top + 1;
	return 1;
}
}   // namespace ns_hkbInternal_hks_math_sin

// @f4 0x141a3cce0  Havok/script/vm/virtualmachine/lib/lib-math.cpp:267
namespace ns_hkbInternal_hks_math_sinh {
// src: placeholder name hkbInternal_hks_math_sinh (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_sinh(hkbInternal::lua_State *s)
{
	float result = sinhf(hkbInternal::luaL_checknumber(s, 1));
	hkbInternal::TValue *top = s->top;
	top->type = 3;
	top->number = result;
	s->top = top + 1;
	return 1;
}
}   // namespace ns_hkbInternal_hks_math_sinh

// @f4 0x141a3cd70  Havok/script/vm/virtualmachine/lib/lib-math.cpp:287
namespace ns_hkbInternal_hks_math_tan {
// src: placeholder name hkbInternal_hks_math_tan (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_tan(hkbInternal::lua_State *s)
{
	float result = tanf(hkbInternal::luaL_checknumber(s, 1));
	hkbInternal::TValue *top = s->top;
	top->type = 3;
	top->number = result;
	s->top = top + 1;
	return 1;
}
}   // namespace ns_hkbInternal_hks_math_tan

// @f4 0x141a3cdb0  Havok/script/vm/virtualmachine/lib/lib-math.cpp:294
namespace ns_hkbInternal_hks_math_tanh {
// src: placeholder name hkbInternal_hks_math_tanh (no PDB entry for this address)
// A Lua binding for a one-argument math function: read the number argument, apply the function, push the result.
namespace hkbInternal {

struct lua_State;

struct TValue {
	int type;
	int pad;
	float number;
	float pad2;
};

struct lua_State {
	char pad[0x48];
	TValue *top;
};

float luaL_checknumber(lua_State *L, int arg);

}

int hkbInternal_hks_math_tanh(hkbInternal::lua_State *s)
{
	float result = tanhf(hkbInternal::luaL_checknumber(s, 1));
	hkbInternal::TValue *top = s->top;
	top->type = 3;
	top->number = result;
	s->top = top + 1;
	return 1;
}
}   // namespace ns_hkbInternal_hks_math_tanh

// @f4 0x141a3cdf0  Havok/script/vm/virtualmachine/lib/lib-os.cpp:48
namespace ns_hkbInternal_hks_os_execute {
extern "C" __declspec(dllimport) int system(const char* command);

char* hkbInternal_luaL_optlstring(void* context, int count, void* arg2, void* arg3);

struct HksObject
{
    uint32_t type;
    uint8_t unk04[4];
    float value;
    uint8_t unk0c[4];
};

struct lua_State
{
    uint8_t unk00[0x48];
    HksObject* cursor;
};

int hkbInternal_hks_os_execute(lua_State* s)
{
    char* command = hkbInternal_luaL_optlstring(s, 1, 0, 0);
    int result = system(command);

    HksObject* record = s->cursor;
    record->type = 3;
    record->value = (float)result;
    s->cursor = record + 1;

    return 1;
}
}   // namespace ns_hkbInternal_hks_os_execute

// @f4 0x141a3ce40  Havok/script/vm/virtualmachine/lib/lib-os.cpp:67
namespace ns_hkbInternal_hks_os_getenv {
extern "C" __declspec(dllimport) int __cdecl _dupenv_s(char** buffer, size_t* numberOfElements, const char* varname);
extern "C" __declspec(dllimport) void __cdecl free(void* block);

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

struct lua_State
{
    char header[0x18];
    char callStack[0x30];
    ApiStack m_apistack;
};

const char* luaL_checklstring(lua_State* s, int narg, size_t* len);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks {

// src: PC_PDB_2019 0x141a3ce40
int os_getenv(lua_State* s)
{
    char* result = 0;
    _dupenv_s(&result, 0, luaL_checklstring(s, 1, 0));
    if (!result)
    {
        HksObject* top = s->m_apistack.top;
        HksObject* next = top + 1;
        top->t = 0;
        s->m_apistack.top = next;
    }
    else
    {
        hksi_lua_pushlstring(s, result, strlen(result));
    }
    free(result);
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_os_getenv

// @f4 0x141a3cec0  Havok/script/vm/virtualmachine/lib/lib-os.cpp:87
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t);
extern uint64_t hkbInternal_luaL_checkinteger(uint64_t, uint64_t);

uint64_t hkbInternal_hks_os_sleep(uint64_t s)
{
  int checkinteger;

  checkinteger = (int)hkbInternal_luaL_checkinteger((uint64_t)(s), (uint64_t)(1));
  Sleep((uint32_t)(checkinteger * 1000));
  return 0;
}

// @f4 0x141a3cef0  Havok/script/vm/virtualmachine/lib/lib-os.cpp:113
namespace ns_hkbInternal_hks_os_tmpname {
// src: PC_PDB_2019 0x141a3cef0
namespace hkbInternal {
struct lua_State;
int luaL_error(lua_State* L, const char* fmt, ...);
void hksi_lua_pushlstring(lua_State* L, const char* s, unsigned long long len);
int hkbInternal_hks_os_tmpname(lua_State* s)
{
  char path[0x12];
  if (tmpnam_s(path, 0x12) != 0)
    return luaL_error(s, "unable to generate a unique filename");
  hksi_lua_pushlstring(s, path, strlen(path));
  return 1;
}
}
}   // namespace ns_hkbInternal_hks_os_tmpname

// @f4 0x141a3cf60  Havok/script/vm/virtualmachine/lib/lib-os.cpp:160
namespace ns_hkbInternal_hks_os_clock {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


namespace hkbInternal {
struct LuaValue
{
    uint32_t kind;
    uint8_t unknown004[4];
    float number;
    uint8_t unknown00c[4];
};

struct lua_State
{
    uint8_t unknown000[0x48];
    LuaValue* value;
};
}

int hkbInternal_hks_os_clock(hkbInternal::lua_State* s)
{
    int seconds = clock() / 1000;
    hkbInternal::LuaValue* value = s->value;
    value->kind = 3;
    value->number = static_cast<float>(seconds);
    s->value = value + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_os_clock

// @f4 0x141a3cfc0  Havok/script/vm/virtualmachine/lib/lib-os.cpp:184
uint64_t hkbInternal_hks_os_clockpersecond(int64_t s)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(s + 0x48);
  value1[2] = 0x447a0000;
  *value1 = 3;
  *(uint32_t **)(s + 0x48) = value1 + 4;
  return 1;
}

// @f4 0x141a3cff0  Havok/script/vm/virtualmachine/lib/lib-os.cpp:194
namespace ns_hkbInternal_hks_os_rawclock {
extern "C" int (__cdecl* imp_clock)();

struct HksObject {
    int type;
    uint32_t unk04;
    float time;
    uint32_t unk0c;
};

struct lua_State {
    uint64_t m_flags;
    uint64_t m_next;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    HksObject* cursor;
};

int hkbInternal_hks_os_rawclock(lua_State* s)
{
    int now = imp_clock();
    HksObject* event = s->cursor;
    event->type = 3;
    event->time = (float)now;
    s->cursor = event + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_os_rawclock

// @f4 0x141a3d030  Havok/script/vm/virtualmachine/lib/lib-os.cpp:208
namespace ns_hkbInternal_hks_os_exit {
namespace hkbInternal
{
    struct lua_State;
}

int hkbInternal_luaL_optinteger(hkbInternal::lua_State* L, int arg, int fallback);

extern "C" __declspec(dllimport) __declspec(noreturn) void exit(int code);

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a3d030
int os_exit(hkbInternal::lua_State* s)
{
    int code = hkbInternal_luaL_optinteger(s, 1, 1);
    exit(code);
}

} }
}   // namespace ns_hkbInternal_hks_os_exit

// @f4 0x141a3d050  Havok/script/vm/virtualmachine/lib/lib-os.cpp:225
namespace ns_hkbInternal_hks_os_remove {
struct HksObject {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct lua_State {
    uint64_t m_flags;
    uint64_t m_next;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    HksObject* begin;
    HksObject* end;
};

void* hkbInternal_luaL_checklstring(lua_State* state, uint32_t index, uint32_t unused);
int hkbInternal_hksf_remove(void* handle);
void hkbInternal_hks_pushstrerror(lua_State* state, void* handle);

int hkbInternal_hks_os_remove(lua_State* s)
{
    void* handle = hkbInternal_luaL_checklstring(s, 1, 0);
    if (hkbInternal_hksf_remove(handle)) {
        HksObject* begin = s->begin;
        HksObject* end = s->end;
        while (begin < end) {
            begin->unk00 = 0;
            begin += 1;
        }
        end->unk00 = 0;
        s->begin = end + 1;
        hkbInternal_hks_pushstrerror(s, handle);
        return 3;
    }
    HksObject* begin = s->begin;
    HksObject* end = s->end;
    while (begin < end) {
        begin->unk00 = 0;
        begin += 1;
    }
    end->unk08 = 1;
    end->unk00 = 1;
    s->begin = end + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_os_remove

// @f4 0x141a3d110  Havok/script/vm/virtualmachine/lib/lib-os.cpp:251
namespace ns_hkbInternal_hks_os_rename {
struct lua_State
{
    uint8_t pad0[0x48];
    void* m48;
    void* m50;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

void* hkbInternal_luaL_checklstring(void*, int, int) throw();
int hkbInternal_hksf_rename(void*, void*) throw();
void hkbInternal_hks_pushstrerror(lua_State*, char const*) throw();

int hkbInternal_hks_os_rename(lua_State* s)
{
    char const* from = (char const*)hkbInternal_luaL_checklstring(s, 0 + 1, 0);
    char const* to = (char const*)hkbInternal_luaL_checklstring(s, 0 + 2, 0);
    int result3 = hkbInternal_hksf_rename((void*)from, (void*)to);
    if (result3 != 0)
    {
        void* cur = s->m48;
        void* end = s->m50;
        if (cur < end)
        {
            do
            {
                *(int*)cur = 0;
                cur = (uint8_t*)cur + 0x10;
            } while (cur < end);
        }
        *(int*)end = 0;
        s->m48 = (uint8_t*)end + 0x10;
        hkbInternal_hks_pushstrerror(s, from);
        return 3;
    }
    void* cur2 = s->m48;
    void* end2 = s->m50;
    if (cur2 < end2)
    {
        do
        {
            *(int*)cur2 = 0;
            cur2 = (uint8_t*)cur2 + 0x10;
        } while (cur2 < end2);
    }
    Object3* value12 = (Object3*)end2;
    Object3* next = (Object3*)((uint8_t*)end2 + 0x10);
    value12->m8 = 1;
    value12->m0 = 1;
    s->m48 = next;
    return 1;
}
}   // namespace ns_hkbInternal_hks_os_rename

// @f4 0x141a3d1e0  Havok/script/vm/virtualmachine/lib/lib-os.cpp:269
namespace ns_hkbInternal_hks_settimetable {
// src: PC_PDB_2019 0x141a3d1e0

// The Lua field-setting routine this helper tail-calls; the key is passed as a pointer-sized value.
void hkbInternal_hksi_lua_setfield(void* s, int tableIndex, void* key);

// The script state's stack: a small header, then the write cursor at +0x48.
struct lua_State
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
    void* m_cursor;  // 48
};

// A stack entry: the type tag at 0, an unknown dword at 4, and the value at 8.
struct StackEntry
{
    int m_type;  // 00
    int m_padding;  // 04
    float m_value;  // 08
    int m_trailingPadding;  // 0c
};

// Sets a named field on a timetable: pushes an integer type tag (3) and the value converted
// from int to float, then delegates to the Lua field setter.
void hks_settimetable(lua_State* s, void* key, int value)
{
    StackEntry* entry = (StackEntry*)s->m_cursor;
    entry->m_type = 3;
    entry->m_value = (float)value;
    s->m_cursor = entry + 1;
    hkbInternal_hksi_lua_setfield(s, -2, key);
}
}   // namespace ns_hkbInternal_hks_settimetable

// @f4 0x141a3d220  Havok/script/vm/virtualmachine/lib/lib-os.cpp:275
namespace ns_hkbInternal_hks_os_date {
namespace hkbInternal {

struct HksObject {
    int m_type;
    int m_pad0;
    int m_value;
    int m_pad1;
};

struct ApiStack {
    HksObject* m_top;
};

struct lua_State {
    char m_pad0[0x48];
    ApiStack m_apistack;
};

const char* __cdecl luaL_optlstring(lua_State* L, int n, const char* def, size_t* len);
int __cdecl luaL_optinteger(lua_State* L, int n, int def);
void __cdecl hksi_lua_pushlstring(lua_State* L, const char* s, size_t len);
void __cdecl hksi_lua_setfield(lua_State* L, int idx, const char* name);

} // namespace hkbInternal

extern "C" {
void hkbInternal_lua_createtable(hkbInternal::lua_State* L, int narr, int nrec);
void hkbInternal_hks_settimetable(hkbInternal::lua_State* L, const char* name, int value);
}

namespace hkbInternal {
namespace hks {

static inline void pushBoolean(lua_State* L, int value) {
    HksObject* top = L->m_apistack.m_top;
    top->m_value = value;
    top->m_type = 1;
    L->m_apistack.m_top = top + 1;
}

// src: PC_PDB_2019 0x141a3d220
int os_date(lua_State* s) {
    const char* strtime = luaL_optlstring(s, 1, "", NULL);
    __time64_t timer = (__time64_t)luaL_optinteger(s, 2, -1);
    if (timer == (__time64_t)-1)
        timer = _time64(NULL);

    struct tm gtnp;
    if (*strtime == '!') {
        ++strtime;
        _gmtime64_s(&gtnp, &timer);
    } else {
        _localtime64_s(&gtnp, &timer);
    }

    if (*strtime == 0) {
        strtime = "%c";
    } else if (*strtime == '*' && strtime[1] == 't' && strtime[2] == 0) {
        hkbInternal_lua_createtable(s, 10, 1);
        hkbInternal_hks_settimetable(s, "year", gtnp.tm_year + 1900);
        hkbInternal_hks_settimetable(s, "month", gtnp.tm_mon + 1);
        hkbInternal_hks_settimetable(s, "day", gtnp.tm_mday);
        hkbInternal_hks_settimetable(s, "hour", gtnp.tm_hour);
        hkbInternal_hks_settimetable(s, "min", gtnp.tm_min);
        hkbInternal_hks_settimetable(s, "sec", gtnp.tm_sec);
        hkbInternal_hks_settimetable(s, "wday", gtnp.tm_wday + 1);
        hkbInternal_hks_settimetable(s, "yday", gtnp.tm_yday + 1);
        int isdst = gtnp.tm_isdst;
        if (isdst >= 0) {
            pushBoolean(s, isdst > 0);
            hksi_lua_setfield(s, -2, "isdst");
        }
        return 1;
    }

    char buff[1024];
    if (strftime(buff, sizeof(buff), strtime, &gtnp)) {
        hksi_lua_pushlstring(s, buff, strlen(buff));
    } else {
        HksObject* top = s->m_apistack.m_top;
        top->m_type = 0;
        ++top;
        s->m_apistack.m_top = top;
    }
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_os_date

// @f4 0x141a3d430  Havok/script/vm/virtualmachine/lib/lib-os.cpp:357
namespace ns_hkbInternal_hks_gettimetablefield {
namespace hkbInternal
{

// src: Reasoned layout from the script object tag and value.
enum HksObjectType : uint32_t
{
    HKS_TNIL = 0,
    HKS_TYPE_MASK = 0xf
};

struct HksObject
{
    HksObjectType type;
    union
    {
        float number;
        void* pointer;
    } value;
};

namespace hks
{

// src: Reasoned layouts for the script state's allocation header and stacks.
struct ChunkHeader
{
    uint32_t flags;
    uint32_t size;
    ChunkHeader* next;
};

struct HksGlobal;
struct hksInstruction;

class CallStack
{
    struct ActivationRecord;

    ActivationRecord* records;
    ActivationRecord* lastRecord;
    ActivationRecord* current;
    const hksInstruction* currentLuaPC;
    const hksInstruction* hookReturnAddress;
    int hookLevel;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* allocTop;
    HksObject* bottom;

    HksObject* adjustTop(ptrdiff_t offset)
    {
        return top += offset;
    }

    void pushAt(HksObject* slot, const HksObject& value)
    {
        *slot++ = value;
        top = slot;
    }
};

}

struct lua_State
{
    hks::ChunkHeader chunkHeader;
    hks::HksGlobal* global;
    hks::CallStack callStack;
    hks::ApiStack apiStack;
};

static_assert(sizeof(HksObject) == 0x10, "Script stack entry size");
static_assert(offsetof(lua_State, apiStack) == 0x48, "Script API stack offset");

// src: PC_PDB_2019 0x141a52750
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t length);
// src: PC_PDB_2019 0x141a0b680
HksObject hks_obj_getfield(lua_State* s, HksObject table, HksObject key);
// src: PC_PDB_2019 0x141a0ac20
int hks_obj_isnumber(lua_State* s, const HksObject* object);
// src: PC_PDB_2019 0x141a0ace0
float hks_obj_tonumber(lua_State* s, const HksObject* object);
// src: PC_PDB_2019 0x141a0f9b0
int luaL_error(lua_State* s, const char* format, ...);

namespace hks
{

// src: Reasoned names for the script API's stack operations.
// Q14: Keep the availability predicate separate from the numeric check.
inline bool hasValueOnTop(lua_State* s)
{
    const HksObject* top = s->apiStack.top - 1;
    return top >= s->apiStack.base && (top->type & HKS_TYPE_MASK) != HKS_TNIL;
}

inline int isNumberOnTop(lua_State* s)
{
    const HksObject* top = s->apiStack.top - 1;
    if (!hasValueOnTop(s))
        return 0;
    return top >= s->apiStack.base ? hks_obj_isnumber(s, top) : 0;
}

inline float toNumberOnTop(lua_State* s)
{
    HksObject* top = s->apiStack.top - 1;
    if (top < s->apiStack.base)
        return 0.0f;
    return hks_obj_tonumber(s, top);
}

// src: PC_PDB_2019 0x141a3d430
int gettimetablefield(lua_State* s, const char* k, int optional, int defau)
{
    HksObject table = *s->apiStack.base;
    if (k == nullptr)
    {
        HksObject* top = s->apiStack.top;
        (top++)->type = HKS_TNIL;
        s->apiStack.top = top;
    }
    else
    {
        hksi_lua_pushlstring(s, k, strlen(k));
    }

    HksObject key = s->apiStack.top[-1];
    HksObject field = hks_obj_getfield(s, table, key);
    s->apiStack.pushAt(s->apiStack.adjustTop(-1), field);

    if (!optional && !isNumberOnTop(s))
        return luaL_error(s, "%s must be in the table", k);

    if (isNumberOnTop(s))
        defau = static_cast<int>(toNumberOnTop(s));
    --s->apiStack.top;
    return defau;
}

}
}
}   // namespace ns_hkbInternal_hks_gettimetablefield

// @f4 0x141a3d580  Havok/script/vm/virtualmachine/lib/lib-os.cpp:377
namespace ns_hkbInternal_hks_os_time {
namespace hkbInternal {
struct HksObject {
  int type;
  union {
    void *pointer;
    float number;
    int boolean;
  } value;
  int truth() const {
    unsigned t = type & 15;
    return t && (t != 1 || value.boolean != 0);
  }
};
struct lua_State {
  char stateHeader[0x48];
  HksObject *top;
  HksObject *base;
  int truth(int index) {
    HksObject *p = top + index;
    if (p < base)
      return 0;
    return p->truth();
  }
};
void hksL_checktable(lua_State *, int);
void hksi_lua_pushlstring(lua_State *, const char *, size_t);
HksObject hks_obj_getfield(lua_State *, HksObject, HksObject);
int luaL_error(lua_State *, const char *, ...);
} // namespace hkbInternal
using namespace hkbInternal;
extern int hkbInternal_hks_gettimetablefield(lua_State *, const char *, int, int);

namespace hkbInternal {
namespace hks {
// src: PC_PDB_2019 0x141a3d580
int os_time(lua_State *s) {
  __time64_t result;
  if (static_cast<int>(s->top - s->base) == 0) {
    result = _time64(0);
  } else {
    struct tm time;
    hksL_checktable(s, 1);
    time.tm_year = hkbInternal_hks_gettimetablefield(s, "year", 0, 0) - 1900;
    time.tm_mon = hkbInternal_hks_gettimetablefield(s, "month", 0, 0) - 1;
    time.tm_mday = hkbInternal_hks_gettimetablefield(s, "day", 0, 0);
    time.tm_hour = hkbInternal_hks_gettimetablefield(s, "hour", 1, 0);
    time.tm_min = hkbInternal_hks_gettimetablefield(s, "min", 1, 0);
    time.tm_sec = hkbInternal_hks_gettimetablefield(s, "sec", 1, 0);
    HksObject table = *s->base;
    hksi_lua_pushlstring(s, "isdst", 5);
    HksObject field = hks_obj_getfield(s, table, s->top[-1]);
    HksObject *out = s->top;
    s->top = out - 1;
    out--;
    *out++ = field;
    s->top = out;
    HksObject *slot = s->top - 1;
    if (slot >= s->base && !(slot->type & 15))
      time.tm_isdst = -1;
    else
      time.tm_isdst = s->truth(-1);
    s->top = slot;
    result = _mktime64(&time);
    if (result == -1)
      return luaL_error(s,
                        "error in getting time for year(%d), month(%d), "
                        "day(%d), hours(%d), minute(%d), and second(%d)",
                        time.tm_year, time.tm_mon, time.tm_mday, time.tm_hour,
                        time.tm_min, time.tm_sec);
  }
  HksObject *out = s->top;
  out->type = 3;
  out->value.number = static_cast<float>(static_cast<int>(result));
  s->top = out + 1;
  return 1;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_os_time

// @f4 0x141a3d7a0  Havok/script/vm/virtualmachine/lib/lib-os.cpp:413
namespace ns_hkbInternal_hks_os_difftime {
struct EvalContext;

struct HksObject {
    uint32_t kind;
    uint32_t unk04;
    float seconds;
    uint32_t unk0c;
};

struct lua_State {
    uint8_t unk00[0x48];
    HksObject* writeCursor;
    HksObject* usedEnd;
};

extern double (*imp_difftime64)(int64_t time1, int64_t time0);
int hkbInternal_luaL_checkinteger(EvalContext*,int);

int hkbInternal_hks_os_difftime(lua_State* s)
{
    int64_t endTime = hkbInternal_luaL_checkinteger((EvalContext*)s, 1);
    int64_t startTime = hkbInternal_luaL_checkinteger((EvalContext*)s, 2);

    HksObject* usedEnd = s->usedEnd;
    HksObject* cursor = s->writeCursor;
    while (cursor < usedEnd)
    {
        cursor->kind = 0;
        ++cursor;
    }
    s->writeCursor = usedEnd;

    float seconds = 0.0f;
    seconds = (float)imp_difftime64(endTime, startTime);
    HksObject* record = s->writeCursor;
    record->kind = 3;
    record->seconds = seconds;
    s->writeCursor = record + 1;

    return 1;
}
}   // namespace ns_hkbInternal_hks_os_difftime

// @f4 0x141a3d830  Havok/script/vm/virtualmachine/lib/lib-os.cpp:422
namespace ns_hkbInternal_hks_os_setlocale {
// src: PC_PDB_2019 0x141a3d830, hkbScriptInternal.obj
// ref: Lua 5.1.5 loslib.c os_setlocale (MIT), adapted for Havok Script (hkbInternal::hks)

namespace hkbInternal {

union HksValue
{
	void* ptr;
	float number;
	int boolean;
};

struct HksObject
{
	unsigned int t;
	HksValue v;
};

namespace hks {
struct ApiStack
{
	HksObject* top;
	HksObject* base;
	HksObject* __restrict alloc_top;
	HksObject* bottom;
};
}

struct lua_State
{
	char pad[0x48];
	hks::ApiStack m_apistack;
};

int luaL_checkoption(lua_State* s, int narg, char const * def, char const * const * const lst);
void luaL_checkany(lua_State* s, int narg);
int luaL_typerror(lua_State* s, int narg, const char* tname);
const char* hks_obj_tolstring(lua_State* s, HksObject* o, size_t* len);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

__forceinline const char* lua_tolstring(lua_State* s, int narg)
{
	HksObject* o = s->m_apistack.base + (narg - 1);
	if (o >= s->m_apistack.top)
	{
		return NULL;
	}
	return hks_obj_tolstring(s, o, NULL);
}

__forceinline const char* luaL_checkstring(lua_State* s, int narg)
{
	HksObject* o = s->m_apistack.base + (narg - 1);
	if (o >= s->m_apistack.top || ((o->t & 0xf) - 3u) > 1u)
	{
		luaL_typerror(s, narg, "string or nil");
		return NULL;
	}
	return lua_tolstring(s, narg);
}

__forceinline const char* luaL_optstring(lua_State* s, int narg, const char* def)
{
	if ((int)(s->m_apistack.top - s->m_apistack.base) == 0)
	{
		HksObject* t = s->m_apistack.top;
		t->t = 0;
		s->m_apistack.top = t + 1;
	}
	luaL_checkany(s, narg);
	HksObject* o = s->m_apistack.base + (narg - 1);
	if (o >= s->m_apistack.top)
	{
		luaL_typerror(s, narg, "string or nil");
		return def;
	}
	if ((o->t & 0xf) == 0)
	{
		return def;
	}
	return luaL_checkstring(s, narg);
}

}

extern "C" __declspec(dllimport) char* setlocale(int category, const char* locale);
extern char const * const s_os_setlocale_categorynames[];
extern const int s_os_setlocale_categories[];

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a3d830 hkbInternal::hks::os_setlocale
int os_setlocale(lua_State* s)
{
	const char* locale = NULL;
	int op = luaL_checkoption(s, 2, "all", s_os_setlocale_categorynames);
	locale = luaL_optstring(s, 1, locale);

	HksObject* t = s->m_apistack.top;
	HksObject* newTop = s->m_apistack.base;
	while (t < newTop)
	{
		t->t = 0;
		++t;
	}
	s->m_apistack.top = newTop;

	const char* res = setlocale(s_os_setlocale_categories[op], locale);
	if (res == NULL)
	{
		HksObject* t2 = s->m_apistack.top;
		t2->t = 0;
		s->m_apistack.top = t2 + 1;
	}
	else
	{
		hksi_lua_pushlstring(s, res, strlen(res));
	}
	return 1;
}

}}
}   // namespace ns_hkbInternal_hks_os_setlocale

// @f4 0x141a3d970  Havok/script/vm/virtualmachine/lib/lib-package.cpp:26
namespace ns_hkbInternal_hks_getPathString {
// Havok Script (hks) stack layouts as in the submitted siblings 0x141a3db00 / 0x141a3d580.
namespace hkbInternal {
struct HksObject {
    int t;
    union {
        void* pointer;
        double number;
        unsigned __int64 bits;
    } v;
};
struct lua_State {
    char stateHeader[72];
    HksObject *top, *base;
    char stackBounds[24];
    HksObject globals;   // 0x70
};
const char* luaL_checklstring(lua_State*, int, unsigned __int64*);
void hksi_lua_pushlstring(lua_State*, const char*, unsigned __int64);
HksObject hks_obj_getfield(lua_State*, HksObject, HksObject);
int luaL_error(lua_State*, const char*, ...);
}
using namespace hkbInternal;

// No PDB facts for this address: the package field reader of the hks package library (loadlib), written under its
// address name. The game inlines the hks getfield / type / pushstring / pop macros, so they are written out here.
const char* hkbInternal_hks_getPathString(lua_State* s, const char* pathType)
{
    HksObject globals = s->globals;
    hksi_lua_pushlstring(s, "package", 7);
    {
        HksObject value = hks_obj_getfield(s, globals, s->top[-1]);
        HksObject* out = s->top;
        s->top = out - 1;
        out--;
        *out++ = value;
        s->top = out;
    }
    if (!(s->top - 1 >= s->base && ((s->top[-1].t & 15) == 5 || (s->top[-1].t & 15) == 12)))
        luaL_error(s, "global 'package' should be a table");
    HksObject package = s->top[-1];
    if (!pathType) {
        HksObject* out = s->top;
        out->t = 0;
        s->top = out + 1;
    } else
        hksi_lua_pushlstring(s, pathType, strlen(pathType));
    {
        HksObject value = hks_obj_getfield(s, package, s->top[-1]);
        HksObject* out = s->top;
        s->top = out - 1;
        out--;
        *out++ = value;
        s->top = out;
    }
    const char* path = luaL_checklstring(s, -1, 0);
    s->top -= 2;
    return path;
}
}   // namespace ns_hkbInternal_hks_getPathString

// @f4 0x141a3dab0  Havok/script/vm/virtualmachine/lib/lib-package.cpp:39
extern char str_r;

void* hkbInternal_lua_getallocf(void* context, void** outValue);
void* hkbInternal_hksf_fopen(void* owner, void* registry, void* value, void* local);
void hkbInternal_hksf_fclose(void* object, bool flag);

int hkbInternal_hks_fileExist(void* context, void* owner)
{
    void* local;
    void* value = hkbInternal_lua_getallocf(context, &local);
    void* object = hkbInternal_hksf_fopen(owner, &str_r, value, local);
    if (object != 0) {
        hkbInternal_hksf_fclose(object, true);
        return 1;
    }
    return 0;
}

// @f4 0x141a3db00  Havok/script/vm/virtualmachine/lib/lib-package.cpp:56
namespace ns_hkbInternal_hks_preloader {
namespace hkbInternal {
struct HksObject {
  int t;
  union {
    void *pointer;
    double number;
    unsigned __int64 bits;
  } v;
};
struct lua_State {
  char stateHeader[72];
  HksObject *top, *base;
  char stackBounds[24];
  HksObject globals;
};
const char *luaL_checklstring(lua_State *, int, unsigned __int64 *);
void hksi_lua_pushlstring(lua_State *, const char *, unsigned __int64);
HksObject hks_obj_getfield(lua_State *, HksObject, HksObject);
int luaL_error(lua_State *, const char *, ...);
void luaL_argcheck(lua_State *, int, int, const char *);
inline void getField(lua_State *s, HksObject table, const char *key) {
  if (!key) {
    HksObject *out = s->top;
    out->t = 0;
    s->top = out + 1;
  } else
    hksi_lua_pushlstring(s, key, strlen(key));
  HksObject value = hks_obj_getfield(s, table, s->top[-1]);
  HksObject *out = s->top;
  s->top = out - 1;
  out--;
  *out++ = value;
  s->top = out;
}
inline int type(lua_State *s) {
  return s->top - 1 >= s->base ? (s->top[-1].t & 15) : -1;
}
inline void removeSecond(lua_State *s) {
  HksObject *top = s->top;
  HksObject *item = top - 2;
  for (int i = 0; i < 2; ++i, ++item)
    *item = item[1];
  s->top = top - 1;
}
namespace hks {
// src: PC_PDB_2019 0x141a3db00
int preloader(lua_State *s) {
  const char *name = luaL_checklstring(s, 1, 0);
  getField(s, s->globals, "package");
  int t = type(s);
  if (t != 5 && t != 12)
    luaL_error(s, "global 'package' should be a table");
  getField(s, s->top[-1], "preload");
  t = type(s);
  if (t != 5 && t != 12)
    luaL_error(s, "'package.preload' must be a table");
  getField(s, s->top[-1], name);
  if (s->top - 1 >= s->base && !(s->top[-1].t & 15)) {
    s->top -= 3;
    return 0;
  }
  removeSecond(s);
  removeSecond(s);
  int callable = false;
  HksObject *function = s->top - 1;
  if (function >= s->base) {
    unsigned kind = function->t & 15u;
    callable = (kind - 9 <= 1);
  }
  luaL_argcheck(s, callable, 1, "preloader expects a function");
  return 1;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_preloader

// @f4 0x141a3dd80  Havok/script/vm/virtualmachine/lib/lib-package.cpp:84
namespace ns_hkbInternal_hks_getNextFile {
// src: PC_PDB_2019 0x141a3dd80
namespace hkbInternal {
namespace hks {

size_t getNextFile(const char* sPath, char* buff, const char* name, __int64 index)
{
    size_t nameLen = strlen(name);
    size_t pathLen = strlen(sPath);
    if (index >= pathLen)
    {
        return (size_t)-1;
    }

    const char* start = sPath + index;
    while (*start == ';' || *start == ' ' || *start == '\t' || *start == '\n' || *start == '\r')
    {
        ++start;
    }

    const char* p = start;
    while (*p != '\0' && *p != '?')
    {
        if (*p == ';')
        {
            size_t len = p - start;
            memcpy(buff, start, len);
            buff[len] = '\0';
            return p - sPath;
        }
        ++p;
    }

    size_t len = p - start;
    memcpy(buff, start, len);
    buff += len;
    memcpy(buff, name, nameLen);
    buff += nameLen;
    *buff = '\0';

    if (*p != '\0')
    {
        ++p;
        start = p;
        while (*p != '\0' && *p != ';')
        {
            ++p;
        }
        size_t tailLen = p - start;
        memcpy(buff, start, tailLen);
        buff[tailLen] = '\0';
    }

    return p - sPath;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_getNextFile

// @f4 0x141a3deb0  Havok/script/vm/virtualmachine/lib/lib-package.cpp:144
namespace ns_hkbInternal_hks_load_dll {
extern "C" __declspec(dllimport) void* __stdcall LoadLibraryA(const char* lpLibFileName);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* lpProcName);

namespace hkbInternal {
struct lua_State;
void hks_pushcclosure(lua_State* L, int (*fn)(lua_State*), int n, const char* name, int a, int b);

namespace hks {
// src: PC_PDB_2019 0x141a3deb0
int load_dll(lua_State* s, const char* filename, const char* func_name);
}
}

int hkbInternal::hks::load_dll(lua_State* s, const char* filename, const char* func_name)
{
    void* dll = LoadLibraryA(filename);
    if (dll)
    {
        void* func = GetProcAddress(dll, func_name);
        if (func)
        {
            hks_pushcclosure(s, (int (*)(lua_State*))func, 0, func_name, 0, 0);
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_load_dll

// @f4 0x141a3df20  Havok/script/vm/virtualmachine/lib/lib-package.cpp:175
namespace ns_hkbInternal_hks_vm_loader {
// src: PC_PDB_2019 0x141a3df20
// hkbInternal::hks::vm_loader (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): the package loader that looks
// the module name up along package.path and loads the first file found.

namespace hkbInternal
{
    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    // src: PC_PDB_2019 (hks::ApiStack)
    struct ApiStack
    {
        HksObject* top;         // 00
        HksObject* base;        // 08
        HksObject* alloc_top;   // 10
        HksObject* bottom;      // 18
    };

    // src: PC_PDB_2019 (lua_State, reduced)
    struct lua_State
    {
        void* m_header[2];      // 00 (ChunkHeader)
        void* m_global;         // 10
        void* m_callStack[6];   // 18 (hks::CallStack)
        ApiStack m_apistack;    // 48
    };

    const char* luaL_checklstring(lua_State* s, int narg, size_t* len);
    int luaL_loadfile(lua_State* s, const char* filename);   // hksi_luaL_loadstring (static in its unit)
    void replace_with_slash(char* str, char from, char to);

namespace hks
{
    extern const char str_path[];   // "path"

    // Static helpers of this unit (hks::getPathString, hks::fileExist, hks::getNextFile).
    const char* hkbInternal_hks_getPathString(lua_State* s, const char* fieldName);
    int hkbInternal_hks_fileExist(lua_State* s, const char* filename);
    __int64 getNextFile(const char* path, char* filename, const char* name, __int64 pos);

    // src: PC_PDB_2019 0x141a3df20
    int vm_loader(lua_State* s)
    {
        char pname[256];
        char filename[256];
        const char* name = luaL_checklstring(s, 1, 0);
        const char* path = hkbInternal_hks_getPathString(s, str_path);
        memcpy(pname, name, strlen(name) + 1);
        replace_with_slash(pname, '.', '\\');
        for (__int64 pos = getNextFile(path, filename, pname, 0); pos != -1; pos = getNextFile(path, filename, pname, pos))
        {
            if (hkbInternal_hks_fileExist(s, filename))
            {
                if (luaL_loadfile(s, filename))
                {
                    --s->m_apistack.top;
                    return 0;
                }
                return 1;
            }
        }
        return 0;
    }
}
}
}   // namespace ns_hkbInternal_hks_vm_loader

// @f4 0x141a3e020  Havok/script/vm/virtualmachine/lib/lib-package.cpp:211
namespace ns_hkbInternal_hks_createFunctionName {
extern char* (__cdecl* imp_strchr)(const char* s, int c);
extern const char str_luaopen[];
extern const char str_s_s[];

int hkbInternal_hkss_stringPrint(void* buf, int size, const char* fmt, const char* prefix, const char* name);
void hkbInternal_replace_with_slash(void* buf, char from, char to);

void hkbInternal_hks_createFunctionName(void* fname, const char* name)
{
    const char* base = name;
    const char* dot = imp_strchr(name, 0x2d);
    if (dot != 0)
        base = dot + 1;

    hkbInternal_hkss_stringPrint(fname, 0x100, str_s_s, str_luaopen, base);
    hkbInternal_replace_with_slash(fname, '.', '_');
}
}   // namespace ns_hkbInternal_hks_createFunctionName

// @f4 0x141a3e090  Havok/script/vm/virtualmachine/lib/lib-package.cpp:222
extern uint64_t hkbInternal_hks_getNextFile(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t hkbInternal_hks_load_dll(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_createFunctionName(uint64_t);

uint64_t hkbInternal_hks_general_c_loader(uint64_t s,uint64_t name,uint64_t pname,uint64_t searchPath)
{
  int dll;
  int64_t nextFile;
  uint8_t buffer208 [256];
  uint8_t buffer108 [256];

  hkbInternal_hks_createFunctionName((uint64_t)(buffer108));
  nextFile = hkbInternal_hks_getNextFile((uint64_t)(searchPath), (uint64_t)(buffer208), (uint64_t)(pname), (uint64_t)(0));
  while( true ) {
    if (nextFile == -1) {
      return 0;
    }
    dll = (int)hkbInternal_hks_load_dll((uint64_t)(s), (uint64_t)(buffer208), (uint64_t)(buffer108));
    if (dll != 0) break;
    nextFile = hkbInternal_hks_getNextFile((uint64_t)(searchPath), (uint64_t)(buffer208), (uint64_t)(pname), (uint64_t)(nextFile));
  }
  return 1;
}

// @f4 0x141a3e140  Havok/script/vm/virtualmachine/lib/lib-package.cpp:243
namespace ns_hkbInternal_hks_c_loader {
namespace hkbInternal {

struct lua_State;

const char* luaL_checklstring(lua_State* L, int narg, size_t* len);
void replace_with_slash(char* path, char from, char to);

namespace hks {

const char* hkbInternal_hks_getPathString(lua_State* s, const char* name);
int hkbInternal_hks_general_c_loader(lua_State* s, const char* name, const char* filename, const char* path);

// src: PC_PDB_2019 0x141a3e140
int c_loader(lua_State* s)
{
    const char* pname = luaL_checklstring(s, 1, 0);
    const char* cpath = hkbInternal_hks_getPathString(s, "cpath");
    char filename[0x100];
    memcpy(filename, pname, strlen(pname) + 1);
    replace_with_slash(filename, '.', 0x5c);
    return hkbInternal_hks_general_c_loader(s, pname, filename, cpath);
}

}}
}   // namespace ns_hkbInternal_hks_c_loader

// @f4 0x141a3e1e0  Havok/script/vm/virtualmachine/lib/lib-package.cpp:254
namespace ns_hkbInternal_hks_all_in_one_name {
void hkbInternal_hks_all_in_one_name(char* pname, char* name)
{
    char* dot = strchr(name, '.');
    size_t length;
    if (dot != 0) {
        length = dot - name;
    } else {
        length = strlen(name);
    }
    memcpy(pname, name, length);
    pname[length] = 0;
}
}   // namespace ns_hkbInternal_hks_all_in_one_name

// @f4 0x141a3e250  Havok/script/vm/virtualmachine/lib/lib-package.cpp:262
namespace ns_hkbInternal_hks_all_in_one_loader {
namespace hkbInternal {
    struct lua_State;
}

void* hkbInternal_hks_getPathString(hkbInternal::lua_State*, char*);  // hkbInternal::hks::getPathString (src: PDB 1.10.155)
int hkbInternal_hks_general_c_loader(hkbInternal::lua_State*, const char*, uint8_t*, void*);  // hkbInternal::hks::general_c_loader (src: PDB 1.10.155)
void hkbInternal_hks_all_in_one_name(uint8_t*, const char*);  // hkbInternal::hks::all_in_one_name (src: PDB 1.10.155)

namespace hkbInternal { namespace hks {
    int all_in_one_loader(hkbInternal::lua_State*);
}}

namespace hkbInternal {
    // src: PC_PDB_2019 0x141a0f680
    const char* luaL_checklstring(hkbInternal::lua_State*, int, unsigned __int64*);
}

// src: PDB 1.10.155 (function name, parameter names)
int hkbInternal::hks::all_in_one_loader(hkbInternal::lua_State* s)
{
    int value;
    const char* object;
    void* entry;
    uint8_t pname[256];

    object = hkbInternal::luaL_checklstring(s, 1, NULL);
    entry = hkbInternal_hks_getPathString(s, "cpath");
    hkbInternal_hks_all_in_one_name(pname, object);
    value = hkbInternal_hks_general_c_loader(s, object, pname, entry);
    return value;
}
}   // namespace ns_hkbInternal_hks_all_in_one_loader

// @f4 0x141a3e2d0  Havok/script/vm/virtualmachine/lib/lib-package.cpp:272
#pragma push_macro("str_empty")
#pragma push_macro("str_package_loaders")
namespace ns_hkbInternal_hks_findloader {
namespace hkbInternal {

struct HksObject {
    unsigned int t;
    unsigned int pad;
    long long v;
};

namespace hks {
struct ApiStack {
    HksObject* m_top;
    HksObject* m_bottom;
    HksObject* m_max;
    HksObject* m_base;
};
}

struct lua_State {
    char m_header[0x18];
    char m_callStack[0x48 - 0x18];
    hks::ApiStack m_apistack;
};

const char* luaL_findtable(lua_State* s, int idx, const char* fname, int szhint);
uint64_t hks_obj_objlen(lua_State* s, const HksObject* obj);
HksObject hks_obj_newlstringhashed(lua_State* s, const char* str, uint64_t len, unsigned int hash);
void hks_obj_rawgeti(lua_State* s, const HksObject* table, int index, HksObject* out);
void lua_call(lua_State* s, int nargs, int nresults);
void lua_concat(lua_State* s, int n);

extern "C" char str_OnDeleteExtra[0x10];
#define str_empty (&str_OnDeleteExtra[0x10])
extern "C" char str_package_loaders_at_10[0x10];
#define str_package_loaders (&str_package_loaders_at_10[0x10])

__forceinline HksObject* StackSlot(lua_State* s, int idx)
{
    return s->m_apistack.m_top + idx;
}

// src: PC_PDB_2019 0x141a3e2d0
int hkbInternal_hks_findloader(lua_State* s)
{
    luaL_findtable(s, -10002, str_package_loaders, 0);
    int n;
    if (s->m_apistack.m_bottom + 2 >= s->m_apistack.m_top)
        n = 0;
    else
        n = (int)hks_obj_objlen(s, s->m_apistack.m_bottom + 2);
    HksObject msg = hks_obj_newlstringhashed(s, str_empty, 0, 0x6b6f7265);
    HksObject* pushed = s->m_apistack.m_top;
    *pushed = msg;
    ++pushed;
    s->m_apistack.m_top = pushed;
    for (int i = 1; i <= n; ++i) {
        HksObject* top = s->m_apistack.m_top;
        hks_obj_rawgeti(s, s->m_apistack.m_bottom + 2, i, top);
        ++top;
        s->m_apistack.m_top = top;
        *top = s->m_apistack.m_bottom[0];
        ++top;
        s->m_apistack.m_top = top;
        lua_call(s, 1, 1);
        HksObject* top2 = s->m_apistack.m_top;
        HksObject* obj = top2 - 1;
        s->m_apistack.m_top = top2;
        if (obj >= s->m_apistack.m_bottom && ((obj->t & 0xf) - 9) <= 1) {
            s->m_apistack.m_bottom[2] = *obj;
            s->m_apistack.m_top = obj;
            HksObject* limit = s->m_apistack.m_bottom + 3;
            while (obj < limit) {
                obj->t = 0;
                ++obj;
            }
            s->m_apistack.m_top = limit;
            return 1;
        }
        if (obj >= s->m_apistack.m_bottom && ((obj->t & 0xf) - 3) <= 1)
            lua_concat(s, 2);
        else
            s->m_apistack.m_top = obj;
    }
    return 0;
}

}
}   // namespace ns_hkbInternal_hks_findloader
#pragma pop_macro("str_empty")
#pragma pop_macro("str_package_loaders")

// @f4 0x141a3e470  Havok/script/vm/virtualmachine/lib/lib-package.cpp:312
namespace ns_hkbInternal_hks_package_require {
namespace hkbInternal {
struct HksObject {
  int t;
  union {
    void *pointer;
    double number;
    int boolean;
    unsigned __int64 bits;
  } v;
};
struct lua_State {
  char stateHeader[16];
  struct GlobalState {
    char state[456];
    HksObject registry;
  } *global;
  char threadState[48];
  HksObject *top, *base;
  char stackBounds[24];
  HksObject globals;
};
const char *luaL_checklstring(lua_State *, int, unsigned __int64 *);
void hksi_lua_pushlstring(lua_State *, const char *, unsigned __int64);
HksObject hks_obj_getfield(lua_State *, HksObject, HksObject);
int luaL_error(lua_State *, const char *, ...);
inline void getField(lua_State *s, HksObject table, const char *key) {
  if (!key) {
    HksObject *out = s->top;
    out->t = 0;
    s->top = out + 1;
  } else
    hksi_lua_pushlstring(s, key, strlen(key));
  HksObject value = hks_obj_getfield(s, table, s->top[-1]);
  HksObject *out = s->top;
  s->top = out - 1;
  out--;
  *out++ = value;
  s->top = out;
}
const char *hks_obj_tolstring(lua_State *, HksObject *, unsigned __int64 *);
void hksi_lua_setfield(lua_State *, int, const char *);
void lua_call(lua_State *, int, int);
int hkbInternal_hks_findloader(lua_State *);
inline void pushString(lua_State *s, const char *name) {
  if (!name) {
    HksObject *out = s->top;
    out->t = 0;
    s->top = out + 1;
  } else
    hksi_lua_pushlstring(s, name, strlen(name));
}
namespace hks {
// src: PC_PDB_2019 0x141a3e470
int package_require(lua_State *s) {
  const char *name = luaL_checklstring(s, 1, 0);
  HksObject *end = s->base + 1;
  for (HksObject *p = s->top; p < end; ++p)
    p->t = 0;
  s->top = end;
  getField(s, s->global->registry, "_LOADED");
  getField(s, s->top[-1], name);
  if (s->top - 1 >= s->base && !(s->top[-1].t & 15)) {
    --s->top;
    if (!hkbInternal_hks_findloader(s)) {
      HksObject *arg = &s->top[-1];
      const char *err = arg < s->base ? 0 : hks_obj_tolstring(s, arg, 0);
      return luaL_error(s, "unable to load module \"%s\":%s", name, err);
    }
    HksObject *value = s->top;
    value->v.boolean = 1;
    value->t = 1;
    s->top = value + 1;
    hksi_lua_setfield(s, 2, name);
    pushString(s, name);
    lua_call(s, 1, 1);
    HksObject *top = s->top;
    HksObject *last = top - 1;
    if (last >= s->base && !(last->t & 15)) {
      s->top = top - 1;
      {
        HksObject table = s->base[1];
        const char *key = name;
        if (!key) {
          HksObject *out = s->top;
          out->t = 0;
          s->top = out + 1;
        } else
          hksi_lua_pushlstring(s, key, strlen(key));
        HksObject value = hks_obj_getfield(s, table, s->top[-1]);
        HksObject *out = s->top;
        s->top = out - 1;
        out--;
        *out++ = value;
        s->top = out;
      }
    } else {
      HksObject *out = s->top;
      *out++ = *last;
      s->top = out;
      hksi_lua_setfield(s, 2, name);
    }
  }
  return 1;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_package_require

// @f4 0x141a3e750  Havok/script/vm/virtualmachine/lib/lib-package.cpp:357
namespace ns_hkbInternal_hks_package_module_setfenv {
struct HksObject {
    uint64_t tagAndPad;
    uint64_t value;
};

struct lua_State {
    uint8_t unk00[0x48];
    HksObject* top;
    HksObject* base;
};

extern const char str_f_2[];

int hkbInternal_lua_getstack(lua_State* context, int mode, void* scratch);
int hkbInternal_lua_getinfo(lua_State* context, const char* name, void* scratch);
void hkbInternal_luaL_error(lua_State* context, const char* message);
void hkbInternal_hks_obj_setfenv(lua_State* context, HksObject* from, HksObject* to);

void hkbInternal_hks_package_module_setfenv(lua_State* s)
{
    uint8_t ar[0x250];
    HksObject* slot;
    HksObject* top;
    HksObject* newTop;
    HksObject* check;

    slot = s->top - 1;
    if (slot < s->base)
        goto callPath;
    if (((uint32_t)slot->tagAndPad & 0xf) == 0xa)
        goto errorPath;

callPath:
    if (!hkbInternal_lua_getstack(s, 1, ar))
        goto errorPath;
    if (hkbInternal_lua_getinfo(s, str_f_2, ar))
        goto successPath;

errorPath:
    hkbInternal_luaL_error(s, "'module' not called from a Lua function");

successPath:
    top = s->top;
    {
        uint64_t first = (top - 2)->tagAndPad;
        newTop = top + 1;
        top->tagAndPad = first;
        uint64_t second = (top - 2)->value;
        check = newTop - 2;
        top->value = second;
    }
    s->top = newTop;
    if (check >= s->base)
        hkbInternal_hks_obj_setfenv(s, check, newTop - 1);
    s->top -= 2;
}
}   // namespace ns_hkbInternal_hks_package_module_setfenv

// @f4 0x141a3e800  Havok/script/vm/virtualmachine/lib/lib-package.cpp:371
namespace ns_hkbInternal_hks_package_module {
extern char str_M_3[];

namespace hkbInternal
{
struct HksObject
{
    int type;
    unsigned __int64 value;
};

namespace hks
{
struct HksGlobal
{
    unsigned char unknown000[0x1c8];
    HksObject registry;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};
}

struct lua_State
{
    unsigned char unknown000[0x10];
    hks::HksGlobal* m_global;
    unsigned char unknown018[0x30];
    hks::ApiStack m_apistack;
};

const char* luaL_checklstring(lua_State* state, int index, unsigned __int64* length);
void hksi_lua_pushlstring(lua_State* state, const char* text, unsigned __int64 length);
HksObject hks_obj_getfield(lua_State* state, HksObject table, HksObject key);
const char* luaL_findtable(lua_State* state, int index, const char* name, int hint);
int luaL_error(lua_State* state, const char* format, ...);
void hksi_lua_setfield(lua_State* state, int index, const char* name);
void hksi_lua_pushvalue(lua_State* state, int index);
void lua_call(lua_State* state, int nargs, int nresults);

void hkbInternal_hks_package_module_setfenv(lua_State* state); // hkbInternal::hks::package_module_setfenv

namespace hks
{
// Q14: pushCopy and pushObject do the same push; one goes through the stack's address and one through the state, kept for the bytes.
static __forceinline void pushCopy(lua_State* state, const HksObject& object)
{
    hks::ApiStack* stack = &state->m_apistack;
    HksObject* top = stack->top;
    *top = object;
    stack->top = top + 1;
}

// The script API's settop, inlined.
static __forceinline void setTop(lua_State* state, int index)
{
    state->m_apistack.top = (index < 0 ? state->m_apistack.top + 1 : state->m_apistack.base) + index;
}

static __forceinline void popCount(lua_State* state, int count) { setTop(state, -count - 1); }

static __forceinline void pushObject(lua_State* state, const HksObject& object)
{
    HksObject* top = state->m_apistack.top;
    *top = object;
    state->m_apistack.top = top + 1;
}

static __forceinline void getTable(lua_State* state, const HksObject& table)
{
    const HksObject value = hks_obj_getfield(state, table, state->m_apistack.top[-1]);
    popCount(state, 1);
    pushObject(state, value);
}

static __forceinline void pushString(lua_State* state, const char* text)
{
    if (!text)
    {
        HksObject* top = state->m_apistack.top;
        top->type = 0;
        state->m_apistack.top = top + 1;
    }
    else
        hksi_lua_pushlstring(state, text, strlen(text));
}

static __forceinline void pushIndex(lua_State* state, int index)
{
    const HksObject* source = state->m_apistack.top + index;
    pushCopy(state, *source);
}

// src: PC_PDB_2019 0x141a3e800
int package_module(lua_State* s)
{
    const char* name = luaL_checklstring(s, 1, 0);
    HksObject registry = s->m_global->registry;
    int count = static_cast<int>(s->m_apistack.top - s->m_apistack.base);

    hksi_lua_pushlstring(s, "_LOADED", 7);
    getTable(s, registry);
    HksObject loaded = s->m_apistack.top[-1];
    pushString(s, name);
    getTable(s, loaded);
    HksObject* slot = s->m_apistack.top - 1;
    if (slot < s->m_apistack.base || ((slot->type & 0xf) != 5 && (slot->type & 0xf) != 12))
    {
        s->m_apistack.top = slot;
        if (luaL_findtable(s, -10002, name, 3))
            return luaL_error(s, "name conflict in global table for module \"%s\"", name);
        pushIndex(s, -1);
        hksi_lua_setfield(s, -3, name);
    }

    HksObject module = s->m_apistack.top[-1];
    hksi_lua_pushlstring(s, "_NAME", 5);
    getTable(s, module);
    HksObject* nameSlot = s->m_apistack.top - 1;
    int isNil = 0;
    if (nameSlot >= s->m_apistack.base)
        isNil = (nameSlot->type & 0xf) == 0;
    s->m_apistack.top = nameSlot;
    if (isNil)
    {
        pushObject(s, s->m_apistack.base[0]);
        hksi_lua_setfield(s, -2, "_NAME");
        pushIndex(s, -1);
        hksi_lua_setfield(s, -2, str_M_3);
        const char* dot = strrchr(name, '.');
        if (dot == 0)
            dot = name;
        else
            ++dot;
        hksi_lua_pushlstring(s, name, dot - name);
        hksi_lua_setfield(s, -2, "_PACKAGE");
    }

    pushIndex(s, -1);
    hkbInternal_hks_package_module_setfenv(s);

    for (int i = 2; i <= count; ++i)
    {
        hksi_lua_pushvalue(s, i);
        pushObject(s, s->m_apistack.top[-2]);
        lua_call(s, 1, 0);
    }
    return 0;
}
}
}
}   // namespace ns_hkbInternal_hks_package_module

// @f4 0x141a3eb40  Havok/script/vm/virtualmachine/lib/lib-package.cpp:450
namespace ns_hkbInternal_hks_package_loadlib {
// src: PC_PDB_2019 0x141a3eb40

namespace hkbInternal {
struct lua_State;

const char* luaL_checklstring(lua_State* L, int numArg, unsigned __int64* l);
} // namespace hkbInternal

extern "C" int hkbInternal_hks_load_dll(hkbInternal::lua_State* s, const char* path, const char* init);

namespace hkbInternal {
namespace hks {

int package_loadlib(lua_State* s) {
    const char* path = luaL_checklstring(s, 1, nullptr);
    const char* init = luaL_checklstring(s, 2, nullptr);
    return hkbInternal_hks_load_dll(s, path, init);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_package_loadlib

// @f4 0x141a3eb90  Havok/script/vm/virtualmachine/lib/lib-package.cpp:457
extern unsigned char str_index_2[];
void hkbInternal_lua_createtable(__int64, int, int);
int hkbInternal_hks_obj_getmetatable(__int64, __int64, __int64);
void hkbInternal_hks_obj_setmetatable(__int64, __int64, __int64);
void hkbInternal_luaL_checktype(__int64, int, int);
void hkbInternal_hksi_lua_setfield(__int64, int, __int64);

int hkbInternal_hks_package_seeall(__int64 obj)
{
    __int64 value;
    __int64 value2;
    __int64 ptr;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 ptr2;
    __int64 value6;
    unsigned int value7;
    hkbInternal_luaL_checktype(obj, 1, (unsigned int)(1 + 4));
    value = *(__int64*)(obj + 0x50);
    value2 = *(__int64*)(obj + 0x48);
    if ((unsigned __int64)value < (unsigned __int64)value2) {
        if ((unsigned int)hkbInternal_hks_obj_getmetatable(obj, value, value2) != 0) {
            *(__int64*)(obj + 0x48) = value2 + 16;
            goto done;
        }
    }
    hkbInternal_lua_createtable(obj, 0, 0);
    ptr = *(__int64*)(obj + 0x48);
    value3 = *(__int64*)(ptr - 0x10);
    value4 = ptr + 16;
    *(__int64*)ptr = value3;
    *(__int64*)(ptr + 8) = *(__int64*)(ptr - 8);
    value5 = *(__int64*)(obj + 0x50);
    *(__int64*)(obj + 0x48) = value4;
    if ((unsigned __int64)value5 < (unsigned __int64)value4) {
        hkbInternal_hks_obj_setmetatable(obj, value5, value4 + -16);
        *(__int64*)(obj + 0x48) += (__int64)-16;
    }
    done:
    ptr2 = *(__int64*)(obj + 0x48);
    *(__int64*)ptr2 = *(__int64*)(obj + 0x70);
    value6 = *(__int64*)(obj + 0x78);
    value7 = -2;
    *(__int64*)(ptr2 + 8) = value6;
    *(__int64*)(obj + 0x48) = ptr2 + 16;
    hkbInternal_hksi_lua_setfield(obj, value7, (__int64)str_index_2);
    return 0;
}

// @f4 0x141a3ec60  Havok/script/vm/virtualmachine/lib/lib-profile.cpp:57
namespace ns_hkbInternal_hks_profile_tick {
void hkbInternal_luaL_error(void*, const char*);

void hkbInternal_hks_profile_tick(void* L)
{
    hkbInternal_luaL_error(L, "profile.tick() has been deprecated. Please call hks_tick() from C instead.");
}
}   // namespace ns_hkbInternal_hks_profile_tick

// @f4 0x141a3ec80  Havok/script/vm/virtualmachine/lib/lib-profile.cpp:62
void hkbInternal_hks_dumpstats();

int hkbInternal_hks_profile_stats()
{
    hkbInternal_hks_dumpstats();
    return 0;
}

// @f4 0x141a3eca0  Havok/script/vm/virtualmachine/lib/lib-profile.cpp:68
namespace ns_hkbInternal_hks_profile_memorystats {
extern void* hkbInternal_luaL_checklstring(LuaState* L, int one, int zero);
extern void hkbInternal_hks_memorystats(LuaState* L, void* result);

// src: PC_PDB_2019 0x141a3eca0
int hkbInternal_hks_profile_memorystats(LuaState* L)
{
    void* result = hkbInternal_luaL_checklstring(L, 1, 0);
    hkbInternal_hks_memorystats(L, result);
    return 0;
}
}   // namespace ns_hkbInternal_hks_profile_memorystats

// @f4 0x141a3ecd0  Havok/script/vm/virtualmachine/lib/lib-profile.cpp:74
extern void* hkbInternal_luaL_checklstring(LuaState* L, int one, int zero);
extern void hkbInternal_hks_graphheap(LuaState* L, void* result);

// src: PC_PDB_2019 0x141a3ecd0
int hkbInternal_hks_profile_graphheap(LuaState* L)
{
    void* result = hkbInternal_luaL_checklstring(L, 1, 0);
    hkbInternal_hks_graphheap(L, result);
    return 0;
}

// @f4 0x141a3ed00  Havok/script/vm/virtualmachine/lib/lib-profile.cpp:238
namespace ns_hkbInternal_hks_profile_dummy {
// src: PC_PDB_2019 0x141a3ed00
namespace hkbInternal {
namespace hks {

int profile_dummy(int)
{
    return 0;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_profile_dummy

// @f4 0x141a3ed10  Havok/script/vm/virtualmachine/lib/lib-serialize.cpp:19
namespace ns_hkbInternal_hks_MemoryBuffer_ctor {
struct MemoryBuffer;

struct MemoryBuffer
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

void* hkbInternal_hks_getMemoryNoHeader(void*, int, int);

MemoryBuffer* hkbInternal_hks_MemoryBuffer_ctor(MemoryBuffer* apArg1, void* s)
{
    apArg1->m18 = s;
    void* result = hkbInternal_hks_getMemoryNoHeader(s, 0x400, hkbInternal::hks::Alloc_Serialize_MemBuffer);
    apArg1->m8 = 0x400;
    apArg1->m10 = 0;
    apArg1->m0 = result;
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_MemoryBuffer_ctor

// @f4 0x141a3ed60  Havok/script/vm/virtualmachine/lib/lib-serialize.cpp:31
namespace ns_hkbInternal_hks_MemoryBuffer_dtor {
struct MemoryBuffer;
struct lua_State;

struct MemoryBuffer
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    lua_State* m18; // +0x18
};

struct lua_State
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkbInternal_hks_MemoryManager_release(void*, void*, void*, int);

void hkbInternal_hks_MemoryBuffer_dtor(MemoryBuffer* apArg1)
{
    hkbInternal_hks_MemoryManager_release(apArg1->m18->m10, apArg1->m0, apArg1->m8, 0x15);
}
}   // namespace ns_hkbInternal_hks_MemoryBuffer_dtor

// @f4 0x141a3ed90  Havok/script/vm/virtualmachine/lib/lib-serialize.cpp:38
namespace ns_hkbInternal_hks_MemoryBuffer_grow {
namespace hkbInternal {

namespace hks {
enum AllocTypes { HKS_MEMCAT_BUFFER = 21 };   // type name from the callee symbol; enumerator named here, value from the call

// The memory manager of a Lua runtime.
class MemoryManager {
public:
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

void* getMemoryNoHeader(lua_State* L, unsigned __int64 size, AllocTypes type);

// A growable byte buffer allocated from a Lua state's memory.  src: PC_PDB_2019
class MemoryBuffer {
public:
    void grow();

    char* m_data;
    unsigned __int64 m_size;
    unsigned __int64 m_curr;
    lua_State* m_state;
};

// Doubles the buffer: copies the data into a block twice the size and releases the old one.
// src: PC_PDB_2019 0x141a3ed90
void MemoryBuffer::grow()
{
    unsigned __int64 newSize = m_size * 2;
    char* newData = static_cast<char*>(getMemoryNoHeader(m_state, newSize, HKS_MEMCAT_BUFFER));
    memcpy(newData, m_data, m_size);
    m_state->m_global->m_memory.release(m_data, m_size, HKS_MEMCAT_BUFFER);
    m_data = newData;
    m_size = newSize;
}

}
}
}   // namespace ns_hkbInternal_hks_MemoryBuffer_grow

// @f4 0x141a3ee10  Havok/script/vm/virtualmachine/lib/lib-serialize.cpp:93
namespace ns_hkbInternal_hks_persist_wrapper {
struct lua_State;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct lua_State
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    Object4* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

void hkbInternal_hks_persist(lua_State*, void (*)(), void*);
void hkbInternal_hksL_checktable(lua_State*, int);
void hkbInternal_hks_MemoryBuffer_Write();
void hkbInternal_hksi_lua_pushlstring(lua_State*, void*, void*);

int hkbInternal_hks_persist_wrapper(lua_State* L)
{
    Object5* value4;
    Object3* sub;
    void* value3;
    if ((void*)&L->m50->m20 < L->m48)
    {
        sub = (Object3*)&L->m50->m20;
        if ((sub->m0 & 0xf) == 7)
        {
            value4 = (Object5*)&sub->m8->m20;
            goto L_3f;
        }
        if ((sub->m0 & 0xf) != 2)
        {
            goto L_3d;
        }
        value3 = sub->m8;
    }
    else
    {
        L_3d: ;
        value3 = 0;
    }
    value4 = (Object5*)value3;
    L_3f: ;
    L->m48 = ((uint8_t*)L->m48 - 0x10);
    hkbInternal_hksL_checktable(L, 1);
    hkbInternal_hks_persist(L, hkbInternal_hks_MemoryBuffer_Write, value4);
    hkbInternal_hksi_lua_pushlstring(L, value4->m0, value4->m10);
    return 1;
}
}   // namespace ns_hkbInternal_hks_persist_wrapper

// @f4 0x141a3eea0  Havok/script/vm/virtualmachine/lib/lib-serialize.cpp:105
namespace ns_hkbInternal_hks_serialize_persist {
// src: PC_PDB_2019 0x141a3eea0 hkbInternal::hks::serialize_persist
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State { char pad[0x48]; HksObject* m_top; HksObject* m_base; };
void luaL_checkany(lua_State* s, int narg);
extern "C" void hkbInternal_hks_pushnamedcclosure(lua_State* s, int (*fn)(lua_State*), int n, const char* name, int flags);  // src: reasoned (push closure)
extern "C" int hkbInternal_lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);                          // src: reasoned (pcall)
int lua_error(lua_State* s);                                                                // src: reasoned (error)
namespace hks {
class MemoryBuffer {
public:
  MemoryBuffer(lua_State* s);
  ~MemoryBuffer();
  char m_data[0x20];
};
int hkbInternal_hks_persist_wrapper(lua_State* s);
int serialize_persist(lua_State* L)
{
  luaL_checkany(L, 2);
  HksObject* newTop = L->m_base + 2;
  for (HksObject* p = L->m_top; p < newTop; p++) p->t = 0;
  L->m_top = newTop;
  int status;
  {
    MemoryBuffer buffer(L);
    hkbInternal_hks_pushnamedcclosure(L, hkbInternal_hks_persist_wrapper, 0, "persist_wrapper", 0);
    HksObject* top = L->m_top;
    HksObject saved = top[-1];
    long long n = (int)(top - L->m_base);
    for (long long i = 1; i < n; i++) top[-i] = top[-i - 1];
    top[-n] = saved;
    top->v = (unsigned long long)&buffer;
    top->t = 2;
    L->m_top = top + 1;
    status = hkbInternal_lua_pcall(L, 3, 1, 0);
  }
  if (status)
    return lua_error(L);
  return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_serialize_persist

// @f4 0x141a3efd0  Havok/script/vm/virtualmachine/lib/lib-serialize.cpp:126
namespace ns_hkbInternal_hks_unpersist_wrapper {
// src: PC_PDB_2019 0x141a3efd0
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State { char pad[0x48]; HksObject* m_top; HksObject* m_base; };
void hksL_checktable(lua_State* s, int narg);
void hks_unpersist(lua_State* s, const char* (*reader)(lua_State*, void*, unsigned long long*), void* ud);
extern const char* hkbInternal_hks_StringReader_Read(lua_State*, void*, unsigned long long*);
namespace hks {
int unpersist_wrapper(lua_State* L)
{
  HksObject* arg = L->m_base + 1;
  HksObject* top = L->m_top;
  void* ud;
  if (arg < top) {
    unsigned int type = arg->t & 0xf;
    if (type == 7)
      ud = (char*)arg->v + 0x20;
    else if (type == 2)
      ud = (void*)arg->v;
    else
      ud = 0;
  } else
    ud = 0;
  L->m_top = top - 1;
  hksL_checktable(L, 1);
  hks_unpersist(L, hkbInternal_hks_StringReader_Read, ud);
  return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_unpersist_wrapper

// @f4 0x141a3f050  Havok/script/vm/virtualmachine/lib/lib-serialize.cpp:137
namespace ns_hkbInternal_hks_serialize_unpersist {
// src: PC_PDB_2019 0x141a3f050 hkbInternal::hks::serialize_unpersist
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State { char pad[0x10]; void* m_memory; char pad18[0x30]; HksObject* m_top; HksObject* m_base; };
const char* luaL_checklstring(lua_State* s, int narg, unsigned long long* len);                    // src: reasoned (luaL_checklstring)
extern "C" void hkbInternal_hks_pushnamedcclosure(lua_State* s, int (*fn)(lua_State*), int n, const char* name, int flags);  // src: reasoned (push closure)
extern "C" int hkbInternal_lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);                          // src: reasoned (pcall)
int lua_error(lua_State* s);                                                                // src: reasoned (error)
namespace hks {
void* getMemoryNoHeader(lua_State* s, unsigned long long size, int type);       // src: reasoned (getMemoryNoHeader)
void hkbInternal_hks_MemoryManager_release(void* mm, void* p, unsigned long long size, int type);   // src: reasoned (MemoryManager::release)
int unpersist_wrapper(lua_State* s);
struct MemoryReader {   // src: reasoned
  void* m_data;
  unsigned long long m_size;
  unsigned long long m_remaining;
  lua_State* m_L;
};
int serialize_unpersist(lua_State* L)
{
  HksObject* newTop = L->m_base + 2;
  for (HksObject* p = L->m_top; p < newTop; p++) p->t = 0;
  L->m_top = newTop;
  int status;
  {
    MemoryReader reader;
    reader.m_L = L;
    const char* str = luaL_checklstring(L, -1, &reader.m_size);
    reader.m_remaining = reader.m_size;
    reader.m_data = getMemoryNoHeader(reader.m_L, reader.m_size, ::hkbInternal::hks::Alloc_Serialize_StringReader);
    memcpy(reader.m_data, str, reader.m_remaining);
    L->m_top--;
    hkbInternal_hks_pushnamedcclosure(L, unpersist_wrapper, 0, "unpersist_wrapper", 0);
    HksObject* top = L->m_top;
    HksObject saved = top[-1];
    long long n = (int)(top - L->m_base);
    for (long long i = 1; i < n; i++) top[-i] = top[-i - 1];
    top[-n] = saved;
    top->v = (unsigned long long)&reader;
    top->t = 2;
    L->m_top = top + 1;
    status = hkbInternal_lua_pcall(L, 2, 1, 0);
    hkbInternal_hks_MemoryManager_release(reader.m_L->m_memory, reader.m_data, reader.m_size, 0x16);
  }
  if (status)
    return lua_error(L);
  return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_serialize_unpersist

// @f4 0x141a3f8d0  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:1132
namespace ns_hkbInternal_hks_rg_find {
struct rg_state {
    uint32_t op;
    uint8_t flags;
};

int hkbInternal_hks_match(rg_state* searcher, void* data, uint64_t start, uint64_t end, void* context);

int hkbInternal_hks_rg_find(rg_state* state, void* str, uint64_t index, uint64_t len, uint64_t* startp, int64_t* endp, void* c)
{
    uint64_t limit = 0x7fffffff;
    if (state->flags & 1)
        limit = index;

    for (uint64_t i = index; i <= len; ++i) {
        if (i > limit)
            break;
        int result = hkbInternal_hks_match(state, str, i, len, c);
        int64_t value = result;
        if (result != -1) {
            *startp = i;
            *endp = value;
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_rg_find

// @f4 0x141a3f9a0  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:134
namespace ns_hkbInternal_hks_bitmap_clear {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};


int hkbInternal_hks_bitmap_clear(Object* m)
{
    m->m0 = 0;
    m->m8 = 0;
    m->m10 = 0;
    m->m18 = 0;
    return 0;
}
}   // namespace ns_hkbInternal_hks_bitmap_clear

// @f4 0x141a3f9c0  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:148
void hkbInternal_hks_bitmap_union(uint32_t *m1,uint32_t *m2)
{
  *m1 = *m1 | *m2;
  m1[1] = m1[1] | m2[1];
  m1[2] = m1[2] | m2[2];
  m1[3] = m1[3] | m2[3];
  m1[4] = m1[4] | m2[4];
  m1[5] = m1[5] | m2[5];
  m1[6] = m1[6] | m2[6];
  m1[7] = m1[7] | m2[7];
  return;
}

// @f4 0x141a3fa00  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:162
void hkbInternal_hks_bitmap_set(uint32_t* bits, int32_t index)
{
    uint64_t word = static_cast<uint64_t>(index);
    uint32_t bit = static_cast<uint32_t>(index) & 0x1f;
    uint32_t mask = 1u << bit;
    bits[static_cast<int32_t>(word >> 5)] |= mask;
}

// @f4 0x141a3fa30  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:175
namespace ns_hkbInternal_hks_bitmap_set_range {
static void hkbInternal_hks_bitmap_set(void* m, int bit, ...)
{
    ((unsigned int*)m)[bit >> 5] |= 1u << (bit & 31);
}

void hkbInternal_hks_bitmap_set_range(void* m, int from, int to)
{
    for (int i = from; i <= to; ++i)
        hkbInternal_hks_bitmap_set(m, i);
}
}   // namespace ns_hkbInternal_hks_bitmap_set_range

// @f4 0x141a3fa60  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:189
void hkbInternal_hks_bitmap_negate(uint32_t *m1,uint32_t *m2)
{
  *m1 = ~*m2;
  m1[1] = ~m2[1];
  m1[2] = ~m2[2];
  m1[3] = ~m2[3];
  m1[4] = ~m2[4];
  m1[5] = ~m2[5];
  m1[6] = ~m2[6];
  m1[7] = ~m2[7];
  return;
}

// @f4 0x141a3fab0  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:203
// src: reasoned - bit array: returns bit 'index' (0 or 1) of the 32-bit words starting at this.
struct BitWords
{
	uint32_t hkbInternal_hks_bitmap_test(int index) const;

	uint32_t m_words[1];
};

uint32_t BitWords::hkbInternal_hks_bitmap_test(int index) const
{
	const int word = static_cast<int>(static_cast<uint64_t>(static_cast<int64_t>(index)) >> 5);
	return (m_words[word] >> (index & 31)) & 1;
}

// @f4 0x141a3fad0  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:309
namespace ns_hkbInternal_hks_rg_new_state {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
};


void* hkbInternal_hks_rg_new_state(void* s, Object* fsp, int op, int apArg4)
{
    Object2* value = fsp->m0;
    fsp->m0 = (Object2*)&fsp->m0->m28;
    value->m0 = op;
    value->m8 = 0;
    value->m10 = 0;
    value->m18 = 0;
    value->m4 = apArg4;
    return value;
}
}   // namespace ns_hkbInternal_hks_rg_new_state

// @f4 0x141a3fb00  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:327
namespace ns_hkbInternal_hks_parse_predefined_character_set {
extern uint8_t lambda_1472f570_operator_call_helper;

int hkbInternal_hks_parse_predefined_character_set(uint8_t p)
{
    const uint8_t* table = &lambda_1472f570_operator_call_helper + 0x2df46b8;
    const int16_t* values = (const int16_t*)(&lambda_1472f570_operator_call_helper + 0x2df4a20);

    for (int i = 0; i < 0x14; ++i)
    {
        if (p == table[i])
            return values[i];
    }

    return (int8_t)p;
}
}   // namespace ns_hkbInternal_hks_parse_predefined_character_set

// @f4 0x141a3fb40  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:346
struct LinkedNode {
    void* unk00;
    void* unk08;
    LinkedNode* next;
};

LinkedNode* hkbInternal_hks_findPrevious(LinkedNode* node, LinkedNode* target)
{
    LinkedNode* current = node;
    for (;;) {
        LinkedNode* next = current->next;
        if (next == target)
            return current;
        current = next;
    }
}

// @f4 0x141a3fb70  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:362
int64_t hkbInternal_hks_findRPrevious(int64_t start,int64_t current)
{
  for (; (start != 0 && (*(int64_t *)(start + 0x18) != current));
      start = *(int64_t *)(start + 0x10)) {
  }
  return start;
}

// @f4 0x141a3fb90  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:378
uint32_t hkbInternal_hks_check_capture(int *rgs,int num)
{
  uint32_t value1;
  uint32_t value2;

  value1 = 0;
  value2 = 0;
  do {
    if (rgs == (int *)0x0) {
finish:
      return value2 & value1;
    }
    if ((*rgs == 0x11e) && (rgs[1] == num)) {
      value1 = 1;
    }
    if ((*rgs == 0x11f) && (rgs[1] == num)) {
      value2 = 1;
      goto finish;
    }
    rgs = *(int **)(rgs + 4);
  } while( true );
}

// @f4 0x141a3fbe0  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:406
void hkbInternal_hks_patchout_handling(int64_t *list,uint64_t out,int64_t out0,int64_t out1)
{
  if ((uint64_t *)*list != (uint64_t *)0x0) {
    *(uint64_t *)*list = out;
  }
  if ((uint64_t *)list[1] != (uint64_t *)0x0) {
    *(uint64_t *)list[1] = out;
  }
  list[1] = out1;
  *list = out0;
  return;
}

// @f4 0x141a40010  Havok/script/vm/virtualmachine/lib/lib-string.cpp:27
namespace ns_hkbInternal_hks_string_format {
namespace hkbInternal {

// A script value: its type tag in the low four bits, then the value.
struct HksObject {
    uint32_t t;
    union {
        float n;
        void* p;
    } v;
};

enum { LUA_TLIGHTUSERDATA = 2, LUA_TUSERDATA = 7 };

struct lua_State {
    uint8_t stateData[0x48];
    HksObject* top;
    HksObject* base;
};

// A C function's closure: its upvalues follow the header.
struct HksCClosure {
    uint8_t header[0x30];
    HksObject m_upvalues[1];
};

// A full userdata: its payload follows the header.
struct HksUserdata {
    uint8_t header[0x20];
};

enum { LUAL_BUFFERSIZE = 0x200 };

struct luaL_Buffer {
    char* p;
    int lvl;
    lua_State* L;
    char buffer[LUAL_BUFFERSIZE];
};

__declspec(noalias) const char* luaL_checklstring(lua_State* s, int narg, size_t* l);
int luaL_checkinteger(lua_State* s, int narg);
float luaL_checknumber(lua_State* s, int narg);
void luaL_argcheck(lua_State* s, int cond, int narg, const char* extramsg);
int luaL_error(lua_State* s, const char* fmt, ...);
void luaL_buffinit(lua_State* s, luaL_Buffer* b);
void luaL_addchar(luaL_Buffer* buffer, char c);
void luaL_addlstring(luaL_Buffer* buffer, const char* s, size_t len);
void luaL_addsize(luaL_Buffer* buffer, size_t n);
void luaL_addstring(luaL_Buffer* buffer, const char* s);   // luaL_addstring
void hkbInternal_luaL_addvalue(luaL_Buffer* buffer);                  // luaL_addvalue
char* luaL_prepbuffer(luaL_Buffer* buffer);                 // luaL_prepbuffer
void hkbInternal_luaL_pushresult(luaL_Buffer* buffer);                  // luaL_pushresult
void hksi_lua_pushvalue(lua_State* s, int index);
int hkss_stringPrint(char* destination, size_t destinationSize, const char* format, ...);

extern const char str_empty_3[];   // "\\"
extern const char str_000[];   // the escaped form of an embedded zero
extern const char str_string_format_unknown_format[];   // invalid conversion message

namespace hks {

struct rg_state;
struct RegexCapture;

__declspec(noalias) int rg_find(rg_state* state, const char* str, const size_t index, size_t len, size_t* startp, size_t* endp, RegexCapture* c);

// The first upvalue of the running C function as a userdata pointer.
inline void* upvalue_touserdata(lua_State* s)
{
    HksObject* o = &static_cast<HksCClosure*>(s->base[-1].v.p)->m_upvalues[0];
    unsigned int type = o->t & 0xf;
    if (type == LUA_TUSERDATA)
        return static_cast<HksUserdata*>(o->v.p) + 1;
    else if (type == LUA_TLIGHTUSERDATA)
        return o->v.p;
    return 0;
}

int string_format(lua_State* s);

// string.format: copies the format string, expanding each conversion with the matching argument; the
// conversions are recognised by the regex state kept in the function's first upvalue.
// src: PC_PDB_2019 0x141a40010
int string_format(lua_State* s)
{
    int top = static_cast<int>(s->top - s->base);
    size_t flen = 0;
    const char* format = luaL_checklstring(s, 1, &flen);
    int arg = 2;
    size_t i = 0;
    size_t s_index = 0;
    size_t e_index = 0;
    rg_state* rg = static_cast<rg_state*>(upvalue_touserdata(s));
    luaL_Buffer b;
    luaL_buffinit(s, &b);

    int start = 0;
    while (i <= flen) {
        while (format[i] != '%' && i < flen)
            ++i;
        if (start < static_cast<int>(i))
            luaL_addlstring(&b, format + start, i - start);
        if (i == flen)
            break;
        ++i;
        if (format[i] == '%') {
            start = static_cast<int>(i);
            ++i;
            continue;
        }
        if (format[i] == 'q') {
            size_t tlen = 0;
            size_t k = 0;
            luaL_argcheck(s, arg <= top, arg, "more arguments expected in string.format");
            const char* str = luaL_checklstring(s, arg, &tlen);
            luaL_addchar(&b, '"');
            for (; k < tlen; ++k) {
                char c = str[k];
                if (c == '\n' || c == '"' || c == '\\') {
                    luaL_addstring(&b, str_empty_3);
                    luaL_addchar(&b, c);
                } else if (c == '\0') {
                    luaL_addstring(&b, str_empty_3);
                    luaL_addstring(&b, str_000);
                } else {
                    luaL_addchar(&b, c);
                }
            }
            luaL_addchar(&b, '"');
            ++arg;
            ++i;
        } else {
            if (!rg_find(rg, format, i, flen, &s_index, &e_index, 0) || i != s_index)
                return luaL_error(s, "Illegal %%%c at the end of the format", format[i]);
            char conversion = format[e_index - 1];
            size_t len = e_index - s_index + 1;
            len = len < 0x40 ? len : 0x3f;
            luaL_argcheck(s, arg <= top, arg, "more arguments expected in string.format");
            char format_string[0x40];
            memcpy(format_string, format + i - 1, len);
            format_string[len] = '\0';
            switch (conversion) {
            case 's':
                if (len == 2) {
                    luaL_checklstring(s, arg, 0);
                    hksi_lua_pushvalue(s, arg);
                    hkbInternal_luaL_addvalue(&b);
                } else {
                    char buffer[0x800];
                    int n = hkss_stringPrint(buffer, sizeof(buffer), format_string, luaL_checklstring(s, arg, 0));
                    luaL_addlstring(&b, buffer, n);
                }
                break;
            case 'c':
            case 'd':
            case 'i':
            case 'o':
            case 'u':
            case 'x':
            case 'X':
                luaL_addsize(&b, hkss_stringPrint(luaL_prepbuffer(&b), LUAL_BUFFERSIZE, format_string, luaL_checkinteger(s, arg)));
                break;
            case 'e':
            case 'E':
            case 'f':
            case 'g':
            case 'G':
            {
                float n = luaL_checknumber(s, arg);
                char* dest = luaL_prepbuffer(&b);
                luaL_addsize(&b, hkss_stringPrint(dest, LUAL_BUFFERSIZE, format_string, n));
            }
                break;
            default:
                return luaL_error(s, str_string_format_unknown_format);
            }
            ++arg;
            i = e_index;
        }
        start = static_cast<int>(i);
    }
    hkbInternal_luaL_pushresult(&b);
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_string_format

// @f4 0x141a40460  Havok/script/vm/virtualmachine/lib/lib-string.cpp:187
namespace ns_hkbInternal_hks_gmatch_iterator {
namespace hkbInternal {
struct UserData { char header[32]; };
struct HksClosure;
union HksValue {
    void* ptr;
    UserData* userdata;
    HksClosure* closure;
    float number;
};
struct HksObject {
    unsigned t;
    HksValue v;
    void* asUserData() const {
        unsigned type = t & 15;
        if (type == 7) return v.userdata + 1;
        if (type == 2) return v.ptr;
        return 0;
    }
};
struct HksClosure {
    char header[0x30];
    HksObject upvalues[1];
};
struct lua_State {
    char callState[72];
    struct ApiStack {
        HksObject *top, *base;
    } m_apistack;
    HksClosure* currentClosure() const { return m_apistack.base[-1].v.closure; }
    HksObject& upvalue(int index) const { return currentClosure()->upvalues[index - 1]; }
    void pushNumber(int value) {
        HksObject* dst = m_apistack.top;
        dst->v.number = float(value);
        dst->t = 3;
        m_apistack.top = dst + 1;
    }
};
namespace hks {
struct rg_state { char patternInfo[32]; int captures; };
struct RegexCapture { int start, end; };
}
float hks_obj_tonumber(lua_State*, const HksObject*);
const char* hks_obj_tolstring(lua_State*,HksObject*,size_t*);
void hksi_lua_pushlstring(lua_State*,const char*,size_t);
namespace hks {
int hkbInternal_hks_rg_find(rg_state*,const char*,size_t,size_t,size_t*,size_t*,RegexCapture*);
}
}
using namespace hkbInternal;
extern void hkbInternal_luaL_checkstack(lua_State*,int,const char*);
extern void hkbInternal_hks_obj_gc_write_barrier(lua_State*,HksClosure*,const HksObject*);
int hkbInternal_hks_gmatch_iterator(lua_State* s) {
    HksObject* args = s->currentClosure()->upvalues;
    size_t slen = 0;
    hks::rg_state* state = static_cast<hks::rg_state*>(args[0].asUserData());
    const size_t index = static_cast<int>(hks_obj_tonumber(s, &args[1]));
    HksObject& source = s->upvalue(3);
    size_t start = index;
    const char* subject = hks_obj_tolstring(s, &source, &slen);
    hks::RegexCapture* captures = state->captures ? static_cast<hks::RegexCapture*>(s->upvalue(4).asUserData()) : 0;
    size_t end = 0;
    if (hks::hkbInternal_hks_rg_find(state,subject,index,slen,&start,&end,captures)) {
        int count = 1;
        const size_t first = start;
        size_t last = end;
        if (!captures) {
            hksi_lua_pushlstring(s, subject + first, last - first);
        } else {
            hkbInternal_luaL_checkstack(s,state->captures,0);
            for (int i=0; i<state->captures; ++i) {
                if (captures[i].end == -1)
                    s->pushNumber(captures[i].start + 1);
                else
                    hksi_lua_pushlstring(s,subject + captures[i].start,captures[i].end-captures[i].start);
            }
            count = state->captures;
        }
        if (first == last) ++last;
        s->pushNumber(static_cast<int>(last));
        HksObject* top = s->m_apistack.top - 1;
        s->upvalue(2) = *top;
        hkbInternal_hks_obj_gc_write_barrier(s,s->currentClosure(),top);
        s->m_apistack.top = top;
        return count;
    }
    HksObject* slot = s->m_apistack.top;
    slot->t = 0;
    s->m_apistack.top = slot + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_gmatch_iterator

// @f4 0x141a40690  Havok/script/vm/virtualmachine/lib/lib-string.cpp:245
namespace ns_hkbInternal_hks_string_gmatch {
// Script VM state and stack slot. Only the members this function touches.
namespace hkbInternal {

struct __declspec(align(8)) StackValue {
  int32_t tt;          // 0x00: value type tag
  int32_t reserved;    // 0x04
  float number;        // 0x08
  int32_t reserved2;   // 0x0c
};

struct lua_State {
  char reserved0[0x48];
  StackValue* top;     // 0x48: first free stack slot
  StackValue* base;    // 0x50: first argument of the running function
};

enum
{
  LUA_TNIL = 0,
  LUA_TNUMBER = 3
};

const char* luaL_checklstring(lua_State* L, int narg, size_t* len);
void* lua_newuserdata(lua_State* L, size_t size);
int hkbInternal_hks_gmatch_iterator(lua_State* L);
void hks_pushcclosure(lua_State* L, int (*fn)(lua_State*), int nupvalues, const char* name, int line, int flags);

namespace hks {
struct rg_state {
  char reserved0[0x20];
  int32_t ncaptures;   // 0x20
};

rg_state* parse_pattern(lua_State* L, const char* pattern, size_t pattern_length, int init, char* buffer);

// Builds the iterator closure for string.gmatch: keeps the subject string, the
// compiled pattern and the current position as the closure's upvalues.
int string_gmatch(lua_State* s)  // src: PC_PDB_2019 0x141a40690
{
  StackValue* limit = s->base + 2;
  StackValue* top = s->top;

  while (top < limit) {
    top->tt = LUA_TNIL;
    ++top;
  }
  s->top = limit;

  luaL_checklstring(s, 1, 0);

  size_t pattern_length = 0;
  const char* pattern = luaL_checklstring(s, 2, &pattern_length);

  rg_state* state = parse_pattern(s, pattern, pattern_length, 0, 0);

  StackValue* init = s->top;
  init->number = 0.0f;
  init->tt = LUA_TNUMBER;
  s->top = init + 1;

  StackValue* dst = s->top;
  dst[0] = s->base[0];
  s->top = dst + 1;

  if (state->ncaptures != 0)
    lua_newuserdata(s, (size_t)state->ncaptures * 8);

  hks_pushcclosure(s, hkbInternal_hks_gmatch_iterator, state->ncaptures != 0 ? 4 : 3, "gmatch_iterator", 1, 0);

  return 1;
}
}  // namespace hks

}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_string_gmatch

// @f4 0x141a407a0  Havok/script/vm/virtualmachine/lib/lib-string.cpp:267
namespace ns_hkbInternal_hks_string_find_match {
namespace hkbInternal {
union HksValue {
  void *ptr;
  float number;
  int boolean;
};
struct HksObject {
  unsigned t;
  HksValue v;
};
struct lua_State {
  char callState[72];
  struct ApiStack {
    HksObject *top;
    HksObject *base;
  } m_apistack;
  int toBoolean(int index) const {
    HksObject *value = m_apistack.base + index - 1;
    if (value >= m_apistack.top)
      return 0;
    const unsigned type = value->t & 15;
    if (!type || (type == 1 && !value->v.boolean))
      return 0;
    return 1;
  }
  void pushNumber(int value) {
    HksObject *dst = m_apistack.top;
    dst->v.number = float(value);
    dst->t = 3;
    m_apistack.top = dst + 1;
  }
};
namespace hks {
struct rg_state {
  char patternInfo[32];
  int captures;
};
struct RegexCapture {
  int start, end;
};
} // namespace hks
} // namespace hkbInternal
using namespace hkbInternal;
extern const char *hkbInternal_luaL_checklstring(lua_State *, int, size_t *);
extern int hkbInternal_luaL_optinteger(lua_State *, int, int);
extern hks::rg_state *hkbInternal_hks_parse_pattern(lua_State *, const char *, size_t, int,
                                    char *);
extern int hkbInternal_luaL_error(lua_State *, const char *, ...);
extern void *hkbInternal_lua_newuserdata(lua_State *, size_t);
extern int hkbInternal_hks_rg_find(hks::rg_state *, const char *, size_t, size_t,
                         size_t *, size_t *, hks::RegexCapture *);
extern void hkbInternal_hksi_lua_pushlstring(lua_State *, const char *, size_t);

int hkbInternal_hks_string_find_match(lua_State *s, int find) {
  size_t length = 0, patternLength = 0;
  const char *str = hkbInternal_luaL_checklstring(s, 1, &length);
  const char *pattern = hkbInternal_luaL_checklstring(s, 2, &patternLength);
  int init = hkbInternal_luaL_optinteger(s, 3, 1);
  size_t subjectSize = length;
  if (init < 0)
    init = static_cast<int>(subjectSize + init + 1);
  else if (!init)
    init = 1;
  int plain = 0;
  if (find) {
    HksObject *arg = s->m_apistack.base + 3;
    if (arg < s->m_apistack.top && (arg->t & 15) == 1)
      plain = s->toBoolean(4);
    else
      plain = hkbInternal_luaL_optinteger(s, 4, 0);
  }
  char tempBuffer[0x828];
  hks::rg_state *state =
      hkbInternal_hks_parse_pattern(s, pattern, patternLength, plain, tempBuffer);
  if (!state)
    return hkbInternal_luaL_error(s, "pattern parsing error");
  hks::RegexCapture *captures =
      state->captures ? static_cast<hks::RegexCapture *>(hkbInternal_lua_newuserdata(
                            s, state->captures * sizeof(hks::RegexCapture)))
                      : 0;
  size_t &start = length;
  size_t &end = patternLength;
  start = init;
  end = 0;
  int index = static_cast<int>(static_cast<unsigned>(init) - 1u);
  if (hkbInternal_hks_rg_find(state, str, index, subjectSize, &start, &end, captures)) {
    const size_t first = start, last = end;
    if (find) {
      s->pushNumber(static_cast<int>(first + 1));
      s->pushNumber(static_cast<int>(last));
    }
    if (captures) {
      for (int i = 0; i < state->captures; ++i) {
        if (captures[i].end != -1)
          hkbInternal_hksi_lua_pushlstring(s, str + captures[i].start,
                        captures[i].end - captures[i].start);
        else
          s->pushNumber(
              static_cast<int>(static_cast<unsigned>(captures[i].start) + 1u));
      }
      return state->captures + (find ? 2 : 0);
    }
    if (find)
      return 2;
    hkbInternal_hksi_lua_pushlstring(s, str + first, last - first);
    return 1;
  }
  HksObject *dst = s->m_apistack.top;
  dst->t = 0;
  s->m_apistack.top = dst + 1;
  return 1;
}
}   // namespace ns_hkbInternal_hks_string_find_match

// @f4 0x141a40a10  Havok/script/vm/virtualmachine/lib/lib-string.cpp:363
namespace ns_hkbInternal_hks_string_find {
void hkbInternal_hks_string_find_match(void*, int);

void hkbInternal_hks_string_find(void* s)
{
    hkbInternal_hks_string_find_match(s, 1);
}
}   // namespace ns_hkbInternal_hks_string_find

// @f4 0x141a40a20  Havok/script/vm/virtualmachine/lib/lib-string.cpp:368
extern "C" int hkbInternal_hks_string_find_match(void* state, int match_case);

// src: PC_PDB_2019 0x141a40a20
int hkbInternal_hks_string_match(void* s) {
    return hkbInternal_hks_string_find_match(s, 0);
}

// @f4 0x141a40a30  Havok/script/vm/virtualmachine/lib/lib-string.cpp:373
namespace ns_hkbInternal_hks_addStringRepl {

extern "C" __declspec(dllimport) int isdigit(int c);

struct Object;

struct HksObject
{
    int32_t type;
    uint32_t unk04;
    float number;
    uint32_t unk0c;
};

struct StackSlot
{
    uint8_t unk00[0x20];
    HksObject object;
};

struct lua_State
{
    uint8_t unk00[0x48];
    HksObject* stackTop;
    StackSlot* slot;
};

struct RegexCapture
{
    int32_t startp;
    int32_t endp;
};

struct rg_state
{
    uint8_t unk00[0x20];
    int32_t count;
};

const char* hkbInternal_hks_obj_tolstring(lua_State* state, HksObject* object, uint64_t* length);
void hkbInternal_luaL_addchar(Local*,uint8_t);
void hkbInternal_luaL_addlstring(Object* buffer, const char* text, uint64_t length);
void hkbInternal_luaL_addvalue(Object* buffer);

int hkbInternal_hks_addStringRepl(lua_State* state, const char* str, Object* b,
                  RegexCapture* args, uint64_t init, uint64_t endOffset,
                  rg_state* start)
{
    uint64_t i = 0;
    const char* text;
    uint64_t length;
    uint64_t capturedLength = 0;

    HksObject* object = &state->slot->object;
    if (object < state->stackTop)
    {
        text = hkbInternal_hks_obj_tolstring(state, object, &capturedLength);
        length = capturedLength;
        if (length != 0)
        {
            do
            {
                unsigned char c = (unsigned char)text[i];
                if (c == '%')
                {
                    ++i;
                    if (i >= length)
                        return 0;

                    if (isdigit((int)(signed char)text[i]))
                    {
                        int digit = (int)(signed char)text[i] - '0';
                        if (digit == 0 || args == 0)
                        {
                            hkbInternal_luaL_addlstring(b, init + str, endOffset - init);
                            continue;
                        }

                        if (digit > (&start->count)[0])
                            return 0;

                        int32_t end = (&args[digit - 1].endp)[0];
                        if (end == -1)
                        {
                            int32_t first = (&args[digit - 1].startp)[0];
                            HksObject* target = state->stackTop;
                            int32_t number = first + 1;
                            target->type = 3;
                            target->number = (float)number;
                            state->stackTop = target + 1;
                            hkbInternal_luaL_addvalue(b);
                        }
                        else
                        {
                            int32_t first = (&args[digit - 1].startp)[0];
                            hkbInternal_luaL_addlstring(b, first + str, (uint64_t)(int64_t)(end - first));
                        }
                    }
                    else
                    {
                        hkbInternal_luaL_addchar((Local*)b, (char)(unsigned char)text[i]);
                    }
                }
                else
                {
                    hkbInternal_luaL_addchar((Local*)b, (char)c);
                }
            } while (++i < length);
        }
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_addStringRepl

// @f4 0x141a40b90  Havok/script/vm/virtualmachine/lib/lib-string.cpp:427
namespace ns_hkbInternal_hks_addTableRepl {
namespace hkbInternal {
// A tagged script value: the type tag, then the payload (a number for type 3).
struct HksObject
{
    union { int tt; unsigned long long tagWord; };
    union { float num; unsigned long long valueWord; };
};
struct lua_State
{
    char stateData[0x48];
    HksObject* top;
    HksObject* base;
};
struct luaL_Buffer;
// A pattern capture: its start offset and end offset, or end -1 for a position capture.
struct HksRange
{
    int start;
    int end;
};
extern "C" void hkbInternal_hksi_lua_pushlstring(  // hksi_lua_pushlstring
    lua_State* s, const char* str, unsigned long long len);
extern "C" HksObject hkbInternal_hks_obj_gettable(  // hks_obj_gettable
    lua_State* s, HksObject t, const HksObject* k);
extern "C" void hkbInternal_luaL_addvalue(  // luaL_addvalue
    luaL_Buffer* b);
extern "C" void hkbInternal_luaL_addlstring(  // luaL_addlstring
    luaL_Buffer* b, const char* str, unsigned long long len);
namespace hks {
// src: PC_PDB_2019 0x141a40b90
// gsub replacement through a table: looks up the capture (or the whole match) and appends the value,
// or the original text when the value is not a string or number.
void addTableRepl(lua_State* s, const char* str, luaL_Buffer* b, const HksRange* c, unsigned long long init, unsigned long long end)
{
    if (!c)
        hkbInternal_hksi_lua_pushlstring(s, str + init, end - init);
    else if (c->end == -1)
    {
        HksObject* o = s->top;
        int position = c->start + 1;
        o->tt = 3;
        o->num = (float)position;
        s->top = o + 1;
    }
    else
        hkbInternal_hksi_lua_pushlstring(s, str + c->start, c->end - c->start);
    HksObject* key = s->top - 1;
    HksObject result = hkbInternal_hks_obj_gettable(s, s->base[2], key);
    *(s->top - 1) = result;
    HksObject* value = s->top - 1;
    if (value >= s->base && (unsigned)((value->tt & 0xf) - 3) <= 1)
        hkbInternal_luaL_addvalue(b);
    else
    {
        s->top--;
        hkbInternal_luaL_addlstring(b, str + init, end - init);
    }
}
}}
}   // namespace ns_hkbInternal_hks_addTableRepl

// @f4 0x141a40cb0  Havok/script/vm/virtualmachine/lib/lib-string.cpp:457
namespace ns_hkbInternal_hks_addFunRepl {
namespace hkbInternal {
struct lua_State;
struct luaL_Buffer;
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void luaL_addlstring(luaL_Buffer* b, const char* str, size_t len);
}

void hkbInternal_lua_call(hkbInternal::lua_State* s, int nargs, int nresults);
void hkbInternal_luaL_addvalue(hkbInternal::luaL_Buffer* b);

namespace hkbInternal {
namespace hks {

struct HksObject {
    uint32_t type;
    uint32_t pad04;
    union {
        float number;
        int32_t boolean;
        void* object;
    } value;
};

struct LuaState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    HksObject* top;
    HksObject* base;
};

struct Capture {
    int32_t startp;
    int32_t endp;
};

struct RegexState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int32_t numCaptures;
};

inline HksObject* index2adr(LuaState* s, int idx) {
    if (idx > 0) {
        return s->base + (idx - 1);
    }
    return s->top + idx;
}

inline void pushValue(LuaState* s, int idx) {
    HksObject* src = index2adr(s, idx);
    HksObject* dst = s->top;
    *dst = *src;
    s->top = dst + 1;
}

inline bool toBoolean(LuaState* s, int idx) {
    HksObject* o = index2adr(s, idx);
    return o >= s->base && (o->type & 0xf) != 0 &&
        ((o->type & 0xf) != 1 || o->value.boolean != 0);
}

inline void popTop(LuaState* s, int n) {
    s->top += -n;
}

// src: PC_PDB_2019 0x141a40cb0
void addFunRepl(
    LuaState* s,
    const char* str,
    luaL_Buffer* b,
    const Capture* c,
    size_t init,
    size_t end,
    const RegexState* start)
{
    pushValue(s, 3);

    int32_t numArgs;
    if (c == 0) {
        hksi_lua_pushlstring(reinterpret_cast<lua_State*>(s), str + init, end - init);
        numArgs = 1;
    } else {
        for (int32_t i = 0; i < start->numCaptures; ++i) {
            if (c[i].endp == -1) {
                HksObject* dst = s->top;
                dst->value.number = static_cast<float>(c[i].startp + 1);
                dst->type = 3;
                s->top = dst + 1;
            } else {
                hksi_lua_pushlstring(
                    reinterpret_cast<lua_State*>(s),
                    str + c[i].startp,
                    static_cast<int64_t>(c[i].endp - c[i].startp));
            }
        }
        numArgs = start->numCaptures;
    }

    hkbInternal_lua_call(reinterpret_cast<lua_State*>(s), numArgs, 1);

    if (toBoolean(s, -1)) {
        hkbInternal_luaL_addvalue(b);
        return;
    }

    popTop(s, 1);
    luaL_addlstring(b, str + init, end - init);
}

}
}
}   // namespace ns_hkbInternal_hks_addFunRepl

// @f4 0x141a40e00  Havok/script/vm/virtualmachine/lib/lib-string.cpp:499
namespace ns_hkbInternal_hks_string_gsub {
namespace hkbInternal
{
// src: reasoned names for the script value tag and payload.
struct HksObject
{
    int type;
    union
    {
        void* object;
        float number;
    } value;
};

namespace hks
{
struct HksGlobal;
struct ActivationRecord;
struct hksInstruction;

struct ApiStack // src: PC_PDB_2019
{
    HksObject* stack;
    HksObject* top;
    HksObject* base;
};

struct CallStack // src: PC_PDB_2019
{
    ActivationRecord* records;
    ActivationRecord* lastRecord;
    ActivationRecord* current;
    const hksInstruction* currentInstruction;
};
} // namespace hks

// src: PC_PDB_2019 type name and reasoned stack field names.
struct lua_State
{
    size_t gcFlags;
    void* gcNext;
    unsigned int bytecodeSharingMode;
    unsigned int cClosureCount;
    hks::HksGlobal* global;
    hks::CallStack callStack;
    hks::ApiStack apiStack;
};

// src: Lua auxiliary library buffer layout.
struct luaL_Buffer
{
    char* p;
    int lvl;
    lua_State* L;
    char buffer[512];
};

const char* luaL_checklstring(lua_State* s, int arg, size_t* len);
const char* hks_obj_tolstring(lua_State* s, HksObject* object, size_t* len);
int luaL_optinteger(lua_State* s, int arg, int defaultValue);
void luaL_argcheck(lua_State* s, int condition, int arg, const char* message);
int luaL_error(lua_State* s, const char* format, ...);
void* lua_newuserdata(lua_State* s, size_t size);
void luaL_buffinit(lua_State* s, luaL_Buffer* buffer);
void luaL_addlstring(luaL_Buffer* buffer, const char* text, size_t len);

namespace hks
{
// src: PC_PDB_2019 type name and reasoned regex data field names.
struct rg_state
{
    const char* pattern;
    const void* instructions;
    const void* characterClasses;
    const void* captureInfo;
    int captureCount;
};

struct RegexCapture;
struct Capture;
struct RegexState;
struct LuaState;

// src: reasoned names for the match range endpoints.
struct MatchRange
{
    int begin;
    int end;
};

// src: reasoned names for the replacement argument's script type.
enum ReplacementType
{
    NoValue = -1,
    Nil = 0,
    Number = 3,
    String = 4,
    Table = 5,
    Function = 6,
    NativeFunction = 9,
    NativeClosure = 10,
    Structure = 12
};

rg_state* parse_pattern(lua_State* s, const char* pattern, size_t len, int flags, char* buffer);
int rg_find(rg_state* regex, const char* text, size_t init, const size_t len, size_t* begin, size_t* end, RegexCapture* captures);
void addFunRepl(LuaState* s, const char* text, luaL_Buffer* buffer, const Capture* captures, size_t begin, size_t end,
                const RegexState* regex);
} // namespace hks

struct HksRange;
namespace hks
{
void addTableRepl(lua_State* s, const char* text, luaL_Buffer* buffer, const HksRange* captures, size_t begin, size_t end);
} // namespace hks
} // namespace hkbInternal

int hkbInternal_hks_addStringRepl(hkbInternal::lua_State* s, const char* text, hkbInternal::luaL_Buffer* buffer,
                 const hkbInternal::hks::RegexCapture* captures, size_t begin, size_t end,
                 const hkbInternal::hks::rg_state* regex);
void hkbInternal_luaL_pushresult(hkbInternal::luaL_Buffer* buffer);

namespace hkbInternal
{
namespace hks
{
// src: PC_PDB_2019 0x141a40e00
int string_gsub(lua_State* s)
{
    size_t len = 0;
    size_t pattern_length = 0;
    const char* text = luaL_checklstring(s, 1, &len);
    const char* pattern = luaL_checklstring(s, 2, &pattern_length);

    HksObject* replacement = s->apiStack.base + 2;
    int replacementType;
    if (replacement >= s->apiStack.top)
        replacementType = NoValue;
    else
    {
        int type = replacement->type & 0xf;
        replacementType = static_cast<unsigned int>(type - NativeFunction) > NativeClosure - NativeFunction ? type : Function;
    }

    const int limit = luaL_optinteger(s, 4, INT_MAX);
    int remaining = limit;
    luaL_argcheck(s, (replacementType >= Number && replacementType <= Function) || replacementType == Structure, 3,
                 "table, struct, string, or function expected");

    HksObject* newTop = s->apiStack.base + 3;
    for (HksObject* slot = s->apiStack.top; slot < newTop; ++slot)
        slot->type = Nil;
    s->apiStack.top = newTop;

    char tempBuffer[0x830];
    rg_state* regex = parse_pattern(s, pattern, pattern_length, 0, tempBuffer);
    if (!regex)
        return luaL_error(s, "Pattern parsing error: %s", pattern);

    RegexCapture* captures = regex->captureCount
                                 ? static_cast<RegexCapture*>(lua_newuserdata(s, regex->captureCount * sizeof(MatchRange)))
                                 : 0;
    luaL_Buffer b;
    luaL_buffinit(s, &b);

    size_t init = 0;
    size_t begin = 0;
    size_t& end = pattern_length;
    end = 0;
    size_t copied = 0;
    while (rg_find(regex, text, init, len, &begin, &end, captures) && remaining)
    {
        const size_t start = begin;
        if (copied < start)
            luaL_addlstring(&b, text + copied, start - copied);

        size_t matchEnd;
        switch (replacementType)
        {
        case Number:
            replacement = s->apiStack.base + 2;
            if (replacement < s->apiStack.top)
                hks_obj_tolstring(s, replacement, 0);
            // Fall through.
        case String:
            matchEnd = end;
            if (!hkbInternal_hks_addStringRepl(s, text, &b, captures, start, matchEnd, regex))
                return luaL_error(s, "invalid Capture index");
            break;
        case Table:
        case Structure:
            matchEnd = end;
            addTableRepl(s, text, &b, reinterpret_cast<const HksRange*>(captures), start, matchEnd);
            break;
        default:
            matchEnd = end;
            addFunRepl(reinterpret_cast<LuaState*>(s), text, &b, reinterpret_cast<const Capture*>(captures), start, matchEnd,
                       reinterpret_cast<const RegexState*>(regex));
            break;
        }

        --remaining;
        copied = matchEnd;
        if (start == matchEnd)
            end = ++matchEnd;
        init = matchEnd;
    }

    luaL_addlstring(&b, text + copied, len - copied);
    hkbInternal_luaL_pushresult(&b);
    HksObject* result = s->apiStack.top;
    result->type = Number;
    result->value.number = static_cast<float>(limit - remaining);
    s->apiStack.top = result + 1;
    return 2;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_string_gsub

// @f4 0x141a41160  Havok/script/vm/virtualmachine/lib/lib-string.cpp:593
namespace ns_hkbInternal_hks_adjust_index {
// Normalises a [start, end] index pair against a length (negative indices count from the end), clamping start >= 1 and end < length.
void hkbInternal_hks_adjust_index(int* left, int* right, int len) {
    if (*left < 0)
        *left += len;
    if (*right < 0)
        *right += len;
    if (*left < 1)
        *left = 1;
    if (*right >= len)
        *right = len - 1;
}
}   // namespace ns_hkbInternal_hks_adjust_index

// @f4 0x141a411a0  Havok/script/vm/virtualmachine/lib/lib-string.cpp:615
namespace ns_hkbInternal_hks_string_byte {
namespace hkbInternal
{
    enum HksObjectType
    {
        HKS_TNUMBER = 3
    };

    union HksValue
    {
        void* pointer;
        float number;
    };

    struct HksObject
    {
        HksObjectType type;
        HksValue value;
    };

    struct hksInstruction;

    namespace hks
    {
        struct GenericChunkHeader
        {
            size_t m_flags;
        };

        struct ChunkHeader : GenericChunkHeader
        {
            ChunkHeader* m_next;
        };

        struct HksGlobal;

        struct CallStack
        {
            struct ActivationRecord;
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
        };
    }

    struct lua_State : hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    const char* luaL_checklstring(lua_State* s, int index, size_t* length);
    int luaL_optinteger(lua_State* s, int index, int fallback);
    void luaL_checkstack(lua_State* s, int count, const char* message);

    namespace hks
    {
        // adjust_index only reads and writes the two indexes it is given.
        // Q14: noalias lets the caller keep the two locals in memory between the calls, as the original does.
        __declspec(noalias) void hkbInternal_hks_adjust_index(int& first, int& last, int limit);

        inline void pushinteger(lua_State* s, int v)
        {
            HksObject* top = s->m_apistack.top;
            top->type = HKS_TNUMBER;
            top->value.number = static_cast<float>(v);
            s->m_apistack.top = top + 1;
        }

        // src: PC_PDB_2019 0x141a411a0
        int string_byte(lua_State* s)
        {
            int j;
            size_t len = 0;
            const char* str = luaL_checklstring(s, 1, &len);
            int i = luaL_optinteger(s, 2, 1);
            j = luaL_optinteger(s, 3, i);
            hkbInternal_hks_adjust_index(i, j, static_cast<int>(len) + 1);
            const ptrdiff_t first = i;
            if (j >= static_cast<int>(first))
            {
                const int count = j - static_cast<int>(first) + 1;
                luaL_checkstack(s, count, nullptr);
                // Q14: the loop is entered only while the start index has not passed the end index.
                if (static_cast<int>(first) <= j)
                {
                    const char* cursor = str + (first - 1);
                    ptrdiff_t remaining = count;
                    do
                    {
                        pushinteger(s, static_cast<unsigned char>(*cursor++));
                    } while (--remaining != 0);
                }
                return count;
            }
            return 0;
        }
    }
}
}   // namespace ns_hkbInternal_hks_string_byte

// @f4 0x141a41290  Havok/script/vm/virtualmachine/lib/lib-string.cpp:640
namespace ns_hkbInternal_hks_string_char {
struct lua_State
{
    uint8_t unk00[0x48];
    uint8_t* begin;
    uint8_t* end;
};

struct Local
{
    uint8_t data[0x220];
};

void hkbInternal_luaL_buffinit(lua_State* owner, Local* local);
bool hkbInternal_luaL_checkinteger(lua_State* owner, int index);
void hkbInternal_luaL_addchar(Local* local, uint8_t value);
void hkbInternal_luaL_pushresult(Local* local);

int hkbInternal_hks_string_char(lua_State* s)
{
    int count = (int)((s->begin - s->end) >> 4);
    Local b;
    hkbInternal_luaL_buffinit(s, &b);

    for (int index = 1; index <= count; ++index)
    {
        bool value = hkbInternal_luaL_checkinteger(s, index);
        hkbInternal_luaL_addchar(&b, value);
    }

    hkbInternal_luaL_pushresult(&b);
    return 1;
}
}   // namespace ns_hkbInternal_hks_string_char

// @f4 0x141a41310  Havok/script/vm/virtualmachine/lib/lib-string.cpp:655
namespace ns_hkbInternal_hks_string_rep {
namespace hkbInternal {

struct lua_State;

struct luaL_Buffer {
    char data[0x218];
};

namespace hks {

extern "C" const char* hkbInternal_luaL_checklstring(lua_State* L, int idx, unsigned __int64* len);
extern "C" unsigned int hkbInternal_luaL_checkinteger(lua_State* L, int idx);
extern "C" void hkbInternal_luaL_buffinit(lua_State* L, luaL_Buffer* B);
extern "C" void hkbInternal_luaL_addlstring(luaL_Buffer* B, const char* s, unsigned __int64 len);
extern "C" void hkbInternal_luaL_pushresult(luaL_Buffer* B);

// src: PC_PDB_2019 0x141a41310
__int64 string_rep(lua_State* s)
{
    luaL_Buffer b;
    unsigned __int64 len = 0;
    const char* str = hkbInternal_luaL_checklstring(s, 1, &len);
    unsigned int repeat = hkbInternal_luaL_checkinteger(s, 2);
    hkbInternal_luaL_buffinit(s, &b);
    if ((int)repeat > 0)
    {
        __int64 i = repeat;
        unsigned __int64 n = len;
        do
        {
            hkbInternal_luaL_addlstring(&b, str, n);
            --i;
        }
        while (i != 0);
    }
    hkbInternal_luaL_pushresult(&b);
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_string_rep

// @f4 0x141a413b0  Havok/script/vm/virtualmachine/lib/lib-string.cpp:673
namespace ns_hkbInternal_hks_string_len {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct lua_State;
    char const * luaL_checklstring(lua_State *state, int index, uint64_t *length);
}

struct Writer
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    float unknown008;
    uint8_t unknown00c[4];
};

struct Object
{
    uint8_t unknown000[0x48];
    Writer* writer;
};

int hkbInternal_hks_string_len(hkbInternal::lua_State* state)
{
    Object* object = (Object*)state;
    uint64_t length = 0;
    hkbInternal::luaL_checklstring(state, 1, &length);
    Writer* writer = object->writer;
    float value = (float)(int32_t)length;
    writer->unknown000 = 3;
    writer->unknown008 = value;
    object->writer = writer + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_string_len

// @f4 0x141a41410  Havok/script/vm/virtualmachine/lib/lib-string.cpp:681
namespace ns_hkbInternal_hks_string_sub {
extern const char str_empty[];   // ""

namespace hkbInternal
{
struct HksObject
{
    unsigned int t;
    void* v;
};

struct lua_State
{
    unsigned char m_header[0x48];
    HksObject* top;
    HksObject* base;
};

const char* luaL_checklstring(lua_State* s, int narg, size_t* len);
int luaL_checkinteger(lua_State* s, int narg);
int luaL_optinteger(lua_State* s, int narg, int def);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks
{
// hkbInternal::hks: clamps a 1-based [start, end] substring range to a string of length - 1 characters (0x141a41160)
void hkbInternal_hks_adjust_index(int* start, int* end, int length);

inline void settop(lua_State* s, int idx)
{
    HksObject* newTop = s->base + idx;
    for (HksObject* o = s->top; o < newTop; ++o)
        o->t = 0;
    s->top = newTop;
}

// src: PC_PDB_2019 0x141a41410
int string_sub(lua_State* s)
{
    const char* str;
    size_t length;
    // Q14: Reuse the string-length slot for the end index after reading the length.
    union {
        size_t stringLength;
        int end;
    } range;
    // Q14: The original start index occupies the low word of an eight-byte stack slot.
    union { int start; size_t indexStorage; };
    {
        range.stringLength = 0;
        str = luaL_checklstring(s, 1, &range.stringLength);
        start = luaL_checkinteger(s, 2);
        length = range.stringLength;
    }
    range.end = luaL_optinteger(s, 3, static_cast<int>(length));
    settop(s, 1);
    hkbInternal_hks_adjust_index(&start, &range.end, static_cast<int>(length) + 1);
    if (range.end >= start)
        hksi_lua_pushlstring(s, str + start - 1, range.end - start + 1);
    else
        hksi_lua_pushlstring(s, str_empty, 0);
    return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_string_sub

// @f4 0x141a414e0  Havok/script/vm/virtualmachine/lib/lib-string.cpp:703
void* hkbInternal_luaL_addchar(void*, int);
void* hkbInternal_luaL_buffinit(void*, void*);
void* hkbInternal_luaL_checklstring(void*, int, void*);
void* hkbInternal_luaL_pushresult(void*);

int hkbInternal_hks_stringChangeCase(void* apArg1, void* apArg2)
{
    void* tmp;
    unsigned char tmp2[544];
    tmp = 0;
    void* result = hkbInternal_luaL_checklstring(apArg1, 0 + 1, &tmp);
    hkbInternal_luaL_buffinit(apArg1, tmp2);
    __int64 value7 = 0;
    void* value8 = tmp;
    if (tmp != 0)
    {
        void* value3 = tmp;
        __int64 cur = 0;
        do
        {
            int result3 = ((int (*)(int))apArg2)(((signed char*)result)[cur]);
            hkbInternal_luaL_addchar(tmp2, result3);
            cur = cur + 1;
        } while (((unsigned __int64)(cur)) < (unsigned __int64)value3);
        value7 = cur;
        value8 = value3;
    }
    hkbInternal_luaL_pushresult(tmp2);
    return 1;
}

// @f4 0x141a41580  Havok/script/vm/virtualmachine/lib/lib-string.cpp:718
namespace ns_hkbInternal_hks_toUpperWrapper {
// Same code as 0x140011710 (matched). Original name unknown.
extern void (*imp_toupper)(void);

void hkbInternal_hks_toUpperWrapper(void)
{
    imp_toupper();
    return;
}
}   // namespace ns_hkbInternal_hks_toUpperWrapper

// @f4 0x141a41590  Havok/script/vm/virtualmachine/lib/lib-string.cpp:723
void hkbInternal_hks_stringChangeCase(void*, void (*)());
void hkbInternal_hks_toUpperWrapper();

void hkbInternal_hks_string_upper(void* apArg1)
{
    hkbInternal_hks_stringChangeCase(apArg1, hkbInternal_hks_toUpperWrapper);
}

// @f4 0x141a415b0  Havok/script/vm/virtualmachine/lib/lib-string.cpp:728
namespace ns_hkbInternal_hks_toLowerWrapper {
extern void (*imp_tolower)(void);

void hkbInternal_hks_toLowerWrapper(void)
{
    imp_tolower();
    return;
}
}   // namespace ns_hkbInternal_hks_toLowerWrapper

// @f4 0x141a415c0  Havok/script/vm/virtualmachine/lib/lib-string.cpp:733
void hkbInternal_hks_stringChangeCase(void*, void (*)());
void hkbInternal_hks_toLowerWrapper();

void hkbInternal_hks_string_lower(void* apArg1)
{
    hkbInternal_hks_stringChangeCase(apArg1, hkbInternal_hks_toLowerWrapper);
}

// @f4 0x141a415e0  Havok/script/vm/virtualmachine/lib/lib-string.cpp:738
namespace ns_hkbInternal_hks_string_reverse {
struct HksLuaState;
struct HksLuaBuffer {
    char data[0x220];
};

extern "C" const char* hkbInternal_luaL_checklstring(HksLuaState* L, int arg, uint64_t* len);
extern "C" void hkbInternal_luaL_buffinit(HksLuaState* L, HksLuaBuffer* B);
extern "C" void hkbInternal_luaL_addchar(HksLuaBuffer* B, char c);
extern "C" int hkbInternal_luaL_pushresult(HksLuaBuffer* B);

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a415e0
int string_reverse(HksLuaState* s)
{
    uint64_t len = 0;
    HksLuaBuffer b;
    const char* str = hkbInternal_luaL_checklstring(s, 1, &len);
    hkbInternal_luaL_buffinit(s, &b);
    const char* p = str + len - 1;
    if (p >= str) {
        do {
            hkbInternal_luaL_addchar(&b, *p);
            --p;
        } while (p >= str);
    }
    hkbInternal_luaL_pushresult(&b);
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_string_reverse

// @f4 0x141a41670  Havok/script/vm/virtualmachine/lib/lib-string.cpp:756
namespace ns_hkbInternal_hks_dump_writer {
void hkbInternal_luaL_addlstring(void*, void*, void*, void*);

int hkbInternal_hks_dump_writer(void* s, void* data, void* size, void* buffer)
{
    hkbInternal_luaL_addlstring(buffer, data, size, buffer);
    return 0;
}
}   // namespace ns_hkbInternal_hks_dump_writer

// @f4 0x141a41690  Havok/script/vm/virtualmachine/lib/lib-string.cpp:763
namespace ns_hkbInternal_hks_string_dump {
struct Local;
struct Owner;
struct LocalOwner;

struct HksObject {
    uint32_t value;
    uint8_t unk04[0x0c];
};

struct lua_State {
    uint8_t unk00[0x48];
    HksObject* current;
    HksObject* last;
};

struct LocalLocal {
    uint8_t data[0x220];
};

extern char hkbInternal_hks_dump_writer_address[];
extern const char str_unable_to_dump_the_function_given[];
void hkbInternal_luaL_checktype(LocalOwner*,int,int);
void hkbInternal_luaL_buffinit(Owner*,Local*);
int hkbInternal_lua_dump(lua_State* ctx, const void* callback, LocalLocal* local);
int hkbInternal_luaL_error(lua_State* ctx, const char* message);
void hkbInternal_luaL_pushresult(Local*);

int hkbInternal_hks_string_dump(lua_State* s)
{
    int count = 1;
    hkbInternal_luaL_checktype((LocalOwner*)s, count, count + 5);

    HksObject* last = s->last;
    HksObject* slot = s->current;
    HksObject* end = last + 1;
    while (slot < end) {
        slot->value = 0;
        ++slot;
    }
    s->current = end;

    LocalLocal b;
    hkbInternal_luaL_buffinit((Owner*)s, (Local*)&b);
    if (hkbInternal_lua_dump(s, hkbInternal_hks_dump_writer_address, &b))
        return hkbInternal_luaL_error(s, str_unable_to_dump_the_function_given);
    hkbInternal_luaL_pushresult((Local*)&b);
    return 1;
}
}   // namespace ns_hkbInternal_hks_string_dump

// @f4 0x141a41730  Havok/script/vm/virtualmachine/lib/lib-struct.cpp:23
namespace ns_hkbInternal_hks_struct_totable {
struct Object {
    uint32_t kind;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

struct lua_State {
    uint64_t m_flags;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Object* end;
    Object* current;
};

void hkbInternal_luaL_checkany(lua_State* owner, int mode);
void hkbInternal_hksL_totable(lua_State* owner, uint32_t flags);
void hkbInternal_luaL_checktype(lua_State* owner, int count, int total);

int hkbInternal_hks_struct_totable(lua_State* s)
{
    int mode = 1;
    hkbInternal_luaL_checkany(s, mode);

    Object* current = s->current;
    if (current < s->end)
    {
        uint32_t flags = current->kind & 0xf;
        if (flags == 0xc)
        {
            hkbInternal_hksL_totable(s, flags);
            return 1;
        }
    }

    int count = 1;
    hkbInternal_luaL_checktype(s, count, count + 4);
    return 1;
}
}   // namespace ns_hkbInternal_hks_struct_totable

// @f4 0x141a41790  Havok/script/vm/virtualmachine/lib/lib-struct.cpp:37
extern void hkbInternal_luaL_checktype(uint64_t, uint64_t, uint64_t);

uint64_t hkbInternal_hks_struct_name(int64_t s)
{
  hkbInternal_luaL_checktype((uint64_t)(s), (uint64_t)(1), (uint64_t)(0xc));
  *(uint64_t *)(*(int64_t *)(s + 0x50) + 8) =
       *(uint64_t *)
        (*(int64_t *)(*(int64_t *)(*(int64_t *)(s + 0x50) + 8) + 0x18) + 0x18);
  **(uint32_t **)(s + 0x50) = 4;
  return 1;
}

// @f4 0x141a417e0  Havok/script/vm/virtualmachine/lib/lib-struct.cpp:45
namespace ns_hkbInternal_hks_struct_isdefined {
namespace hkbInternal {

struct lua_State;

namespace hks {
class InternString;
class StructProto;
namespace StructUtil {
const StructProto* findProto(lua_State* s, InternString* name);
}
} // namespace hks

const char* luaL_checklstring(lua_State* s, int narg, unsigned __int64* len);

enum HksObjectType {
    TBOOLEAN = 1
};

union HksValue {
    hks::InternString* str;
    int boolean;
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

namespace hks {

int struct_isdefined(lua_State* s);

// src: PC_PDB_2019 0x141a417e0
int struct_isdefined(lua_State* s) {
    luaL_checklstring(s, 1, 0);
    HksObject* base = s->m_apistack.base;
    hks::InternString* name = base->v.str;
    bool defined = StructUtil::findProto(s, name) != 0;
    HksObject* top = s->m_apistack.top;
    top->t = TBOOLEAN;
    top->v.boolean = defined ? 1 : 0;
    s->m_apistack.top = top + 1;
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_struct_isdefined

// @f4 0x141a41840  Havok/script/vm/virtualmachine/lib/lib-struct.cpp:56
namespace ns_hkbInternal_hks_struct_describe {
namespace hkbInternal
{
    namespace hks
    {
        class InternString
        {
        public:
            uint64_t m_lengthbits;
            uint32_t m_hash;
            uint32_t m_refCount;
            uint32_t m_flags;
            char m_data[1];
        };

        struct StructSlot
        {
            InternString* m_name;
            uint16_t m_structId;
            uint8_t m_type;
            uint8_t m_pad0b;
            uint32_t m_inherited;
            uint32_t m_location;
            uint32_t m_pad14;
        };

        class StructProto
        {
        public:
            uint64_t m_numSlots;
            uint32_t m_hasMeta;
            uint32_t m_isProxy;
            uint32_t m_pad10;
            uint16_t m_vmid;
            uint16_t m_pad16;
            InternString* m_name;
            StructSlot m_slots[1];

            const StructSlot& MetaSlot() const { return m_slots[1]; }
        };
    }

    struct HksObject
    {
        int32_t t;
        int32_t pad04;
        union
        {
            void* ptr;
            float number;
            int32_t boolean;
            hks::InternString* str;
        } v;
    };

    struct lua_State
    {
        uint8_t m_header[0x48];
        HksObject* m_top;
        HksObject* m_base;
    };
}

using hkbInternal::lua_State;
using hkbInternal::HksObject;
using hkbInternal::hks::InternString;
using hkbInternal::hks::StructProto;
using hkbInternal::hks::StructSlot;

const char* hkbInternal_luaL_checklstring(lua_State* s, int index, size_t* length);
const StructProto* hkbInternal_hks_StructUtil_findProto_InternString(lua_State* s, InternString* name);
const StructProto* hkbInternal_hks_StructUtil_findProto_uint(lua_State* s, unsigned int id);
int hkbInternal_luaL_error(lua_State* s, const char* format, ...);
void hkbInternal_lua_createtable(lua_State* s, int narray, int nrec);
void hkbInternal_lua_concat(lua_State* s, int n);
void hkbInternal_hksi_lua_pushlstring(lua_State* s, const char* str, size_t length);
void hkbInternal_hksi_lua_setfield(lua_State* s, int index, const char* key);
void hkbInternal_hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

extern const char* hkbInternal_hks_s_compilerTypeName_2[];

namespace
{
    inline const char* getstr(const InternString* str)
    {
        return str->m_data;
    }

    inline void pushnil(lua_State* s)
    {
        HksObject* top = s->m_top;
        top->t = 0;
        s->m_top = top + 1;
    }

    inline void pushstring(lua_State* s, const char* str)
    {
        if (str == 0)
            pushnil(s);
        else
            hkbInternal_hksi_lua_pushlstring(s, str, strlen(str));
    }

    inline void pushboolean(lua_State* s, int value)
    {
        HksObject* top = s->m_top;
        top->v.boolean = value != 0;
        top->t = 1;
        s->m_top = top + 1;
    }

    inline void removeAt(lua_State* s, int index)
    {
        HksObject* top = s->m_top;
        for (int i = index; i < 0; ++i)
            top[i] = top[i + 1];
        s->m_top = top - 1;
    }
}

namespace hkbInternal
{
    namespace hks
    {
        // src: PC_PDB_2019 0x141a41840
        // Builds a table describing a registered structure: name, proxy flag, vm id, meta type and slot types.
        int struct_describe(lua_State* s)
        {
            hkbInternal_luaL_checklstring(s, 1, 0);
            const StructProto* proto = hkbInternal_hks_StructUtil_findProto_InternString(s, s->m_base->v.str);
            if (proto == 0)
                return hkbInternal_luaL_error(s, "Structure '%s' is not defined.", getstr(s->m_base->v.str));

            hkbInternal_lua_createtable(s, 0, 0);
            pushstring(s, getstr(proto->m_name));
            hkbInternal_hksi_lua_setfield(s, 2, "__name");
            if (proto->m_isProxy != 0)
            {
                pushboolean(s, 1);
                hkbInternal_hksi_lua_setfield(s, 2, "__proxytable");
            }
            {
                HksObject* top = s->m_top;
                top->v.number = (float)proto->m_vmid;
                top->t = 3;
                s->m_top = top + 1;
            }
            hkbInternal_hksi_lua_setfield(s, 2, "__vmid");
            if (proto->m_hasMeta != 0)
            {
                uint8_t metaType = proto->MetaSlot().m_type;
                if (metaType == 12)
                {
                    hkbInternal_hksi_lua_pushlstring(s, "structure ", 10);
                    pushstring(s, getstr(hkbInternal_hks_StructUtil_findProto_uint(s, proto->MetaSlot().m_structId)->m_name));
                    hkbInternal_lua_concat(s, 2);
                }
                else if (metaType == 5)
                    pushstring(s, "table");
                else
                    pushstring(s, "object");
                hkbInternal_hksi_lua_setfield(s, 2, "__meta");
            }

            for (unsigned int i = 0; i < proto->m_numSlots; ++i)
            {
                const StructSlot& slot = proto->m_slots[i];
                if (slot.m_inherited == 0)
                {
                    pushstring(s, getstr(slot.m_name));
                    uint8_t type = slot.m_type;
                    if (type == 12)
                    {
                        hkbInternal_hksi_lua_pushlstring(s, "structure ", 10);
                        pushstring(s, getstr(hkbInternal_hks_StructUtil_findProto_uint(s, slot.m_structId)->m_name));
                        hkbInternal_lua_concat(s, 2);
                    }
                    else if (type == 0)
                        pushstring(s, "object");
                    else
                        pushstring(s, hkbInternal_hks_s_compilerTypeName_2[type]);
                    hkbInternal_hks_obj_settable(s, s->m_base + 1, s->m_top - 2, s->m_top - 1);
                    s->m_top -= 2;
                }
            }

            removeAt(s, -(int)(s->m_top - s->m_base));
            return 1;
        }
    }
}
}   // namespace ns_hkbInternal_hks_struct_describe

// @f4 0x141a41bd0  Havok/script/vm/virtualmachine/lib/lib-struct.cpp:128
namespace ns_hkbInternal_hks_struct_create {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkbInternal {
namespace hks {
struct InternString
{
    uint8_t pad0[0x14];
    char m_data[1];
};
}

struct HksObject
{
    unsigned int t;
    hks::InternString* v; // HksValue
};

namespace hks {
struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
}

struct lua_State
{
    uint8_t pad0[0x48];
    hks::ApiStack m_apistack;
};
}

void* hkbInternal_hksi_hks_createstruct(hkbInternal::lua_State*, void*);
void* hkbInternal_hks_StructUtil_findProto_InternString(hkbInternal::lua_State*, hkbInternal::hks::InternString*);
void* hkbInternal_luaL_checklstring(hkbInternal::lua_State*, int, unsigned __int64*);
int hkbInternal_luaL_error(hkbInternal::lua_State*, const char*, ...);

namespace hkbInternal {
namespace hks {
// src: PC_PDB_2019 0x141a41bd0
int struct_create(lua_State* s)
{
    hkbInternal_luaL_checklstring(s, 1, 0);
    void* proto = hkbInternal_hks_StructUtil_findProto_InternString(s, s->m_apistack.base->v);
    if (proto == 0)
    {
        return hkbInternal_luaL_error(s, "Structure '%s' is not defined.", s->m_apistack.base->v->m_data);
    }
    hkbInternal_hksi_hks_createstruct(s, proto);
    return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_struct_create

// @f4 0x141a41c40  Havok/script/vm/virtualmachine/lib/lib-table.cpp:19
namespace ns_hkbInternal_hks_table_concat {
namespace hkbInternal {

struct HksObject {
    int type;
    char pad[0xc];
};

struct lua_State {
    char pad[0x48];
    HksObject* top;
    HksObject* base;
};

struct luaL_Buffer {
    char storage[0x220];
};

void hksL_checktable(lua_State*, int);
const char* luaL_optlstring(lua_State*, int, const char*, size_t*);
int luaL_optinteger(lua_State*, int, int);
size_t hks_obj_objlen(lua_State*, const HksObject*);
void hks_obj_rawgeti(lua_State*, const HksObject*, int, HksObject*);
void luaL_buffinit(lua_State*, luaL_Buffer*);
void luaL_addlstring(luaL_Buffer*, const char*, size_t);

extern "C" {
void hkbInternal_luaL_addvalue(luaL_Buffer*);
void hkbInternal_luaL_pushresult(luaL_Buffer*);
}

namespace hks {

// src: PC_PDB_2019 0x141a41c40
int table_concat(lua_State* s)
{
    hksL_checktable(s, 1);
    size_t len = 0;
    const char* sep = luaL_optlstring(s, 2, "", &len);
    int b = luaL_optinteger(s, 3, 1);
    size_t n = 0;
    if (s->base < s->top)
        n = hks_obj_objlen(s, s->base);
    int e = luaL_optinteger(s, 4, (int)n);
    luaL_Buffer buf;
    luaL_buffinit(s, &buf);
    if (b <= e) {
        size_t seplen = len;
        for (; b <= e; ++b) {
            HksObject* top = s->top;
            hks_obj_rawgeti(s, s->base, b, top);
            s->top = top + 1;
            hkbInternal_luaL_addvalue(&buf);
            if (b < e)
                luaL_addlstring(&buf, sep, seplen);
        }
    }
    hkbInternal_luaL_pushresult(&buf);
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_table_concat

// @f4 0x141a41d60  Havok/script/vm/virtualmachine/lib/lib-table.cpp:46
namespace ns_hkbInternal_hks_table_foreach {
// Havok Script (hks) table library: foreach, as Lua 5.1's ltablib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        union
        {
            void* v;
            float n;
        };
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    enum
    {
        LUA_TNIL = 0,
        LUA_TNUMBER = 3,
        LUA_TTABLE = 5,
        LUA_TFUNCTION = 6
    };

    void lua_call(lua_State* L, int nargs, int nresults);
    void hks_obj_next(lua_State* L, const HksObject* t, HksObject* key, HksObject* value);

    __forceinline void hksi_lua_settop(lua_State* L, int idx)
    {
        HksObject* newtop = L->m_base + idx;
        for (HksObject* top = L->m_top; top < newtop; ++top)
            top->t = LUA_TNIL;
        L->m_top = newtop;
    }

    __forceinline void hksi_lua_pushnil(lua_State* L)
    {
        HksObject* top = L->m_top;
        top++->t = LUA_TNIL;
        L->m_top = top;
    }

    // the next key/value pair of the table at stack slot 1 after the key on top
    __forceinline int hksi_lua_next1(lua_State* L)
    {
        HksObject* top = L->m_top;
        hks_obj_next(L, L->m_base, top - 1, top);
        L->m_top = top + 1;
        if ((top[-1].t & 0xf) == LUA_TNIL)
        {
            L->m_top -= 2;
            return 0;
        }
        return 1;
    }


    __forceinline void hksi_lua_pushvalue_pos(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        HksObject* top = L->m_top;
        *top = *o;
        L->m_top = top + 1;
    }

    __forceinline void hksi_lua_pushvalue_neg(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        *top = top[idx];
        L->m_top = top + 1;
    }
}

void hkbInternal_luaL_checktype(hkbInternal::lua_State* L, int narg, int t);   // hkbInternal::luaL_checktype

// src: PC_PDB_2019 0x141a41d60
int hkbInternal_hks_table_foreach(hkbInternal::lua_State* s)   // foreach
{
    using namespace hkbInternal;
    hkbInternal_luaL_checktype(s, 1, LUA_TTABLE);
    hkbInternal_luaL_checktype(s, 2, LUA_TFUNCTION);
    hksi_lua_settop(s, 2);
    hksi_lua_pushnil(s);   // first key
    while (hksi_lua_next1(s))
    {
        hksi_lua_pushvalue_pos(s, 2);
        hksi_lua_pushvalue_neg(s, -3);   // key
        hksi_lua_pushvalue_neg(s, -3);   // value
        lua_call(s, 2, 1);
        const HksObject* r = s->m_top - 1;
        if (!(r >= s->m_base && (r->t & 0xf) == LUA_TNIL))
            return 1;
        s->m_top -= 2;   // remove value and result
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_table_foreach

// @f4 0x141a41e90  Havok/script/vm/virtualmachine/lib/lib-table.cpp:68
namespace ns_hkbInternal_hks_table_foreachi {
namespace hkbInternal {

// A script value: its type tag in the low four bits, then the value.
struct HksObject {
    uint32_t t;
    union {
        float n;
        void* p;
    } v;
};

enum { LUA_TNIL = 0, LUA_TNUMBER = 3, LUA_TTABLE = 5, LUA_TIFUNCTION = 6 };

struct lua_State {
    uint8_t stateData[0x48];
    HksObject* top;
    HksObject* base;
};

void hkbInternal_luaL_checktype(lua_State* L, int narg, int t);  // luaL_checktype
size_t hks_obj_objlen(lua_State* L, const HksObject* o);
void hks_obj_rawgeti(lua_State* L, const HksObject* t, int n, HksObject* res);
void lua_call(lua_State* L, int nargs, int nresults);  // lua_call

namespace hks {

// The stack slot of a positive index.
inline HksObject* index2adr(lua_State* L, int idx) { return L->base + (idx - 1); }

// Sets the stack top to a negative index (the index's slot becomes the new top).
inline void settop(lua_State* L, int idx) { L->top += idx + 1; }

inline void pushvalue(lua_State* L, int idx)
{
    HksObject* top = L->top;
    *top = *index2adr(L, idx);
    L->top = top + 1;
}

inline void pushnumber(lua_State* L, float n)
{
    HksObject* top = L->top;
    top->t = LUA_TNUMBER;
    top->v.n = n;
    L->top = top + 1;
}

inline void rawgeti(lua_State* L, int idx, int n)
{
    HksObject* top = L->top;
    hks_obj_rawgeti(L, index2adr(L, idx), n, top);
    L->top = top + 1;
}

int table_foreachi(lua_State* L);

// table.foreachi: calls the function with each index and value of the array part until it returns a non-nil value.
// src: PC_PDB_2019 0x141a41e90
int table_foreachi(lua_State* s)
{
    hkbInternal_luaL_checktype(s, 1, LUA_TTABLE);
    hkbInternal_luaL_checktype(s, 2, LUA_TIFUNCTION);
    HksObject* newTop = s->base + 2;
    for (HksObject* o = s->top; o < newTop; ++o)
        o->t = LUA_TNIL;
    s->top = newTop;
    int n = 0;
    if (s->base < newTop)
        n = static_cast<int>(hks_obj_objlen(s, s->base));
    for (int i = 1; i <= n; ++i) {
        pushvalue(s, 2);
        pushnumber(s, static_cast<float>(i));
        rawgeti(s, 1, i);
        lua_call(s, 2, 1);
        HksObject* result = s->top - 1;
        if (result < s->base || (result->t & 0xf) != LUA_TNIL)
            return 1;
        settop(s, -2);
    }
    return 0;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_table_foreachi

// @f4 0x141a41fb0  Havok/script/vm/virtualmachine/lib/lib-table.cpp:96
namespace ns_hkbInternal_hks_table_insert {
// src: PC_PDB_2019 0x141a41fb0 hkbInternal::hks::table_insert
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State { char pad[0x48]; HksObject* m_top; HksObject* m_base; };
void hksL_checktable(lua_State* s, int narg);
unsigned long long hks_obj_objlen(lua_State* s, const HksObject* o);
void hks_obj_rawgeti(lua_State* s, const HksObject* t, int n, HksObject* out);
void hks_obj_rawseti(lua_State* s, const HksObject* t, int n, const HksObject* v);
int luaL_checkinteger(lua_State* s, int narg);
int luaL_error(lua_State* s, const char* fmt, ...);
namespace hks {
int table_insert(lua_State* s)
{
  int nargs = (int)(s->m_top - s->m_base);
  hksL_checktable(s, 1);
  int n;
  if (s->m_base >= s->m_top)
    n = 0;
  else
    n = (int)hks_obj_objlen(s, s->m_base);
  int pos;
  if (nargs == 2) {
    pos = n + 1;
  } else if (nargs > 2) {
    pos = luaL_checkinteger(s, 2);
    HksObject* newTop = s->m_base + 3;
    for (HksObject* p = s->m_top; p < newTop; p++) p->t = 0;
    s->m_top = newTop;
  } else {
    return luaL_error(s, "inserted value must be specified");
  }
  for (int i = n; i >= pos; i--) {
    HksObject* top = s->m_top;
    hks_obj_rawgeti(s, s->m_base, i, top);
    s->m_top = top + 1;
    hks_obj_rawseti(s, s->m_base, i + 1, s->m_top - 1);
    s->m_top--;
  }
  hks_obj_rawseti(s, s->m_base, pos, s->m_top - 1);
  s->m_top--;
  return 0;
}
}
}
}   // namespace ns_hkbInternal_hks_table_insert

// @f4 0x141a420e0  Havok/script/vm/virtualmachine/lib/lib-table.cpp:127
namespace ns_hkbInternal_hks_table_create {
void hkbInternal_lua_createtable(void*, int, int);
int hkbInternal_luaL_checkinteger(void*, int);

int hkbInternal_hks_table_create(void* s)
{
    int result = hkbInternal_luaL_checkinteger(s, 1);
    int result2 = hkbInternal_luaL_checkinteger(s, 2);
    hkbInternal_lua_createtable(s, result, result2);
    return 1;
}
}   // namespace ns_hkbInternal_hks_table_create

// @f4 0x141a42130  Havok/script/vm/virtualmachine/lib/lib-table.cpp:136
namespace ns_hkbInternal_hks_table_getn {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {

struct lua_State;
struct HksObject;

struct StackValue
{
    uint32_t type;
    uint8_t unknown004[4];
    float number;
    uint8_t unknown00c[4];
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stack;
    StackValue* object;
};

struct HksObject
{
    uint8_t unknown000[1];
};

void hksL_checktable(lua_State* state, int index);

uint64_t hks_obj_objlen(lua_State* state, const HksObject* object);

}

int hkbInternal_hks_table_getn(hkbInternal::lua_State* s)
{
    hkbInternal::hksL_checktable(s, 1);
    uint64_t length = (s->object >= s->stack)
        ? 0
        : hkbInternal::hks_obj_objlen(s, (const hkbInternal::HksObject*)s->object);
    hkbInternal::StackValue* slot = s->stack;
    slot->type = 3;
    slot->number = (float)(int)length;
    s->stack = slot + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_table_getn

// @f4 0x141a42190  Havok/script/vm/virtualmachine/lib/lib-table.cpp:143
void hkbInternal_hks_obj_rawgeti(__int64, __int64, int, __int64);
void hkbInternal_hks_obj_rawseti(__int64, __int64, int, __int64);
__int64 hkbInternal_hks_obj_objlen(__int64, __int64);
int hkbInternal_luaL_optinteger(__int64, int, int);
void hkbInternal_hksL_checktable(__int64, int);

int hkbInternal_hks_table_remove(__int64 obj)
{
    __int64 objlen;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    unsigned int value9;
    __int64 value10;
    __int64 value11;
    __int64 ptr;
    unsigned int value12;
    __int64 value13;
    __int64 value14;
    hkbInternal_hksL_checktable(obj, 1);
    __int64 value = *(__int64*)(obj + 0x50);
    if ((unsigned __int64)value >= (unsigned __int64)*(__int64*)(obj + 0x48)) {
        objlen = 0;
    } else {
        objlen = hkbInternal_hks_obj_objlen(obj, value);
    }
    unsigned int optinteger = hkbInternal_luaL_optinteger(obj, 2, (unsigned int)objlen);
    unsigned int value4 = optinteger;
    if ((int)optinteger >= 1) {
        if ((int)optinteger <= (int)(unsigned int)objlen) {
            value5 = *(__int64*)(obj + 0x50);
            value6 = *(__int64*)(obj + 0x48);
            hkbInternal_hks_obj_rawgeti(obj, value5, optinteger, value6);
            *(__int64*)(obj + 0x48) = value6 + 16;
            if ((int)value4 < (int)(unsigned int)objlen) {
                do {
                    value7 = *(__int64*)(obj + 0x48);
                    value8 = *(__int64*)(obj + 0x50);
                    value9 = value4 + 1;
                    hkbInternal_hks_obj_rawgeti(obj, value8, value9, value7);
                    value10 = *(__int64*)(obj + 0x50);
                    value11 = value7 + 16;
                    *(__int64*)(obj + 0x48) = value11;
                    hkbInternal_hks_obj_rawseti(obj, value10, value4, value11 + -16);
                    *(__int64*)(obj + 0x48) += (__int64)-16;
                    value4 = value9;
                } while ((int)value9 < (int)(unsigned int)objlen);
            }
            ptr = *(__int64*)(obj + 0x48);
            value12 = (unsigned int)objlen;
            value13 = ptr + 16;
            *(int*)ptr = 0;
            value14 = *(__int64*)(obj + 0x50);
            *(__int64*)(obj + 0x48) = value13;
            hkbInternal_hks_obj_rawseti(obj, value14, value12, value13 + -16);
            *(__int64*)(obj + 0x48) += (__int64)-16;
            return 1;
        }
    }
    return 0;
}

// @f4 0x141a422d0  Havok/script/vm/virtualmachine/lib/lib-table.cpp:167
namespace ns_hkbInternal_hks_table_maxn {
namespace hkbInternal
{
struct hksInstruction;

union HksValue
{
    uint64_t bits;
    float number;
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
    uint64_t uiUnknown00;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* m_next;
};

struct HksGlobal;

struct CallStack
{
    struct ActivationRecord;
    ActivationRecord* uiUnknown00;
    ActivationRecord* uiUnknown08;
    ActivationRecord* uiUnknown10;
    const hksInstruction* uiUnknown18;
    const hksInstruction* uiUnknown20;
    int uiUnknown28;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

void hksL_checktable(lua_State* s, int index);
void hks_obj_next(lua_State* s, const HksObject* table, HksObject* key, HksObject* value);
float hks_obj_tonumber(lua_State* s, const HksObject* object);

inline int lua_nextT(lua_State* s, int idx)
{
    const HksObject* table = s->m_apistack.base + (idx - 1);
    HksObject* key = s->m_apistack.top - 1;
    HksObject* value = key + 1;
    hks_obj_next(s, table, key, value);
    s->m_apistack.top = value + 1;
    if ((key->t & 0xf) == 0)
    {
        s->m_apistack.top -= 2;
        return 0;
    }
    return 1;
}

inline void lua_popT(lua_State* s, int n)
{
    s->m_apistack.top -= n;
}

inline float lua_tonumberT(lua_State* s, int idx)
{
    const HksObject* o = s->m_apistack.top + idx;
    if (o < s->m_apistack.base)
        return 0.0f;
    return hks_obj_tonumber(s, o);
}

inline void lua_settopT(lua_State* s, int index)
{
    if (index >= 0)
    {
        HksObject* top = s->m_apistack.top;
        HksObject* end = s->m_apistack.base + index;
        for (; top < end; ++top)
            top->t = 0;
        s->m_apistack.top = end;
    }
    else
        s->m_apistack.top += index + 1;
}

inline void lua_pushnilT(lua_State* s)
{
    HksObject* top = s->m_apistack.top;
    top->t = 0;
    s->m_apistack.top = top + 1;
}

inline void lua_pushnumberT(lua_State* s, float n)
{
    HksObject* top = s->m_apistack.top;
    top->t = 3;
    top->v.number = n;
    s->m_apistack.top = top + 1;
}

namespace hks
{
// src: PC_PDB_2019 0x141a422d0
int table_maxn(lua_State* s)
{
    float maximum = 0.0f;
    hksL_checktable(s, 1);
    lua_settopT(s, 1);
    lua_pushnilT(s);
    while (lua_nextT(s, 1))
    {
        const HksObject* value = s->m_apistack.top - 1;
        lua_popT(s, 1);
        const HksObject* base = s->m_apistack.base;
        const HksObject* key = value - 1;
        if ((key < base ? 0 : (key->t & 0xf)) != 3)
            continue;
        const float index = lua_tonumberT(s, -1);
        if (index > maximum)
            maximum = index;
    }
    lua_settopT(s, 0);
    lua_pushnumberT(s, maximum);
    return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_table_maxn

// @f4 0x141a423f0  Havok/script/vm/virtualmachine/lib/lib-table.cpp:191
namespace ns_hkbInternal_hks_swap {
extern void hkbInternal_hks_obj_rawseti(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_swap(int64_t s,uint32_t i,uint32_t j)
{
  hkbInternal_hks_obj_rawseti((uint64_t)(s), (uint64_t)(*(uint64_t *)(s + 0x50)), (uint64_t)(i), (uint64_t)(*(int64_t *)(s + 0x48) + -0x10));
  *(int64_t *)(s + 0x48) = *(int64_t *)(s + 0x48) + -0x10;
  hkbInternal_hks_obj_rawseti((uint64_t)(s), (uint64_t)(*(uint64_t *)(s + 0x50)), (uint64_t)(j), (uint64_t)(*(int64_t *)(s + 0x48) + -0x10));
  *(int64_t *)(s + 0x48) = *(int64_t *)(s + 0x48) + -0x10;
  return;
}
}   // namespace ns_hkbInternal_hks_swap

// @f4 0x141a42450  Havok/script/vm/virtualmachine/lib/lib-table.cpp:197
namespace ns_hkbInternal_hks_lessthan {
// Havok Script (hks) table library: sort_comp, as Lua 5.1's ltablib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        union
        {
            void* v;
            int b;
        };
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    enum
    {
        LUA_TNIL = 0,
        LUA_TBOOLEAN = 1
    };

    int hksi_lua_lessthan(lua_State* L, int index1, int index2);
    void hksi_lua_pushvalue(lua_State* L, int idx);
    void lua_call(lua_State* L, int nargs, int nresults);

    // the function argument (stack slot 2)
    __forceinline void hks_pushsortfunction(lua_State* L)
    {
        const HksObject* fn = L->m_base + 1;
        HksObject* top = L->m_top;
        *top = *fn;
        L->m_top = top + 1;
    }

    // move the top value down to slot -3
    __forceinline void hks_insert3(lua_State* L)
    {
        HksObject* __restrict top = L->m_top;
        HksObject c = *(top + (-1));
        top[-1] = top[-2];
        top[-2] = top[-3];
        top[-3] = c;
        L->m_top = top;
    }

    __forceinline int hksi_lua_toboolean(lua_State* L, int idx)
    {
        const HksObject* o = L->m_top + idx;
        if (o < L->m_base)
            return 0;
        int t = o->t & 0xf;
        return !(t == LUA_TNIL || (t == LUA_TBOOLEAN && o->b == 0));
    }
}

// src: PC_PDB_2019 0x141a42450
int hkbInternal_hks_lessthan(hkbInternal::lua_State* s, int i, int j, int flag)   // sort_comp
{
    using namespace hkbInternal;
    if (flag)   // no function? use the standard comparison
        return hksi_lua_lessthan(s, i, j);
    hksi_lua_pushvalue(s, i);
    if (j < 0)
        --j;
    hksi_lua_pushvalue(s, j);
    hks_pushsortfunction(s);
    hks_insert3(s);
    lua_call(s, 2, 1);
    int res = hksi_lua_toboolean(s, -1);
    s->m_top -= 1;
    return res;
}
}   // namespace ns_hkbInternal_hks_lessthan

// @f4 0x141a42530  Havok/script/vm/virtualmachine/lib/lib-table.cpp:220
namespace ns_hkbInternal_hks_quicksort {
namespace hkbInternal {
union HksValue {
  void *ptr;
  float number;
};
struct HksObject {
  unsigned t;
  HksValue v;
};
struct lua_State;
extern void hks_obj_rawgeti(lua_State *, const HksObject *, int, HksObject *);
struct lua_State {
  char callState[72];
  struct ApiStack {
    HksObject *top, *base;
  } m_apistack;
  void get(int index) {
    HksObject *top = m_apistack.top;
    hks_obj_rawgeti(this, m_apistack.base, index, top);
    m_apistack.top = top + 1;
  }
  void removeSecond() {
    HksObject *top = m_apistack.top;
    HksObject *src = top - 1;
    HksObject *dst = src - 1;
    for (int i = 0; i < 2; ++i)
      *dst++ = *src++;
    m_apistack.top = top - 1;
  }
};
namespace hks {
extern int hkbInternal_hks_lessthan(lua_State *, int, int, int);
extern void hkbInternal_hks_swap(lua_State *, int, int);
// src: PC_PDB_2019 0x141a42530
void quicksort(lua_State *s, int l, int r, int flag) {
  if (l >= r)
    return;
  s->get(l);
  s->get(r);
  if (hkbInternal_hks_lessthan(s, -1, -2, flag))
    hkbInternal_hks_swap(s, l, r);
  else
    s->m_apistack.top -= 2;
  if (r - l == 1)
    return;
  int mid = (l + r) / 2;
  s->get(l);
  s->get(mid);
  if (hkbInternal_hks_lessthan(s, -2, -1, flag)) {
    s->removeSecond();
    s->get(r);
    if (hkbInternal_hks_lessthan(s, -2, -1, flag))
      s->m_apistack.top -= 2;
    else
      hkbInternal_hks_swap(s, mid, r);
  } else
    hkbInternal_hks_swap(s, l, mid);
  if (r - l == 2)
    return;
  s->get(mid);
  int i = l + 1, j = r - 1;
  while (i <= j) {
    s->get(i);
    while (hkbInternal_hks_lessthan(s, -1, -2, flag)) {
      --s->m_apistack.top;
      s->get(++i);
    }
    s->get(j);
    while (hkbInternal_hks_lessthan(s, -3, -1, flag)) {
      --s->m_apistack.top;
      s->get(--j);
    }
    if (i <= j) {
      if (i != j)
        hkbInternal_hks_swap(s, i, j);
      else
        s->m_apistack.top -= 2;
      ++i;
      --j;
    } else
      s->m_apistack.top -= 2;
  }
  --s->m_apistack.top;
  quicksort(s, l, j, flag);
  quicksort(s, i, r, flag);
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_quicksort

// @f4 0x141a42890  Havok/script/vm/virtualmachine/lib/lib-table.cpp:319
namespace ns_hkbInternal_hks_table_sort {
// Havok Script (hks) table library: sort, as Lua 5.1's ltablib.c, with the hks stack inlines.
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
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    enum
    {
        LUA_TNONE = -1,
        LUA_TNIL = 0,
        LUA_TFUNCTION = 6,
        LUA_TIFUNCTION = 9,
        LUA_TCFUNCTION = 10
    };

    namespace hks
    {
        void quicksort(lua_State* L, int lo, int up, int noFunction);
    }

    void hksL_checktable(lua_State* L, int narg);
    size_t hks_obj_objlen(lua_State* L, const HksObject* o);
    void luaL_argcheck(lua_State* L, int cond, int narg, const char* extramsg);

    // a positive index's slot, or null past the top
    __forceinline const HksObject* hks_argslot(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        return o < L->m_top ? o : 0;
    }

    __forceinline size_t hksi_lua_objlen(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        return hks_obj_objlen(L, o);
    }

    __forceinline void hksi_lua_settop(lua_State* L, int idx)
    {
        HksObject* newtop = L->m_base + idx;
        for (HksObject* top = L->m_top; top < newtop; ++top)
            top->t = LUA_TNIL;
        L->m_top = newtop;
    }

    __forceinline int hksi_lua_isnil(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        return (o->t & 0xf) == LUA_TNIL;
    }

    __forceinline int hksi_lua_type(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return LUA_TNONE;
        int t = o->t & 0xf;
        if (t == LUA_TIFUNCTION || t == LUA_TCFUNCTION)
            return LUA_TFUNCTION;
        return t;
    }
}

extern const char str_function_expected[];   // "function expected"

// src: PC_PDB_2019 0x141a42890
int hkbInternal_hks_table_sort(hkbInternal::lua_State* s)   // sort
{
    using namespace hkbInternal;
    hksL_checktable(s, 1);
    size_t n = hksi_lua_objlen(s, 1);
    if (n <= 1)   // only one element?
        return 0;
    hksi_lua_settop(s, 2);   // make sure there is two arguments
    const HksObject* f = s->m_base + 1;
    if (!(f < s->m_top && (f->t & 0xf) == LUA_TNIL))   // is there a 2nd argument?
        luaL_argcheck(s, hksi_lua_type(s, 2) == LUA_TFUNCTION, 2, str_function_expected);
    hks::quicksort(s, 1, (int)n, hksi_lua_isnil(s, 2));
    return 0;
}
}   // namespace ns_hkbInternal_hks_table_sort

// @f4 0x141a429b0  Havok/script/vm/virtualmachine/vm-aux.cpp:44
namespace ns_hkbInternal_hksi_bufferToStack {
struct lua_State;
struct HksObject;

extern "C" uint64_t hkbInternal_hks_obj_objlen(lua_State* state, const HksObject* obj);
extern "C" uint64_t hkbInternal_hksi_lua_objlen(lua_State* state, int index);
extern "C" void hkbInternal_hksi_lua_concat(lua_State* state, int count);
extern "C" void hkbInternal_hksi_lua_pushlstring(lua_State* state, const char* str, uint64_t len);

namespace hkbInternal
{
struct HksBuffer
{
    char* m0;
    int m8;
    uint8_t pad0c[4];
    lua_State* m10;
    char m18[1];
};

// src: PC_PDB_2019 0x141a429b0
void hksi_bufferToStack(HksBuffer* buffer)
{
    if (buffer->m8 > 1)
    {
        lua_State* state = buffer->m10;
        int index = 1;
        uint64_t total = 0;
        uint64_t top = (uint64_t)*(uint64_t*)((uint8_t*)state + 0x48) - 0x10;
        if (top < *(uint64_t*)((uint8_t*)state + 0x50))
            total = 0;
        else
            total = hkbInternal_hks_obj_objlen(state, (const HksObject*)top);
        int stackIndex = -2;
        while (true)
        {
            uint64_t partLen = hkbInternal_hksi_lua_objlen(state, stackIndex);
            int remaining = buffer->m8 - index + 1;
            if (remaining >= 10 || total > partLen)
            {
                total += partLen;
                ++index;
                --stackIndex;
                if (index >= buffer->m8)
                    break;
            }
            else
                break;
        }
        hkbInternal_hksi_lua_concat(state, index);
        buffer->m8 += 1 - index;
    }
    char* start = buffer->m0;
    uint64_t len = (uint64_t)start - (uint64_t)buffer - 0x18;
    hkbInternal_hksi_lua_pushlstring(buffer->m10, buffer->m18, len);
    ++buffer->m8;
    buffer->m0 = buffer->m18;
}
}
}   // namespace ns_hkbInternal_hksi_bufferToStack

// @f4 0x141a42a90  Havok/script/vm/virtualmachine/vm-aux.cpp:605
struct Stream;

int hkbInternal_hksf_fgetc(Stream*);
void hkbInternal_hksf_fseek(Stream*, int, int);

int hkbInternal_getSourceOffset(Stream* stream)
{
    int ch = hkbInternal_hksf_fgetc(stream);
    if (ch != 0x23)
    {
        hkbInternal_hksf_fseek(stream, 0, 0);
        return 0;
    }

    int count = 1;
    do
    {
        if (ch == -1)
            break;
        ++count;
        ch = (int8_t)hkbInternal_hksf_fgetc(stream);
    } while (ch != 0x0a);

    return count;
}

// @f4 0x141a42af0  Havok/script/vm/virtualmachine/vm-aux.cpp:626
namespace ns_hkbInternal_return_file_error {
namespace hkbInternal {

struct lua_State;

const char* lua_pushfstring(lua_State* L, const char* fmt, ...);

// src: PC_PDB_2019 0x141a42af0
int return_file_error(lua_State* s, const char* filename)
{
    char errormessage[80];
    strerror_s(errormessage, sizeof(errormessage), errno);
    lua_pushfstring(s, "cannot open %s: %s", filename, errormessage);
    return -5;
}

}
}   // namespace ns_hkbInternal_return_file_error

// @f4 0x141a42b50  Havok/script/vm/virtualmachine/vm-aux.cpp:646
namespace ns_hkbInternal_cleanFileName {
namespace hkbInternal { void cleanFileName(const char* instr, char* outstr); }

// src: PC_PDB_2019 0x141a42b50
void hkbInternal::cleanFileName(const char* instr, char* outstr)
{
    int count = 0;
    unsigned dots = 0;
    while (*instr)
    {
        if (++count == 0x103)
            break;
        char c = *instr;
        if (c == '.')
        {
            dots++;
        }
        else if (dots == 1 && (c == '/' || c == '\\'))
        {
            dots = 0;
        }
        else
        {
            if (dots)
            {
                for (unsigned i = 0; i < dots; i++)
                    *outstr++ = '.';
                dots = 0;
            }
            *outstr++ = *instr;
        }
        instr++;
    }
    *outstr = 0;
}
}   // namespace ns_hkbInternal_cleanFileName

// @f4 0x141a42bf0  Havok/script/vm/virtualmachine/vm-aux.cpp:694
namespace ns_hkbInternal_fileReader {
struct HksFile;

int hkbInternal_hksf_feof(HksFile* file);
size_t hkbInternal_hksf_fread(void* data, size_t elementSize, size_t count, HksFile* file);

struct HksFileReaderData
{
    uint32_t state;
    uint8_t pad04[4];
    HksFile* file;
    uint8_t buffer[0x800];
};

// src: PC_PDB_2019 0x141a42bf0
char* fileReader(HksFile* s, HksFileReaderData* data, size_t* size)
{
    if (data->state != 0)
    {
        uint8_t* text = (uint8_t*)data + 0x10;
        data->state = 0;
        text[0] = 0x0a;
        *(uint8_t*)((uint8_t*)data + 0x11) = 0;
        *size = 1;
        return (char*)text;
    }

    if (hkbInternal_hksf_feof(data->file) != 0)
        return 0;

    HksFile* file = data->file;
    uint8_t* buffer = (uint8_t*)data + 0x10;
    size_t result = hkbInternal_hksf_fread(buffer, 1, 0x800, file);
    *size = result;
    return result != 0 ? (char*)buffer : 0;
}
}   // namespace ns_hkbInternal_fileReader

// @f4 0x141a42c90  Havok/script/vm/virtualmachine/vm-aux.cpp:767
namespace ns_hkbInternal_bufferReader {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};


void* hkbInternal_bufferReader(void* s, Object* data, Object2* size)
{
    if (data->m8 == 0)
    {
        return 0;
    }
    size->m0 = data->m8;
    void* value = data->m0;
    data->m8 = 0;
    return value;
}
}   // namespace ns_hkbInternal_bufferReader

// @f4 0x141a42cb0  Havok/script/vm/virtualmachine/vm-aux.cpp:1133
namespace ns_hkbInternal_getluaL_RegSize {
int hkbInternal_getluaL_RegSize(int64_t *l)
{
  int64_t value1;
  int index;

  index = 0;
  value1 = *l;
  while (value1 != 0) {
    l = l + 2;
    index = index + 1;
    value1 = *l;
  }
  return index;
}
}   // namespace ns_hkbInternal_getluaL_RegSize

// @f4 0x141a42ce0  Havok/script/vm/virtualmachine/vm-aux.cpp:1143
namespace ns_hkbInternal_hksI_openlib {
namespace hkbInternal {
union HksValue { void *pointer; float number; };
struct HksObject { unsigned t; HksValue v; };
struct lua_State {
    char callState[72];
    struct ApiStack { HksObject *top, *base; } m_apistack;
    void removeSecond() {
        HksObject *top = m_apistack.top;
        for (int i = -2; i < 0; ++i)
            top[i] = top[i + 1];
        m_apistack.top = top - 1;
    }
};
typedef int (*lua_CFunction)(lua_State*);
struct luaL_Reg { const char *name; lua_CFunction func; };
const char* luaL_findtable(lua_State*, int, const char*, int);
void hksi_lua_pushlstring(lua_State*, const char*, size_t);
HksObject hks_obj_getfield(lua_State*, HksObject, HksObject);
int luaL_error(lua_State*, const char*, ...);
void hksi_lua_setfield(lua_State*, int, const char*);
void hksi_lua_insert(lua_State*, int);
void hksi_lua_pushvalue(lua_State*, int);
int hkss_stringPrint(char*, size_t, const char*, ...);
void hks_pushcclosure(lua_State*, lua_CFunction, int, const char*, int, int);
}
using namespace hkbInternal;
extern int hkbInternal_getluaL_RegSize(const luaL_Reg* functions);
void hkbInternal_hksI_openlib(lua_State *s, const char *libname, const luaL_Reg *l, int nup, int isHksFunc) {
    lua_State::ApiStack &stack = s->m_apistack;
    if (libname) {
        luaL_findtable(s, -10000, "_LOADED", 1);
        HksObject table = stack.top[-1];
        hksi_lua_pushlstring(s, libname, strlen(libname));
        HksObject field = hks_obj_getfield(s, table, stack.top[-1]);
        HksObject *out = stack.top;
        stack.top = out - 1;
        out--;
        *out++ = field;
        stack.top = out;
        HksObject *top = stack.top - 1;
        if (top < stack.base || ((top->t & 15) != 5 && (top->t & 15) != 12)) {
            --stack.top;
            if (luaL_findtable(s, -10002, libname, hkbInternal_getluaL_RegSize(l)))
                luaL_error(s, "name conflict for module '%s'", libname);
            HksObject *dest = stack.top;
            *dest = dest[-1];
            stack.top = dest + 1;
            hksi_lua_setfield(s, -3, libname);
        }
        s->removeSecond();
        hksi_lua_insert(s, -(nup + 1));
    }
    const char *name;
    for (; (name = l->name) != 0; ++l) {
        for (int i = 0; i < nup; ++i)
            hksi_lua_pushvalue(s, -nup);
        char nameWithLib[512];
        if (libname) {
            hkss_stringPrint(nameWithLib, sizeof(nameWithLib), "%s.%s", libname, l->name);
            name = nameWithLib;
        }
        hks_pushcclosure(s, l->func, nup, name, isHksFunc, 0);
        hksi_lua_setfield(s, -(nup + 2), l->name);
    }
    stack.top -= nup;
}
}   // namespace ns_hkbInternal_hksI_openlib

// @f4 0x141a42f50  Havok/script/vm/virtualmachine/vm-core.cpp:117
// Same code as 0x141b15ec0 (matched). Original name unknown.

void hkbInternal_hksDefaultLogger(void* context, const char* format, ...)
{
}

// @f4 0x141a42f70  Havok/script/vm/virtualmachine/vm-core.cpp:172
namespace ns_hkbInternal_init_state_common {
struct lua_State;

struct lua_State
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void hkbInternal_hks_CallStack_init(void*, void*, void*);
void hkbInternal_hks_CallStack_initApiStack(void*, void*, void*);

void hkbInternal_init_state_common(void* callingState, lua_State* newState)
{
    hkbInternal_hks_CallStack_initApiStack(&newState->m18, callingState, newState);
    hkbInternal_hks_CallStack_init(&newState->m18, callingState, newState);
}
}   // namespace ns_hkbInternal_init_state_common

// @f4 0x141a42fc0  Havok/script/vm/virtualmachine/vm-core.cpp:178
namespace ns_hkbInternal_hksDefaultPanic {
namespace hkbInternal
{
struct lua_State;

struct HksObject
{
    unsigned int t;
    void* v;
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
    int linedefined;
    int lastlinedefined;
    void* reserved;
    char short_src[512];
    void* reserved2[2];
};

typedef void (*PrintFunction)(lua_State* s, const char* format, ...);

struct global_State
{
    char reserved0[0x200];
    lua_State* mainThread;
    char reserved1[0x390];
    PrintFunction debugPrint;
};

struct lua_State
{
    void* header[2];
    global_State* globalState;
    void* reserved[6];
    HksObject* top;
    HksObject* base;
};

const char* hks_obj_tolstring(lua_State* s, HksObject* o, unsigned __int64* len);
const char* hks_getname(lua_State* s);
const char* lua_getlocal(lua_State* s, lua_Debug* ar, int n);
void hksL_tostring(lua_State* s, int index);

int hksDefaultPanic(lua_State* s);
}

using namespace hkbInternal;

int hkbInternal_lua_getstack(lua_State* s, int level, lua_Debug* ar);
int hkbInternal_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);

extern const char str_Havok_Script_Panic_Main_State_s_State_na[];
extern const char str_Unprotected_error_s[];
extern const char str_Full_Traceback[];
extern const char str_Function_s_s_Line_d[];
extern const char str_Local_2d_s_s[];

namespace
{
inline const char* ToString(lua_State* s, int index)
{
    HksObject* o = s->top + index;
    if (o < s->base)
        return 0;
    return hks_obj_tolstring(s, o, 0);
}
}

// src: PC_PDB_2019 0x141a42fc0
int hkbInternal::hksDefaultPanic(lua_State* s)
{
    const char* message = ToString(s, -1);
    PrintFunction print = s->globalState->debugPrint;
    lua_State* mainThread = s->globalState->mainThread;
    print(s, str_Havok_Script_Panic_Main_State_s_State_na, hks_getname(mainThread), hks_getname(mainThread));
    print(s, str_Unprotected_error_s, message);
    print(s, str_Full_Traceback);

    lua_Debug record;
    for (int level = 1; hkbInternal_lua_getstack(s, level, &record); ++level)
    {
        if (!record.name)
            record.name = "?";
        hkbInternal_lua_getinfo(s, "Snlu", &record);
        print(s, str_Function_s_s_Line_d, record.name, record.short_src, record.currentline);

        int index = 1;
        const char* localName = lua_getlocal(s, &record, index);
        while (localName)
        {
            hksL_tostring(s, -1);
            print(s, str_Local_2d_s_s, index, localName, ToString(s, -1));
            --s->top;
            ++index;
            localName = lua_getlocal(s, &record, index);
        }
    }

    __debugbreak();
    return 0;
}
}   // namespace ns_hkbInternal_hksDefaultPanic

// @f4 0x141a43180  Havok/script/vm/virtualmachine/vm-core.cpp:317
// Same code as 0x1428ca780 (matched). Original name unknown.

int hkbInternal_hks_identity_map(int handle, int value)
{
    (void)handle;
    return value;
}

// @f4 0x141a43190  Havok/script/vm/virtualmachine/vm-core.cpp:401
// Same code as 0x142302720 (matched). Original name unknown.
int hkbInternal_gcDisabledPolicy(void* self) { return 1; }

// @f4 0x141a431e0  Havok/script/vm/virtualmachine/vm-core.cpp:1256
namespace ns_hkbInternal_stackObjectToString {
// src: PC_PDB_2019 0x141a431e0
namespace hkbInternal {
struct lua_State;
namespace hks {
class InternString;
// Jenkins lookup3 (big-endian byte order) over at most the first 31 characters
__forceinline unsigned int stringHash(char const* str, unsigned __int64 length)
{
    unsigned __int64 n = length < 31 ? length : 31;
    unsigned int a, b, c;
    a = b = c = (unsigned int)length + 0x6b6f7265u;
    if (n > 12) {
        a += *(const unsigned int*)(str);
        b += *(const unsigned int*)(str + 4);
        c += *(const unsigned int*)(str + 8);
        a -= c; a ^= _rotl(c, 4);  c += b;
        b -= a; b ^= _rotl(a, 6);  a += c;
        c -= b; c ^= _rotl(b, 8);  b += a;
        a -= c; a ^= _rotl(c, 16); c += b;
        b -= a; b ^= _rotr(a, 13); a += c;
        c -= b; c ^= _rotl(b, 4);  b += a;
        n -= 12; str += 12;
    }
    if (n > 12) {
        a += *(const unsigned int*)(str);
        b += *(const unsigned int*)(str + 4);
        c += *(const unsigned int*)(str + 8);
        a -= c; a ^= _rotl(c, 4);  c += b;
        b -= a; b ^= _rotl(a, 6);  a += c;
        c -= b; c ^= _rotl(b, 8);  b += a;
        a -= c; a ^= _rotl(c, 16); c += b;
        b -= a; b ^= _rotr(a, 13); a += c;
        c -= b; c ^= _rotl(b, 4);  b += a;
        n -= 12; str += 12;
    }
    switch (n) {
    case 12: c += *(const unsigned int*)(str + 8); b += *(const unsigned int*)(str + 4); a += *(const unsigned int*)(str); break;
    case 11: c += (unsigned int)(unsigned char)str[10] << 8;
    case 10: c += (unsigned int)(unsigned char)str[9] << 16;
    case 9:  c += (unsigned int)(unsigned char)str[8] << 24;
    case 8:  b += *(const unsigned int*)(str + 4); a += *(const unsigned int*)(str); break;
    case 7:  b += (unsigned int)(unsigned char)str[6] << 8;
    case 6:  b += (unsigned int)(unsigned char)str[5] << 16;
    case 5:  b += (unsigned int)(unsigned char)str[4] << 24;
    case 4:  a += *(const unsigned int*)(str); break;
    case 3:  a += (unsigned int)(unsigned char)str[2] << 8;
    case 2:  a += (unsigned int)(unsigned char)str[1] << 16;
    case 1:  a += (unsigned int)(unsigned char)str[0] << 24; break;
    case 0:  return c;
    }
    c ^= b; c -= _rotl(b, 14);
    a ^= c; a -= _rotl(c, 11);
    b ^= a; b -= _rotr(a, 7);
    c ^= b; c -= _rotl(b, 16);
    a ^= c; a -= _rotl(c, 4);
    b ^= a; b -= _rotl(a, 14);
    c ^= b; c -= _rotr(b, 8);
    return c;
}

class StringTable {
public:
    InternString* internHashed(lua_State* s, char const* str, unsigned __int64 length, unsigned int hash);
    __forceinline InternString* intern(lua_State* s, char const* str, unsigned __int64 length)
    {
        return internHashed(s, str, length, stringHash(str, length));
    }
};
}
struct HksGlobal {
    char m_unknown000[0x1a8];
    hks::StringTable m_stringTable;  // 0x1a8
};
struct lua_State {
    void* m_unknown00;
    void* m_unknown08;
    HksGlobal* m_global;  // 0x10
};
struct HksObject {
    unsigned int t;  // low 4 bits: type tag
    union {
        float number;
        hks::InternString* str;
    } v;
};
int hkss_stringPrint(char* buffer, unsigned __int64 size, char const* format, ...);


hks::InternString* stackObjectToString(lua_State* s, HksObject* src)
{
    if ((src->t & 0xf) == 3) {
        char buff[0x100];
        unsigned __int64 length = hkss_stringPrint(buff, sizeof(buff), "%0.8g", (double)src->v.number);
        hks::StringTable& table = s->m_global->m_stringTable;
        src->v.str = table.intern(s, buff, length);
        src->t = 4;
    }
    return (src->t & 0xf) == 4 ? src->v.str : 0;
}
}
}   // namespace ns_hkbInternal_stackObjectToString

// @f4 0x141a434d0  Havok/script/vm/virtualmachine/vm-core.cpp:1282
namespace ns_hkbInternal_concatenateStrings {
// src: PC_PDB_2019 (Havok Script internals). Stand-in types: only the members this function touches.
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString
        {
        public:
            void* m_next;                         // 00
            unsigned __int64 m_lengthbits;        // 08
            unsigned int m_hash;                  // 10
            char m_data[1];                       // 14

            unsigned __int64 getLength() const { return m_lengthbits & 0x3FFFFFFFFFFFFFFFull; }
            static InternString* getStringMemory(lua_State* s, unsigned __int64 length);
        };

        enum AllocTypes
        {
            HKS_ALLOC_STRING = 0x1c
        };

        class MemoryManager
        {
        public:
            void release(void* p, unsigned __int64 size, AllocTypes type);
        };

        class StringTable
        {
        public:
            InternString* intern_inplace(lua_State* s, InternString* str, unsigned __int64 length);
        };
    }

    struct HksObject
    {
        unsigned int t;                           // 00
        union
        {
            void* ptr;
            hks::InternString* str;
        } v;                                      // 08
    };

    struct HksGlobal
    {
        hks::MemoryManager m_memoryManager;       // 000
        char m_pad1[0x1a8 - 1];
        hks::StringTable m_stringTable;           // 1a8
    };

    struct ApiStack
    {
        HksObject* top;                           // 00
        HksObject* base;                          // 08
    };

    struct lua_State
    {
        void* m_header[2];                        // 00
        HksGlobal* m_global;                      // 10
        char m_pad18[0x48 - 0x18];
        ApiStack m_apistack;                      // 48
    };


}

hkbInternal::hks::InternString* hkbInternal_stackObjectToString(hkbInternal::lua_State* s, hkbInternal::HksObject* obj);

namespace hkbInternal
{
    inline HksObject* index2adr(lua_State* s, int idx)
    {
        if (idx > 0)
            return s->m_apistack.base + idx - 1;
        return s->m_apistack.top + idx;
    }

    // src: PC_PDB_2019 0x141a434d0
    int concatenateStrings(lua_State* s, int maxItems)
    {
        int i = 1;
        unsigned __int64 totalLength = 0;
        for (; i <= maxItems; ++i)
        {
            hks::InternString* str = hkbInternal_stackObjectToString(s, index2adr(s, -i));
            if (!str)
                break;
            totalLength += str->getLength();
        }
        int numItems = i - 1;
        HksObject* first = s->m_apistack.top - numItems;
        hks::InternString* result = hks::InternString::getStringMemory(s, totalLength);
        char* dest = result->m_data;
        for (HksObject* o = first; o < s->m_apistack.top; ++o)
        {
            hks::InternString* str = o->v.str;
            unsigned __int64 len = str->getLength();
            memcpy(dest, str->m_data, len);
            dest += len;
        }
        *dest = 0;
        hks::InternString* interned = s->m_global->m_stringTable.intern_inplace(s, result, totalLength);
        if (result != interned)
        {
            s->m_global->m_memoryManager.release(result, result->getLength() + 0x1b, hks::HKS_ALLOC_STRING);
            result = interned;
        }
        s->m_apistack.top = first + 1;
        first->v.str = result;
        first->t = 4;
        return numItems;
    }
}
}   // namespace ns_hkbInternal_concatenateStrings

// @f4 0x141a43650  Havok/behavior/script/hkbscriptinit.cxx:12
namespace ns_hkLuaMemoryCallback {
struct Object;
struct hkMemoryAllocator;

struct Object
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void* blockAlloc(int);
    virtual void* blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void* hkString_memCpy(void*, void*, int);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void* hkLuaMemoryCallback(void* userData, void* oldMemory, void* oldSize, void* newSize)
{
    if (oldSize == 0)
    {
        void* value4 = oldSize;
        if (newSize != 0)
        {
            Object* result = TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* result2 = result->m58->blockAlloc((int)(__int64)newSize);
            if (oldMemory != 0)
            {
                hkString_memCpy(result2, oldMemory, 0);
            }
            value4 = result2;
        }
        return value4;
    }
    if (oldMemory != 0)
    {
        Object* result4 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result4->m58->blockFree(oldMemory, (int)(__int64)oldSize);
    }
    return 0;
}
}   // namespace ns_hkLuaMemoryCallback

// @f4 0x141a43820  Havok/script/vm/virtualmachine/compiler/BytecodeWriter.cpp:66
extern void hkbInternal_hks_endianSwap(uint64_t, uint64_t);

uint32_t hkbInternal_hks_endianSwap_hkbInternal_hksInstruction(uint32_t x)
{

  hkbInternal_hks_endianSwap((uint64_t)(&x), (uint64_t)(4));
  return x;
}

// @f4 0x141a43910  Havok/script/vm/luaplus/luafunction.h:99
namespace ns_hkbInternal_LuaPlus_LuaFunction_void_operator_call_int_hkbScriptInternal {
namespace hkbInternal
{
    enum HksObjectType
    {
        HKS_TNIL = 0,
        HKS_TNUMBER = 3
    };

    // src: PC_PDB_2019 HksObject and HksObjectType, with the stack value layout.
    union HksValue
    {
        void* pointer;
        float number;
    };

    struct HksObject
    {
        HksObjectType type;
        HksValue value;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            ChunkHeader* next;
        };

        struct HksGlobal;
        struct ActivationRecord;
        struct hksInstruction;

        // src: reasoned from the call stack and API stack roles.
        struct CallStack
        {
            ActivationRecord* records;
            ActivationRecord* lastRecord;
            ActivationRecord* current;
            const hksInstruction* currentLuaPC;
            const hksInstruction* hookReturnAddress;
            int hookLevel;
        };

        struct ApiStack
        {
            HksObject* bottom;
            HksObject* top;
            HksObject* base;
        };
    }

    // src: PC_PDB_2019 lua_State, with the prefix through the API stack.
    struct lua_State
    {
        hks::ChunkHeader header;
        hks::HksGlobal* global;
        hks::CallStack callStack;
        hks::ApiStack apiStack;
    };

    // src: PC_PDB_2019 0x141a033d0
    int lua_pcall(lua_State* state, int arguments, int results, int errorHandler) throw(); // Q14: This API reports script errors through its status code.

    namespace LuaPlus
    {
        // src: reasoned from the state pointer used by LuaObject.
        class LuaState : public lua_State
        {
        public:
            void PushInteger(int value)
            {
                HksObject* slot = apiStack.top;
                slot->type = HKS_TNUMBER;
                slot->value.number = static_cast<float>(value);
                apiStack.top = slot + 1;
            }
        };

        // src: LuaPlus scoped stack restoration.
        class LuaAutoBlock
        {
        public:
            explicit LuaAutoBlock(LuaState* state)
                : m_state(state),
                  m_startTop(static_cast<int>(state->apiStack.top - state->apiStack.base))
            {
            }

            ~LuaAutoBlock()
            {
                if (m_startTop >= 0)
                {
                    HksObject* top = m_state->apiStack.top;
                    HksObject* restoredTop = m_state->apiStack.base + m_startTop;
                    while (top < restoredTop)
                        (top++)->type = HKS_TNIL;
                    m_state->apiStack.top = restoredTop;
                }
                else
                {
                    m_state->apiStack.top += m_startTop + 1;
                }
            }

        private:
            LuaState* m_state;
            int m_startTop;
        };

        // src: PC_PDB_2019 0x141a16be0
        void ReportError(lua_State* state) throw(); // Q14: Script errors follow the Lua error path.

        // src: PC_PDB_2019 LuaObject layout.
        class LuaObject
        {
        public:
            ~LuaObject(); // src: PC_PDB_2019 0x141a15c50

            // src: LuaPlus stack push operation.
            void PushStack(LuaState* state) const
            {
                HksObject* slot = state->apiStack.top;
                *slot = m_object;
                state->apiStack.top = slot + 1;
            }

            void PushStack() const
            {
                PushStack(m_state);
            }

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };

        template <class Result>
        class LuaFunction;

        template <>
        class LuaFunction<void>
        {
        public:
            template <class First, class Second>
            void operator()(First first, Second second);

        private:
            LuaObject m_functionObj;
        };

        // src: PC_PDB_2019 0x141a43910
        template <>
        void LuaFunction<void>::operator()<LuaObject, int>(LuaObject object, int number)
        {
            LuaState* state = m_functionObj.m_state;
            LuaAutoBlock autoBlock(state);

            m_functionObj.PushStack();
            object.PushStack(state);
            state->PushInteger(number);

            if (lua_pcall(state, 2, 0, 0))
                ReportError(state);
        }
    }
}
}   // namespace ns_hkbInternal_LuaPlus_LuaFunction_void_operator_call_int_hkbScriptInternal

// @f4 0x141a43d80  Havok/script/vm/luaplus/LuaObject.cpp:215
namespace ns_hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_1 {
struct Vec4 {
    uint64_t x;
    uint64_t y;
    uint64_t z;
};

struct Allocator {
    uint8_t unk00[0x18];
    uint8_t unk18[0x30];
    uint8_t* cursor;
    uint8_t unk50[8];
    uint8_t* end;
};

struct Context {
    Allocator* allocator;
    Vec4 first;
    Vec4 second;
};

void hkbInternal_hks_CallStack_growApiStack(void* allocator, Allocator* state, uint32_t count);
void hkbInternal_hks_obj_rawget(Allocator* state, uint8_t* dest, uint8_t* src, uint8_t* src2);
void hkbInternal_LuaPlus_LuaObject_ctor_int(void* target, Allocator* state, int flags);

void* hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_1(Context* context, void* target, Vec4* key)
{
    Allocator* state = context->allocator;

    if ((uint8_t*)(state->cursor + 0x20) > state->end)
        hkbInternal_hks_CallStack_growApiStack((uint8_t*)state + 0x18, state, 2);

    uint8_t* cursor = state->cursor;
    *(uint64_t*)(cursor) = context->first.x;
    *(uint64_t*)(cursor + 8) = context->first.y;
    uint8_t* next = cursor + 0x10;
    state->cursor = next;
    *(uint64_t*)(next) = key->y;
    *(uint64_t*)(next + 8) = key->z;
    next += 0x10;
    state->cursor = next;

    uint8_t* src2 = next - 0x10;
    hkbInternal_hks_obj_rawget(state, next - 0x20, src2, src2);

    hkbInternal_LuaPlus_LuaObject_ctor_int(target, context->allocator, -1);

    state->cursor -= 0x20;
    return target;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_1

// @f4 0x141a43f10  Havok/script/vm/luaplus/LuaObject.cpp:215
namespace ns_hkbInternal_LuaPlus_LuaObject_GetByType_char_1 {
// hkbInternal::LuaPlus::LuaObject::GetByType<const char*, 1>(const char* key) const
// src: PC_PDB_2019 0x141a43f10 (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// Raw-gets this[key] and returns it as a new LuaObject.

namespace hkbInternal
{
    struct lua_State;

    // src: Havok Script (object type tags)
    enum HksObjectType
    {
        TNIL = 0
    };

    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    void hks_obj_rawget(lua_State* s, const HksObject* t, const HksObject* key, HksObject* result);
    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks
{
    // src: Havok Script (CallStack)
    class CallStack
    {
    public:
        void growApiStack(lua_State* s, int size);

        void* m_records;           // 00
        void* m_lastrecord;        // 08
        void* m_current;           // 10
        void* m_current_lua_pc;    // 18
        void* m_hook_return_addr;  // 20
        int m_hook_level;          // 28
    };

    // src: Havok Script (ApiStack)
    struct ApiStack
    {
        HksObject* top;            // 00
        HksObject* base;           // 08
        HksObject* alloc_top;      // 10
        HksObject* bottom;         // 18
    };
}

    // src: Havok Script (lua_State, reduced)
    struct lua_State
    {
        void* m_next;              // 00
        unsigned int m_flags;      // 08
        void* m_global;            // 10
        hks::CallStack m_callStack; // 18
        hks::ApiStack m_apistack;  // 48
    };

namespace LuaPlus
{
    class LuaState;

    class LuaObject
    {
    public:
        LuaObject(LuaState* state, int stackIndex);

        template <typename KeyT, int N>
        LuaObject GetByType(const KeyT key) const;

        LuaState* m_state;         // 00
        HksObject m_object;        // 08
        LuaObject* m_next;         // 18
        LuaObject* m_prev;         // 20
    };

    template <>
    LuaObject LuaObject::GetByType<const char*, 1>(const char* const key) const
    {
        lua_State* L = (lua_State*)m_state;
        if (L->m_apistack.top + 2 > L->m_apistack.alloc_top)
            L->m_callStack.growApiStack(L, 2);

        HksObject* top = L->m_apistack.top;
        *top = m_object;
        L->m_apistack.top = top + 1;

        if (key == 0)
        {
            HksObject* nil = L->m_apistack.top;
            nil->t = TNIL;
            L->m_apistack.top = nil + 1;
        }
        else
        {
            hksi_lua_pushlstring(L, key, strlen(key));
        }

        hks_obj_rawget(L, L->m_apistack.top - 2, L->m_apistack.top - 1, L->m_apistack.top - 1);
        LuaObject ret(m_state, -1);
        L->m_apistack.top -= 2;
        return ret;
    }
}
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_GetByType_char_1

// @f4 0x141a44300  Havok/script/vm/luaplus/LuaObject.cpp:246
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_int_hkbInternal_LPCD_LuaNil_0 {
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

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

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

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44300
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT val)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, val);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const int, const hkbInternal::LPCD::LuaNil&, 0>(int key, const hkbInternal::LPCD::LuaNil& value);
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_int_hkbInternal_LPCD_LuaNil_0

// @f4 0x141a443a0  Havok/script/vm/luaplus/LuaObject.cpp:246
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_int_hkbScriptInternal {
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

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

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

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a443a0
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT val)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, val);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const int, const hkbInternal::LuaPlus::LuaObject&, 0>(int key, const hkbInternal::LuaPlus::LuaObject& value);
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_int_hkbScriptInternal

// @f4 0x141a445e0  Havok/script/vm/luaplus/LuaObject.cpp:246
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_int_hkbScriptInternal_2 {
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

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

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

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a445e0
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(KeyT key, ValueT val)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, val);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const int, 0>(const hkbInternal::LuaPlus::LuaObject& key, int value);
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_int_hkbScriptInternal_2

// @f4 0x141a446a0  Havok/script/vm/luaplus/LuaObject.cpp:246
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_float {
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

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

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

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a446a0
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT val)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, val);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const float, 0>(const hkbInternal::LuaPlus::LuaObject& key, float value);
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_float

// @f4 0x141a44750  Havok/script/vm/luaplus/LuaObject.cpp:246
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_bool {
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

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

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

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44750
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT val)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, val);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const bool, 0>(const hkbInternal::LuaPlus::LuaObject& key, bool value);
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_bool

// @f4 0x141a44810  Havok/script/vm/luaplus/LuaObject.cpp:246
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_LPCD {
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

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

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

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44810
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(KeyT key, ValueT val)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, val);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const hkbInternal::LPCD::LuaNil&, 0>(const hkbInternal::LuaPlus::LuaObject& key, const hkbInternal::LPCD::LuaNil& value);
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_LPCD

// @f4 0x141a448b0  Havok/script/vm/luaplus/LuaObject.cpp:246
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbScriptInternal {
namespace hkbInternal {

struct HksObject
{
    uint64_t t;
    void* v;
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

    void push(const HksObject& o)
    {
        HksObject* p = top;
        p->t = o.t;
        p->v = o.v;
        top = p + 1;
    }
};

void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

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

// src: PC_PDB_2019 0x141a448b0
template <>
void LuaObject::SetByType<const LuaObject&, const LuaObject&, 0>(const LuaObject& key, const LuaObject& val)
{
    lua_State* s = m_state;
    if (s->top + 3 > s->limit)
        s->callStack.growApiStack(s, 3);
    s->push(m_object);
    s->push(key.m_object);
    s->push(val.m_object);
    hks_obj_settable(s, s->top - 3, s->top - 2, s->top - 1);
    s->top -= 3;
}

}
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbScriptInternal

// @f4 0x141a44970  Havok/script/vm/luaplus/LuaObject.cpp:246
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbScriptInternal_2 {
namespace hkbInternal
{
	struct lua_State;

	struct HksObject
	{
		unsigned int t;
		void* v;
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
	}

	struct lua_State
	{
		void* m_pad00[3];
		hks::CallStack m_callStack;
		hks::ApiStack m_apistack;
	};

	void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

	enum HksObjectType
	{
		TLIGHTUSERDATA = 2
	};

	namespace LuaPlus
	{
		class LuaObject
		{
		public:
			template <typename KeyT, typename ValueT, int N>
			void SetByType(KeyT key, ValueT val);

			lua_State* L;
			HksObject m_object;
		};

		inline void checkStack(lua_State* L, int n)
		{
			if (L->m_apistack.top + n > L->m_apistack.alloc_top)
			{
				L->m_callStack.growApiStack(L, n);
			}
		}

		inline void pushLightUserData(lua_State* L, void* p)
		{
			HksObject* const top = L->m_apistack.top;
			top->v = p;
			top->t = TLIGHTUSERDATA;
			L->m_apistack.top = top + 1;
		}

		inline void pushObject(lua_State* L, const HksObject& obj)
		{
			HksObject* const top = L->m_apistack.top;
			*top = obj;
			L->m_apistack.top = top + 1;
		}

		// src: PC_PDB_2019 0x141a44970
		template <>
		void LuaObject::SetByType<const LuaObject&, void*, 0>(const LuaObject& key, void* const val)
		{
			lua_State* const s = L;
			checkStack(s, 3);
			pushObject(s, m_object);
			pushObject(s, key.m_object);
			pushLightUserData(s, val);
			hks_obj_settable(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
			s->m_apistack.top -= 3;
		}
	}
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbScriptInternal_2

// @f4 0x141a44a20  Havok/script/vm/luaplus/LuaObject.cpp:246
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_char_hkbScriptInternal {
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

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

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

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44a20
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(KeyT key, ValueT val)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, val);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const char*, 0>(const hkbInternal::LuaPlus::LuaObject& key, const char* value);
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_char_hkbScriptInternal

// @f4 0x141a44d90  Havok/script/vm/luaplus/LuaObject.cpp:246
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_char_hkbInternal_LPCD_LuaNil_0 {
// src: PC_PDB_2019 0x141a44d90 (hkbInternal::LuaPlus::LuaObject::SetByType<const char*, const LPCD::LuaNil&>,
// Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// table[key] = nil: pushes the table, the key and nil on the API stack, stores, then pops the table.

namespace hkbInternal
{
    struct lua_State;

    // src: Havok Script (tagged value: type tag, then the value)
    struct HksObject
    {
        unsigned int t;     // 00
        void* v;            // 08
    };

    enum
    {
        TNIL = 0
    };

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
    void hks_obj_settable(lua_State* s, const HksObject* t, const HksObject* key, const HksObject* val);

namespace hks
{
    // src: Havok Script (CallStack, reduced)
    class CallStack
    {
    public:
        void growApiStack(lua_State* s, int size);

        void* m_records;            // 00
        void* m_lastrecord;         // 08
        void* m_current;            // 10
        void* m_current_lua_pc;     // 18
        void* m_hook_return_addr;   // 20
        int m_hook_level;           // 28
    };

    // src: Havok Script (ApiStack)
    struct ApiStack
    {
        HksObject* top;         // 00
        HksObject* base;        // 08
        HksObject* alloc_top;   // 10
        HksObject* bottom;      // 18
    };
}

    // src: Havok Script (lua_State, reduced)
    struct lua_State
    {
        void* m_header[2];              // 00
        void* m_global;                 // 10
        hks::CallStack m_callStack;     // 18
        hks::ApiStack m_apistack;       // 48
    };

    inline void lua_checkstack(lua_State* s, int n)
    {
        if (s->m_apistack.top + n > s->m_apistack.alloc_top)
            s->m_callStack.growApiStack(s, n);
    }

    inline void lua_pushnil(lua_State* s)
    {
        HksObject* top = s->m_apistack.top;
        top->t = TNIL;
        s->m_apistack.top = top + 1;
    }

    inline void lua_pushstring(lua_State* s, const char* str)
    {
        if (str == 0)
            lua_pushnil(s);
        else
            hksi_lua_pushlstring(s, str, strlen(str));
    }

    inline void lua_settable(lua_State* s, int /*index: -3*/)
    {
        HksObject* top = s->m_apistack.top;
        hks_obj_settable(s, top - 3, top - 2, top - 1);
        s->m_apistack.top -= 2;
    }

    inline void lua_pop(lua_State* s, int n)
    {
        s->m_apistack.top -= n;
    }

namespace LPCD
{
    // src: PC_PDB_2019 (hkbInternal::LPCD::LuaNil)
    struct LuaNil
    {
    };

    inline void Push(lua_State* L, const char* value) { lua_pushstring(L, value); }
    inline void Push(lua_State* L, const LuaNil&) { lua_pushnil(L); }
}

namespace LuaPlus
{
    class LuaState;

    inline lua_State* LuaState_to_lua_State(LuaState* state) { return (lua_State*)state; }

    // src: PC_PDB_2019 (hkbInternal::LuaPlus::LuaObject)
    class LuaObject
    {
    private:
        template <typename KeyT, typename ValueT, int N>
        void SetByType(const KeyT key, ValueT val);

        LuaState* m_state;      // 00
        HksObject m_object;     // 08
        LuaObject* m_next;      // 18
        LuaObject* m_prev;      // 20
    };

    template <>
    void LuaObject::SetByType<const char*, const LPCD::LuaNil&, 0>(const char* const key, const LPCD::LuaNil& val)
    {
        lua_State* L = LuaState_to_lua_State(m_state);
        lua_checkstack(L, 3);
        HksObject* top = L->m_apistack.top;
        *top = m_object;
        L->m_apistack.top = top + 1;
        LPCD::Push(L, key);
        LPCD::Push(L, val);
        lua_settable(L, -3);
        lua_pop(L, 1);
    }
}
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_char_hkbInternal_LPCD_LuaNil_0

// @f4 0x141a44e50  Havok/script/vm/luaplus/LuaObject.cpp:246
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_char_hkbScriptInternal_2 {
namespace hkbInternal {

struct lua_State;

struct HksObject {
    int              m_type;
    char             m_padding[4];
    unsigned __int64 m_value;
};

namespace hks {

struct ApiStack {
    HksObject* m_top;
    void*      m_padding;
    HksObject* m_last;
};

struct CallStack {
    char m_data[48];
    void growApiStack(lua_State* state, int count);
};

} // namespace hks

struct lua_State {
    char           m_chunk[0x18];
    hks::CallStack m_callStack;
    hks::ApiStack  m_apiStack;
    char           m_rest[0xE8];
};

void hksi_lua_pushlstring(lua_State* state, char const* str, size_t len);
void hks_obj_settable(lua_State* state, HksObject const* table, HksObject const* key, HksObject const* value);

namespace LuaPlus {

class LuaObject {
public:
    template <typename T, typename U, int N>
    void SetByType(T const key, U const& val);

    lua_State* m_state;
    HksObject  m_object;
};

// src: PC_PDB_2019 0x141a44e50
template <>
void LuaObject::SetByType<char const*, hkbInternal::LuaPlus::LuaObject const&, 0>(
    char const* const key, hkbInternal::LuaPlus::LuaObject const& val)
{
    lua_State* state = m_state;
    hks::ApiStack& stack = state->m_apiStack;
    if (stack.m_top + 3 > stack.m_last)
        state->m_callStack.growApiStack(state, 3);

    HksObject* table = stack.m_top;
    *table = m_object;
    HksObject* keyObject = table + 1;
    stack.m_top = keyObject;

    if (!key) {
        keyObject->m_type = 0;
        stack.m_top = keyObject + 1;
    } else {
        hksi_lua_pushlstring(state, key, strlen(key));
    }

    HksObject* top = stack.m_top;
    *top = val.m_object;
    stack.m_top = ++top;

    hks_obj_settable(state, top - 3, top - 2, top - 1);
    stack.m_top -= 3;
}

} // namespace LuaPlus
} // namespace hkbInternal
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_char_hkbScriptInternal_2

// @f4 0x141a45340  Havok/script/vm/virtualmachine/kernel/CallStack.inl:167
namespace ns_hkbInternal_hks_CallStack_functionCall_1 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct HksClosure;
struct HksGlobal;
}

// src: PC_PDB_2019 value type and reasoned closure member.
union HksValue
{
    hks::HksClosure* closure;
    uint64_t bits;
};

// src: PC_PDB_2019 0x141a45340
struct HksObject
{
    unsigned int t;
    HksValue v;
};

// src: PC_PDB_2019 0x141a45340
struct hksInstruction
{
    unsigned int code;
};

namespace ktl
{
template <class T>
void krotate(T* first, int count, int shift); // src: PC_PDB_2019 0x141a45a60
}

namespace hks
{
// src: Reasoned from the object header and closure metadata layout.
struct ChunkHeader
{
    ChunkHeader* next;
    uint64_t metadata;
};

// src: Lua vararg flags.
enum VarargFlags
{
    IsVararg = 2,
    NeedsArgTable = 4
};

// src: Reasoned from the nil values used to initialize missing arguments.
const unsigned int NilType = 0;

// src: PC_PDB_2019 type name and reasoned closure metadata layout.
#pragma pack(push, 1)
struct HksClosure
{
    ChunkHeader header;
    uint64_t closureData;
    uint64_t debugData;
    uint64_t codeData;
    uint64_t constantData;
    uint8_t upvalueCount;
    uint16_t frameSize;  // src: Reasoned from the number of stack slots reserved.
    uint8_t varargFlags; // src: Lua vararg flags.
    uint8_t numParams;   // src: Reasoned from the number of fixed arguments.
};
#pragma pack(pop)

// src: PC_PDB_2019 type name and reasoned API stack positions.
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* limit;
    HksObject* storage;
};

// src: PC_PDB_2019 0x141a45340
class CallStack
{
public:
    template <int adjustArguments>
    HksObject* functionCall(lua_State* s, int numExpectedReturns, HksObject* function,
                            HksObject* arg_end, const hksInstruction* retaddr);

    void growApiStack(lua_State* s, int extraSlots); // src: PC_PDB_2019 0x141a076a0

private:
    // src: PC_PDB_2019 type name and reasoned activation record fields.
    struct ActivationRecord
    {
        HksObject* callerBase;
        const hksInstruction* returnAddress;
        uint16_t tailCallDepth;
        uint16_t numVarargs;
        int numExpectedReturns;
    };

    void grow(lua_State* s); // src: PC_PDB_2019 0x141a07420
    void createArgTable(lua_State* s, HksClosure* closure, HksObject* argTable,
                        HksObject* function); // src: PC_PDB_2019 0x141a07540

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};
}

// src: PC_PDB_2019 0x141a45340
struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

namespace hks
{
// src: PC_PDB_2019 0x141a45340
template <>
HksObject* CallStack::functionCall<1>(lua_State* s, int numExpectedReturns, HksObject* function,
                                      HksObject* arg_end, const hksInstruction* retaddr)
{
    ActivationRecord* record = m_current + 1;
    if (record == m_lastrecord) {
        grow(s);
        record = m_current + 1;
    }
    m_current = record;
    record->callerBase = s->m_apistack.base; // Q14: Initialize the saved base before the return count.
    record->numExpectedReturns = numExpectedReturns;
    record->returnAddress = retaddr;
    record->tailCallDepth = 0;
    record->numVarargs = 0;

    HksClosure* closure = function->v.closure;
    ptrdiff_t numArgs = arg_end - function;
    int frameSize = closure->frameSize;
    int numParams = closure->numParams;
    HksObject* neededTop = arg_end + 1 + frameSize;
    if (neededTop > s->m_apistack.limit) {
        ptrdiff_t functionOffset = function - s->m_apistack.storage;
        ptrdiff_t endOffset = arg_end - s->m_apistack.storage;
        growApiStack(s, static_cast<int>(neededTop - s->m_apistack.top));
        function = s->m_apistack.storage + functionOffset;
        arg_end = s->m_apistack.storage + endOffset;
    }

    HksObject* base = function + 1;
    if (closure->varargFlags & IsVararg) {
        int extraArgs = static_cast<int>(arg_end - numParams - base);
        int numVarargs = extraArgs > 0 ? extraArgs : 0;
        if (numVarargs != 0) {
            m_current->numVarargs = static_cast<uint16_t>(numVarargs);
            ktl::krotate(function, static_cast<int>(numArgs), numVarargs);
            base += numVarargs;
        }

        if (closure->varargFlags & NeedsArgTable) {
            createArgTable(s, closure, base + numParams, function);
        } else {
            (base + numParams)->t = NilType;
        }
    }

    s->m_apistack.base = base;
    HksObject* fixedEnd = base + numParams;
    while (arg_end < fixedEnd) {
        arg_end->t = NilType;
        ++arg_end;
    }
    s->m_apistack.top = base + frameSize;
    return base;
}
}
}
}   // namespace ns_hkbInternal_hks_CallStack_functionCall_1

// @f4 0x141a455b0  Havok/script/vm/virtualmachine/memoryutils.cpp:101
namespace ns_hkbInternal_hks_getMemoryGeneric_hkbInternal_hks_getMemoryAllocator_1 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum AllocTypes
        {
        };

        enum GC_Call_Type
        {
            GC_CALL_TYPE_EMERGENCY = 2
        };

        class MemoryManager
        {
        public:
            void* allocate(size_t size, AllocTypes type);
            void* allocateNoHeader(size_t size, AllocTypes type);
            void* allocateNonSweptMemory(size_t size, AllocTypes type);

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

        class GarbageCollector
        {
        public:
            void checkStep(lua_State* s, size_t steps);
            int stepNonIncremental(lua_State* s, GC_Call_Type type);
        };

        struct HksGlobal
        {
            MemoryManager    m_memory;
            GarbageCollector m_collector;
        };

        int OutOfMemoryError(lua_State* s, size_t size);

        struct getMemoryAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocate(size, type); }
        };

        struct getMemoryNoHeaderAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNoHeader(size, type); }
        };

        struct getMemoryNoSweepAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNonSweptMemory(size, type); }
        };
    }

    struct lua_State
    {
        uint64_t        m_header[2];
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        // Allocates through ALLOCATOR, collecting garbage between up to three attempts;
        // with RAISE_ERROR it then reports out-of-memory and keeps trying, otherwise it returns null.
        // src: PC_PDB_2019 0x141a455b0
        template<class ALLOCATOR, bool RAISE_ERROR>
        void* getMemoryGeneric(lua_State* s, size_t size, AllocTypes type)
        {
            HksGlobal* g = s->m_global;
            if (size == 0)
            {
                return 0;
            }
            g->m_collector.checkStep(s, 1);
            int tries = 3;
            do
            {
                --tries;
                void* mem = ALLOCATOR::get(g->m_memory, size, type);
                if (mem)
                {
                    return mem;
                }
                if (tries == 0)
                {
                    if (!RAISE_ERROR)
                    {
                        return 0;
                    }
                    OutOfMemoryError(s, size);
                    tries = 3;
                }
                s->m_global->m_collector.stepNonIncremental(s, GC_CALL_TYPE_EMERGENCY);
            } while (tries != 0);
            return 0;
        }

        template void* getMemoryGeneric<getMemoryAllocator, true>(lua_State* s, size_t size, AllocTypes type);
    }
}
}   // namespace ns_hkbInternal_hks_getMemoryGeneric_hkbInternal_hks_getMemoryAllocator_1

// @f4 0x141a45660  Havok/script/vm/virtualmachine/memoryutils.cpp:101
namespace ns_hkbInternal_hks_getMemoryGeneric_getMemoryNoHeaderAllocator_1 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum AllocTypes
        {
        };

        enum GC_Call_Type
        {
            GC_CALL_TYPE_EMERGENCY = 2
        };

        class MemoryManager
        {
        public:
            void* allocate(size_t size, AllocTypes type);
            void* allocateNoHeader(size_t size, AllocTypes type);
            void* allocateNonSweptMemory(size_t size, AllocTypes type);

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

        class GarbageCollector
        {
        public:
            void checkStep(lua_State* s, size_t steps);
            int stepNonIncremental(lua_State* s, GC_Call_Type type);
        };

        struct HksGlobal
        {
            MemoryManager    m_memory;
            GarbageCollector m_collector;
        };

        int OutOfMemoryError(lua_State* s, size_t size);

        struct getMemoryAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocate(size, type); }
        };

        struct getMemoryNoHeaderAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNoHeader(size, type); }
        };

        struct getMemoryNoSweepAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNonSweptMemory(size, type); }
        };
    }

    struct lua_State
    {
        uint64_t        m_header[2];
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        // Allocates through ALLOCATOR, collecting garbage between up to three attempts;
        // with RAISE_ERROR it then reports out-of-memory and keeps trying, otherwise it returns null.
        // src: PC_PDB_2019 0x141a45660
        template<class ALLOCATOR, bool RAISE_ERROR>
        void* getMemoryGeneric(lua_State* s, size_t size, AllocTypes type)
        {
            HksGlobal* g = s->m_global;
            if (size == 0)
            {
                return 0;
            }
            g->m_collector.checkStep(s, 1);
            int tries = 3;
            do
            {
                --tries;
                void* mem = ALLOCATOR::get(g->m_memory, size, type);
                if (mem)
                {
                    return mem;
                }
                if (tries == 0)
                {
                    if (!RAISE_ERROR)
                    {
                        return 0;
                    }
                    OutOfMemoryError(s, size);
                    tries = 3;
                }
                s->m_global->m_collector.stepNonIncremental(s, GC_CALL_TYPE_EMERGENCY);
            } while (tries != 0);
            return 0;
        }

        template void* getMemoryGeneric<getMemoryNoHeaderAllocator, true>(lua_State* s, size_t size, AllocTypes type);
    }
}
}   // namespace ns_hkbInternal_hks_getMemoryGeneric_getMemoryNoHeaderAllocator_1

// @f4 0x141a45710  Havok/script/vm/virtualmachine/memoryutils.cpp:101
namespace ns_hkbInternal_hks_getMemoryGeneric_getMemoryNoHeaderAllocator_0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum AllocTypes
        {
        };

        enum GC_Call_Type
        {
            GC_CALL_TYPE_EMERGENCY = 2
        };

        class MemoryManager
        {
        public:
            void* allocate(size_t size, AllocTypes type);
            void* allocateNoHeader(size_t size, AllocTypes type);
            void* allocateNonSweptMemory(size_t size, AllocTypes type);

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

        class GarbageCollector
        {
        public:
            void checkStep(lua_State* s, size_t steps);
            int stepNonIncremental(lua_State* s, GC_Call_Type type);
        };

        struct HksGlobal
        {
            MemoryManager    m_memory;
            GarbageCollector m_collector;
        };

        int OutOfMemoryError(lua_State* s, size_t size);

        struct getMemoryAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocate(size, type); }
        };

        struct getMemoryNoHeaderAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNoHeader(size, type); }
        };

        struct getMemoryNoSweepAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNonSweptMemory(size, type); }
        };
    }

    struct lua_State
    {
        uint64_t        m_header[2];
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        // Allocates through ALLOCATOR, collecting garbage between up to three attempts;
        // with RAISE_ERROR it then reports out-of-memory and keeps trying, otherwise it returns null.
        // src: PC_PDB_2019 0x141a45710
        template<class ALLOCATOR, bool RAISE_ERROR>
        void* getMemoryGeneric(lua_State* s, size_t size, AllocTypes type)
        {
            HksGlobal* g = s->m_global;
            if (size == 0)
            {
                return 0;
            }
            g->m_collector.checkStep(s, 1);
            int tries = 3;
            do
            {
                --tries;
                void* mem = ALLOCATOR::get(g->m_memory, size, type);
                if (mem)
                {
                    return mem;
                }
                if (tries == 0)
                {
                    if (!RAISE_ERROR)
                    {
                        return 0;
                    }
                    OutOfMemoryError(s, size);
                    tries = 3;
                }
                s->m_global->m_collector.stepNonIncremental(s, GC_CALL_TYPE_EMERGENCY);
            } while (tries != 0);
            return 0;
        }

        template void* getMemoryGeneric<getMemoryNoHeaderAllocator, false>(lua_State* s, size_t size, AllocTypes type);
    }
}
}   // namespace ns_hkbInternal_hks_getMemoryGeneric_getMemoryNoHeaderAllocator_0

// @f4 0x141a457b0  Havok/script/vm/virtualmachine/memoryutils.cpp:101
namespace ns_hkbInternal_hks_getMemoryGeneric_getMemoryNoSweepAllocator {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum AllocTypes
        {
        };

        enum GC_Call_Type
        {
            GC_CALL_TYPE_EMERGENCY = 2
        };

        class MemoryManager
        {
        public:
            void* allocate(size_t size, AllocTypes type);
            void* allocateNoHeader(size_t size, AllocTypes type);
            void* allocateNonSweptMemory(size_t size, AllocTypes type);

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

        class GarbageCollector
        {
        public:
            void checkStep(lua_State* s, size_t steps);
            int stepNonIncremental(lua_State* s, GC_Call_Type type);
        };

        struct HksGlobal
        {
            MemoryManager    m_memory;
            GarbageCollector m_collector;
        };

        int OutOfMemoryError(lua_State* s, size_t size);

        struct getMemoryAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocate(size, type); }
        };

        struct getMemoryNoHeaderAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNoHeader(size, type); }
        };

        struct getMemoryNoSweepAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNonSweptMemory(size, type); }
        };
    }

    struct lua_State
    {
        uint64_t        m_header[2];
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        // Allocates through ALLOCATOR, collecting garbage between up to three attempts;
        // with RAISE_ERROR it then reports out-of-memory and keeps trying, otherwise it returns null.
        // src: PC_PDB_2019 0x141a457b0
        template<class ALLOCATOR, bool RAISE_ERROR>
        void* getMemoryGeneric(lua_State* s, size_t size, AllocTypes type)
        {
            HksGlobal* g = s->m_global;
            if (size == 0)
            {
                return 0;
            }
            g->m_collector.checkStep(s, 1);
            int tries = 3;
            do
            {
                --tries;
                void* mem = ALLOCATOR::get(g->m_memory, size, type);
                if (mem)
                {
                    return mem;
                }
                if (tries == 0)
                {
                    if (!RAISE_ERROR)
                    {
                        return 0;
                    }
                    OutOfMemoryError(s, size);
                    tries = 3;
                }
                s->m_global->m_collector.stepNonIncremental(s, GC_CALL_TYPE_EMERGENCY);
            } while (tries != 0);
            return 0;
        }

        template void* getMemoryGeneric<getMemoryNoSweepAllocator, true>(lua_State* s, size_t size, AllocTypes type);
    }
}
}   // namespace ns_hkbInternal_hks_getMemoryGeneric_getMemoryNoSweepAllocator

// @f4 0x141a45860  Havok/common/base/memory/router/hkMemoryRouter.h:413
namespace ns_hkMemHeapBlockFree_char {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMemHeapBlockFree_char(uint64_t t,uint32_t n)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(t), (uint64_t)(n));
  return;
}
}   // namespace ns_hkMemHeapBlockFree_char

// @f4 0x141a45930  Havok/script/vm/platform/hksutil.h:63
namespace ns_hkbInternal_ktl_hksSwap_hkbInternal_hks_CallStack {
struct Block
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

void hkbInternal_ktl_hksSwap_hkbInternal_hks_CallStack(Block* a, Block* b)
{
    Block temp = *a;
    *a = *b;
    *b = temp;
}
}   // namespace ns_hkbInternal_ktl_hksSwap_hkbInternal_hks_CallStack

// @f4 0x141a45a60  Havok/script/vm/platform/hksutil.h:83
namespace ns_hkbInternal_ktl_krotate_hkbInternal_HksObject {
// src: PC_PDB_2019 0x141a45a60

namespace hkbInternal {
typedef struct {
    unsigned long long raw;
} HksValue;
typedef struct {
    unsigned int t;
    unsigned int pad;
    HksValue v;
} HksObject;
namespace ktl {
template <class T>
static __forceinline void rev(T* b, int count)
{
    for (int i = 0; i < count / 2; ++i) {
        int j = count - 1 - i;
        T t = b[i];
        b[i] = b[j];
        b[j] = t;
    }
}

template <class T>
void krotate(T* array, int size, int amount)
{
    int first = size - amount;
    rev(array, first);
    rev(array + first, amount);
    rev(array, size);
}
template void krotate<HksObject>(HksObject*, int, int);
}
}
}   // namespace ns_hkbInternal_ktl_krotate_hkbInternal_HksObject

// @f4 0x141a45b80  Havok/script/vm/virtualmachine/kernel/interpreter.cpp:246
namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeAdd {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

struct HksString {
    uint64_t unk00;
    uint64_t lengthAndFlags;
    uint32_t unk10;
    char data[1];
};

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        float number;
        HksString* str;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_OP = 3
};

struct CallStack {
    uint8_t unk00[0x30];
    HksObject* top;
    uint64_t unk38;
    HksObject* limit;

    void growApiStack(lua_State* s, int needed);
};

int stringToNumber(const char* str, size_t len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod mm, const char* name, const hksInstruction* pc);

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x18];
    hks::CallStack callStack;
};

}  // namespace hkbInternal

extern "C" extern const char* hkbInternal_hks_OpcodeAdd_name;

static __forceinline bool toNumber(const hkbInternal::HksObject& obj, float& out) {
    uint32_t type = obj.t & 0xfU;
    if (type == 3U) {
        out = obj.v.number;
        return true;
    }
    if (type == 4U) {
        float tmp;
        if (hkbInternal::hks::stringToNumber(obj.v.str->data, obj.v.str->lengthAndFlags & 0x3fffffffffffffffULL, tmp)) {
            out = tmp;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x141a45b80
hkbInternal::HksObject operator_outofline(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject left,
    hkbInternal::HksObject right,
    const hkbInternal::hksInstruction* PC) {
    float fa;
    float fb;
    if (toNumber(left, fa) && toNumber(right, fb)) {
        hkbInternal::HksObject res;
        res.t = 3U;
        res.v.number = fb + fa;
        return res;
    }
    if (s->callStack.top + 3 > s->callStack.limit) {
        s->callStack.growApiStack(s, 3);
    }
    hkbInternal::hks::callBinaryHandler(s, &left, &right, hkbInternal::hks::MM_OP, hkbInternal_hks_OpcodeAdd_name, PC);
    hkbInternal::HksObject out = s->callStack.top[-1];
    s->callStack.top -= 1;
    return out;
}
}   // namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeAdd

// @f4 0x141a45cd0  Havok/script/vm/virtualmachine/kernel/interpreter.cpp:246
namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeDiv {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

struct HksString {
    uint64_t unk00;
    uint64_t lengthAndFlags;
    uint32_t unk10;
    char data[1];
};

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        float number;
        HksString* str;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_OP = 6
};

struct CallStack {
    uint8_t unk00[0x30];
    HksObject* top;
    uint64_t unk38;
    HksObject* limit;

    void growApiStack(lua_State* s, int needed);
};

int stringToNumber(const char* str, size_t len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod mm, const char* name, const hksInstruction* pc);

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x18];
    hks::CallStack callStack;
};

}  // namespace hkbInternal

extern "C" extern const char* hkbInternal_hks_OpcodeDiv_name;

static __forceinline bool toNumber(const hkbInternal::HksObject& obj, float& out) {
    uint32_t type = obj.t & 0xfU;
    if (type == 3U) {
        out = obj.v.number;
        return true;
    }
    if (type == 4U) {
        float tmp;
        if (hkbInternal::hks::stringToNumber(obj.v.str->data, obj.v.str->lengthAndFlags & 0x3fffffffffffffffULL, tmp)) {
            out = tmp;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x141a45cd0
hkbInternal::HksObject operator_outofline(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject left,
    hkbInternal::HksObject right,
    const hkbInternal::hksInstruction* PC) {
    float fa;
    float fb;
    if (toNumber(left, fa) && toNumber(right, fb)) {
        hkbInternal::HksObject res;
        res.t = 3U;
        res.v.number = fa / fb;
        return res;
    }
    if (s->callStack.top + 3 > s->callStack.limit) {
        s->callStack.growApiStack(s, 3);
    }
    hkbInternal::hks::callBinaryHandler(s, &left, &right, hkbInternal::hks::MM_OP, hkbInternal_hks_OpcodeDiv_name, PC);
    hkbInternal::HksObject out = s->callStack.top[-1];
    s->callStack.top -= 1;
    return out;
}
}   // namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeDiv

// @f4 0x141a45fb0  Havok/script/vm/virtualmachine/kernel/interpreter.cpp:246
namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeMul {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

struct HksString {
    uint64_t unk00;
    uint64_t lengthAndFlags;
    uint32_t unk10;
    char data[1];
};

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        float number;
        HksString* str;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_OP = 5
};

struct CallStack {
    uint8_t unk00[0x30];
    HksObject* top;
    uint64_t unk38;
    HksObject* limit;

    void growApiStack(lua_State* s, int needed);
};

int stringToNumber(const char* str, size_t len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod mm, const char* name, const hksInstruction* pc);

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x18];
    hks::CallStack callStack;
};

}  // namespace hkbInternal

extern "C" extern const char* hkbInternal_hks_OpcodeMul_name;

static __forceinline bool toNumber(const hkbInternal::HksObject& obj, float& out) {
    uint32_t type = obj.t & 0xfU;
    if (type == 3U) {
        out = obj.v.number;
        return true;
    }
    if (type == 4U) {
        float tmp;
        if (hkbInternal::hks::stringToNumber(obj.v.str->data, obj.v.str->lengthAndFlags & 0x3fffffffffffffffULL, tmp)) {
            out = tmp;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x141a45fb0
hkbInternal::HksObject operator_outofline(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject left,
    hkbInternal::HksObject right,
    const hkbInternal::hksInstruction* PC) {
    float fa;
    float fb;
    if (toNumber(left, fa) && toNumber(right, fb)) {
        hkbInternal::HksObject res;
        res.t = 3U;
        res.v.number = fb * fa;
        return res;
    }
    if (s->callStack.top + 3 > s->callStack.limit) {
        s->callStack.growApiStack(s, 3);
    }
    hkbInternal::hks::callBinaryHandler(s, &left, &right, hkbInternal::hks::MM_OP, hkbInternal_hks_OpcodeMul_name, PC);
    hkbInternal::HksObject out = s->callStack.top[-1];
    s->callStack.top -= 1;
    return out;
}
}   // namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeMul

// @f4 0x141a46100  Havok/script/vm/virtualmachine/kernel/interpreter.cpp:246
namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodePow {
// src: PC_PDB_2019 0x141a46100
namespace hkbInternal {

struct lua_State;
struct hksInstruction { unsigned int code; };

namespace hks {
struct InternString
{
    void* pUnknown00;
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[4];
};
}

union HksValue
{
    float number;
    hks::InternString* str;
    void* ptr;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {
struct ChunkHeader { void* pUnknown00; void* pUnknown08; };
struct HksGlobal;
struct CallStack
{
    void* pUnknown00; void* pUnknown08; void* pUnknown10; void* pUnknown18; void* pUnknown20; void* pUnknown28;
    void growApiStack(lua_State* s, int n);
};
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};
enum Metamethod { TM_POW = 8 };
int stringToNumber(const char* s, unsigned __int64 len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod m, const char* op, const hksInstruction* PC);
struct OpcodePow {};
template <class Op> HksObject operator_outofline(lua_State* s, HksObject left, HksObject right, const hksInstruction* PC);
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

}

// operator symbol string for the power opcode ("^")
extern const char* hkbInternal_hks_OpcodePow_name;

namespace hkbInternal { namespace hks {

static __forceinline bool toNumber(const HksObject& o, float& out)
{
    unsigned int type = o.t & 0xf;
    if (type == 3) { out = o.v.number; return true; }
    if (type == 4)
    {
        InternString* str = o.v.str;
        float tmp;
        if (stringToNumber(str->m_data, str->m_lengthbits & 0x3fffffffffffffffULL, tmp) == 0)
            return false;
        out = tmp;
        return true;
    }
    return false;
}

template <>
HksObject operator_outofline<OpcodePow>(lua_State* s, HksObject left, HksObject right, const hksInstruction* PC)
{
    float a, b;
    if (toNumber(left, a) && toNumber(right, b))
    {
        HksObject r;
        r.v.number = powf(a, b);
        r.t = 3;
        return r;
    }
    if (s->m_apistack.top + 3 > s->m_apistack.alloc_top)
        s->m_callStack.growApiStack(s, 3);
    callBinaryHandler(s, &left, &right, TM_POW, hkbInternal_hks_OpcodePow_name, PC);
    HksObject* top = s->m_apistack.top;
    HksObject r = top[-1];
    s->m_apistack.top = top - 1;
    return r;
}

}}
}   // namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodePow

// @f4 0x141a46260  Havok/script/vm/virtualmachine/kernel/interpreter.cpp:246
namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeSub {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

struct HksString {
    uint64_t unk00;
    uint64_t lengthAndFlags;
    uint32_t unk10;
    char data[1];
};

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        float number;
        HksString* str;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_OP = 4
};

struct CallStack {
    uint8_t unk00[0x30];
    HksObject* top;
    uint64_t unk38;
    HksObject* limit;

    void growApiStack(lua_State* s, int needed);
};

int stringToNumber(const char* str, size_t len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod mm, const char* name, const hksInstruction* pc);

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x18];
    hks::CallStack callStack;
};

}  // namespace hkbInternal

extern "C" extern const char* hkbInternal_hks_OpcodeSub_name;

static __forceinline bool toNumber(const hkbInternal::HksObject& obj, float& out) {
    uint32_t type = obj.t & 0xfU;
    if (type == 3U) {
        out = obj.v.number;
        return true;
    }
    if (type == 4U) {
        float tmp;
        if (hkbInternal::hks::stringToNumber(obj.v.str->data, obj.v.str->lengthAndFlags & 0x3fffffffffffffffULL, tmp)) {
            out = tmp;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x141a46260
hkbInternal::HksObject operator_outofline(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject left,
    hkbInternal::HksObject right,
    const hkbInternal::hksInstruction* PC) {
    float fa;
    float fb;
    if (toNumber(left, fa) && toNumber(right, fb)) {
        hkbInternal::HksObject res;
        res.t = 3U;
        res.v.number = fa - fb;
        return res;
    }
    if (s->callStack.top + 3 > s->callStack.limit) {
        s->callStack.growApiStack(s, 3);
    }
    hkbInternal::hks::callBinaryHandler(s, &left, &right, hkbInternal::hks::MM_OP, hkbInternal_hks_OpcodeSub_name, PC);
    hkbInternal::HksObject out = s->callStack.top[-1];
    s->callStack.top -= 1;
    return out;
}
}   // namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeSub

// @f4 0x141a463b0  Havok/script/vm/virtualmachine/kernel/interpreter.cpp:246
namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeUnm {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

struct HksString {
    uint64_t unk00;
    uint64_t lengthAndFlags;
    uint32_t unk10;
    char data[1];
};

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        float number;
        HksString* str;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_OP = 11
};

struct CallStack {
    uint8_t unk00[0x30];
    HksObject* top;
    uint64_t unk38;
    HksObject* limit;

    void growApiStack(lua_State* s, int needed);
};

int stringToNumber(const char* str, size_t len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod mm, const char* name, const hksInstruction* pc);

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x18];
    hks::CallStack callStack;
};

}  // namespace hkbInternal

extern "C" extern const char* hkbInternal_hks_OpcodeUnm_name;

static __forceinline bool toNumber(const hkbInternal::HksObject& obj, float& out) {
    uint32_t type = obj.t & 0xfU;
    if (type == 3U) {
        out = obj.v.number;
        return true;
    }
    if (type == 4U) {
        float tmp;
        if (hkbInternal::hks::stringToNumber(obj.v.str->data, obj.v.str->lengthAndFlags & 0x3fffffffffffffffULL, tmp)) {
            out = tmp;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x141a463b0
hkbInternal::HksObject operator_outofline(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject left,
    hkbInternal::HksObject right,
    const hkbInternal::hksInstruction* PC) {
    float fa;
    float fb;
    if (toNumber(left, fa) && toNumber(right, fb)) {
        hkbInternal::HksObject res;
        res.t = 3U;
        res.v.number = -fa;
        return res;
    }
    if (s->callStack.top + 3 > s->callStack.limit) {
        s->callStack.growApiStack(s, 3);
    }
    hkbInternal::hks::callBinaryHandler(s, &left, &right, hkbInternal::hks::MM_OP, hkbInternal_hks_OpcodeUnm_name, PC);
    hkbInternal::HksObject out = s->callStack.top[-1];
    s->callStack.top -= 1;
    return out;
}
}   // namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeUnm

// @f4 0x141a46500  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:82
namespace ns_hkbInternal_hks_BytecodeReader_Reader_readBytes_1 {
namespace hkbInternal {

struct lua_State;

namespace hks {

class BytecodeReader
{
public:
    class Reader
    {
    public:
        enum StreamState { STREAM_OK = 0, STREAM_END = 1 };
    protected:
        void getMore();
        void signalError(const char* msg);
        template <int N>
        int readBytes(char* destination, uint64_t count);

        BytecodeReader* m_owner;        // 0x00
        lua_State* m_state;             // 0x08
        void* m_reader;                 // 0x10
        void* m_readerData;             // 0x18
        uint64_t m_bytesRemaining;      // 0x20
        const char* m_bufferPos;        // 0x28
        StreamState m_streamState;      // 0x30
        int m_endianSwap;               // 0x34
        uint32_t m_sizeTSize;           // 0x38
        char* m_stringbuffer;           // 0x40
        uint64_t m_stringbuffersize;    // 0x48
        uint64_t m_offset;              // 0x50
    };
};

// src: PC_PDB_2019 0x141a46500
template <>
int BytecodeReader::Reader::readBytes<1>(char* destination, uint64_t count)
{
    if (m_bytesRemaining >= count)
    {
        memcpy(destination, m_bufferPos, count);
        m_bytesRemaining -= count;
        m_bufferPos += count;
        m_offset += count;
        return 1;
    }
    while (count)
    {
        uint64_t n = m_bytesRemaining;
        if (n)
        {
            if (n > count)
                n = count;
            memcpy(destination, m_bufferPos, n);
            m_bytesRemaining -= n;
            m_bufferPos += n;
            m_offset += n;
            destination += n;
            count -= n;
            if (!count)
                break;
        }
        getMore();
        if (m_streamState == STREAM_END)
        {
            signalError("unexpected end");
            return 0;
        }
    }
    return 1;
}

}}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_readBytes_1

// @f4 0x141a465d0  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:82
namespace ns_hkbInternal_hks_BytecodeReader_Reader_readBytes_0 {
struct Reader
{
    uint64_t m_owner;
    uint64_t m_state;
    uint64_t m_reader;
    uint64_t m_readerData;
    uint64_t m_bytesRemaining;
    uint64_t m_bufferPos;
    uint32_t m_streamState;
    uint32_t m_endianSwap;
    uint64_t unk38;
    uint64_t m_stringbuffer;
    uint64_t m_stringbuffersize;
    uint64_t m_offset;
    int readBytes(uint64_t unused, uint64_t count);
};

void hkbInternal_hks_BytecodeReader_Reader_getMore(Reader* stream);
void hkbInternal_hks_BytecodeReader_Reader_signalError(Reader* stream, const char* message);

int Reader::readBytes(uint64_t destination, uint64_t count)
{
    uint64_t available = m_bytesRemaining;
    if (available >= count) {
        m_bufferPos += count;
        m_bytesRemaining = available - count;
        m_offset += count;
        return 1;
    }

    if (count == 0)
        return 1;

    for (;;) {
        uint64_t remaining = m_bytesRemaining;
        if (remaining != 0) {
            uint64_t chunk = remaining;
            if (chunk > count)
                chunk = count;
            m_bufferPos += chunk;
            m_offset += chunk;
            m_bytesRemaining = remaining - chunk;
            count -= chunk;
            if (count == 0)
                return 1;
        }
        hkbInternal_hks_BytecodeReader_Reader_getMore(this);
        if (m_streamState == 1) {
            hkbInternal_hks_BytecodeReader_Reader_signalError(this, "unexpected end");
            return 0;
        }
        if (count == 0)
            return 1;
    }
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_readBytes_0

// @f4 0x141a46680  Havok/script/vm/virtualmachine/hksstruct.h:457
namespace ns_hkbInternal_hks_StructInst_setHksObjectPosOffset_1 {
// src: PC_PDB_2019 0x141a46680
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
namespace hks {
struct GarbageCollector { char pad[0x60]; int m_state; };
}
struct HksGlobalX { char pad[0x58]; hks::GarbageCollector gc; };
struct lua_State { char pad[0x10]; HksGlobalX* m_global; };
namespace hks {
struct StructInst { char pad[0x10]; };
void hkbInternal_hks_GarbageCollector_writeBarrier(GarbageCollector* gc, StructInst* self, const HksObject* obj);
void hkbInternal_hks_StructInst_setHksObjectPosOffset_1(StructInst* self, lua_State* s, unsigned int offset, const HksObject* obj)
{
  unsigned char* base = (unsigned char*)self;
  unsigned char* tag = base + (offset & 7);
  tag[0x10 + ((unsigned long long)offset & ~7ull) * 8] = (unsigned char)(obj->t & 0xf);
  *(unsigned long long*)(base + 0x10 + (unsigned long long)offset * 8) = obj->v;
  GarbageCollector* gc = &s->m_global->gc;
  if (gc->m_state == 1)
    hkbInternal_hks_GarbageCollector_writeBarrier(gc, self, obj);
}
}
}
}   // namespace ns_hkbInternal_hks_StructInst_setHksObjectPosOffset_1

// @f4 0x141a46710  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Entry {
struct Visitor;

struct Visitor
{
    virtual void reset();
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
    virtual void vf14(void*);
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
    virtual void vf53(void*);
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
    virtual void vf92(void*);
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
    virtual void vf131(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf53(obj);
    vf92(obj);
    vf14(obj);
    vf131(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Entry

// @f4 0x141a46760  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_hksInstruction {
struct Visitor;

struct Visitor
{
    virtual void reset();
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
    virtual void vf20(void*);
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
    virtual void vf59(void*);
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
    virtual void vf98(void*);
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
    virtual void vf135();
    virtual void vf136();
    virtual void vf137(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf59(obj);
    vf98(obj);
    vf20(obj);
    vf137(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hksInstruction

// @f4 0x141a467c0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_uint {
struct Visitor;

struct Visitor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7(void*);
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
    virtual void vf46(void*);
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
    virtual void vf85(void*);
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
    virtual void vf124(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf46(obj);
    vf85(obj);
    vf7(obj);
    vf124(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_uint

// @f4 0x141a46810  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_Method_Array {
struct Visitor;

struct Visitor
{
    virtual void reset();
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
    virtual void vf18(void*);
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
    virtual void vf57(void*);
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
    virtual void vf96(void*);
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
    virtual void vf135(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf57(obj);
    vf96(obj);
    vf18(obj);
    vf135(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_Method_Array

// @f4 0x141a46870  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_InternString {
struct Visitor;

struct Visitor
{
    virtual void reset();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(void*);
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
    virtual void vf45(void*);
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
    virtual void vf84(void*);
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
    virtual void vf123(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf45(obj);
    vf84(obj);
    vf6(obj);
    vf123(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_InternString

// @f4 0x141a468c0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_HksObject {
struct Visitor;

struct Visitor
{
    virtual void reset();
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
    virtual void vf19(void*);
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
    virtual void vf58(void*);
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
    virtual void vf97(void*);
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
    virtual void vf135();
    virtual void vf136(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf58(obj);
    vf97(obj);
    vf19(obj);
    vf136(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_HksObject

// @f4 0x141a46920  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_LocalInfo {
struct Visitor;

struct Visitor
{
    virtual void reset();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*);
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
    virtual void vf44(void*);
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
    virtual void vf83(void*);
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
    virtual void vf122(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf44(obj);
    vf83(obj);
    vf5(obj);
    vf122(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_LocalInfo

// @f4 0x141a46970  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_CallStack {
struct Visitor;

struct Visitor
{
    virtual void reset();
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
    virtual void vf16(void*);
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
    virtual void vf55(void*);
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
    virtual void vf94(void*);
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
    virtual void vf133(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf55(obj);
    vf94(obj);
    vf16(obj);
    vf133(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_CallStack

// @f4 0x141a469d0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ApiStack {
struct Visitor;

struct Visitor
{
    virtual void reset();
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
    virtual void vf24(void*);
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
    virtual void vf63(void*);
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
    virtual void vf102(void*);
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
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf63(obj);
    vf102(obj);
    vf24(obj);
    vf141(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ApiStack

// @f4 0x141a46a30  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:177
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_DebugInfo {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(lua_State*);
            virtual void target(UpValue*);
            virtual void target(StructProto*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(HksClosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(InternString*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(HksGlobal*);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(Method::LocalInfo&);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(Method::DebugInfo*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(lua_State*);
            virtual void pre(UpValue*);
            virtual void pre(StructProto*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(HksClosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(InternString*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(HksGlobal*);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(lua_State*);
            virtual void post(UpValue*);
            virtual void post(StructProto*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(HksClosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(InternString*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(HksGlobal*);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(Method::LocalInfo&);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(Method::DebugInfo*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* obj)
        {
            target(obj);
            if (obj && (visited == 0 || !visited->contains(obj)))
            {
                addToVisitedList(obj);
                pre(obj);
                visit_children(obj);
                post(obj);
            }
        }

        // src: PC_PDB_2019 0x141a46a30
        template void Visitor::visit_item<Method::DebugInfo>(Method::DebugInfo* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_DebugInfo

// @f4 0x141a46ae0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_GreyStack {
struct Visitor;

struct Visitor
{
    virtual void reset();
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
    virtual void vf30(void*);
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
    virtual void vf68(void*);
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
    virtual void vf107(void*);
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
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf68(obj);
    vf107(obj);
    vf30(obj);
    vf146(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_GreyStack

// @f4 0x141a46b40  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:177
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(StructProto*);
            virtual void target(InternString*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(lua_State*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(Method::LocalInfo&);
            virtual void target(HksGlobal*);
            virtual void target(UpValue*);
            virtual void target(Method::DebugInfo*);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(HksClosure*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(StructProto*);
            virtual void pre(InternString*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(lua_State*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(HksGlobal*);
            virtual void pre(UpValue*);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(HksClosure*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(StructProto*);
            virtual void post(InternString*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(lua_State*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(Method::LocalInfo&);
            virtual void post(HksGlobal*);
            virtual void post(UpValue*);
            virtual void post(Method::DebugInfo*);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(HksClosure*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* obj)
        {
            target(obj);
            if (obj && (visited == 0 || !visited->contains(obj)))
            {
                addToVisitedList(obj);
                pre(obj);
                visit_children(obj);
                post(obj);
            }
        }

        // src: PC_PDB_2019 0x141a46b40
        template void Visitor::visit_item<HashTable>(HashTable* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable

// @f4 0x141a46bf0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:177
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksClosure {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(lua_State*);
            virtual void target(UpValue*);
            virtual void target(StructProto*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(HksClosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(InternString*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(HksGlobal*);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(Method::LocalInfo&);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(Method::DebugInfo*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(lua_State*);
            virtual void pre(UpValue*);
            virtual void pre(StructProto*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(HksClosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(InternString*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(HksGlobal*);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(lua_State*);
            virtual void post(UpValue*);
            virtual void post(StructProto*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(HksClosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(InternString*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(HksGlobal*);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(Method::LocalInfo&);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(Method::DebugInfo*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* obj)
        {
            target(obj);
            if (obj && (visited == 0 || !visited->contains(obj)))
            {
                addToVisitedList(obj);
                pre(obj);
                visit_children(obj);
                post(obj);
            }
        }

        // src: PC_PDB_2019 0x141a46bf0
        template void Visitor::visit_item<HksClosure>(HksClosure* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksClosure

// @f4 0x141a46ca0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:177
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksGlobal {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(StructProto*);
            virtual void target(InternString*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(lua_State*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(Method::LocalInfo&);
            virtual void target(HksGlobal*);
            virtual void target(UpValue*);
            virtual void target(Method::DebugInfo*);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(HksClosure*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(StructProto*);
            virtual void pre(InternString*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(lua_State*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(HksGlobal*);
            virtual void pre(UpValue*);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(HksClosure*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(StructProto*);
            virtual void post(InternString*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(lua_State*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(Method::LocalInfo&);
            virtual void post(HksGlobal*);
            virtual void post(UpValue*);
            virtual void post(Method::DebugInfo*);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(HksClosure*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* obj)
        {
            target(obj);
            if (obj && (visited == 0 || !visited->contains(obj)))
            {
                addToVisitedList(obj);
                pre(obj);
                visit_children(obj);
                post(obj);
            }
        }

        // src: PC_PDB_2019 0x141a46ca0
        template void Visitor::visit_item<HksGlobal>(HksGlobal* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksGlobal

// @f4 0x141a46d50  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_HksObject {
struct Visitor;

struct Visitor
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
    virtual void vf23(void*);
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
    virtual void vf62(void*);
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
    virtual void vf101(void*);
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
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf62(obj);
    vf101(obj);
    vf23(obj);
    vf140(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_HksObject

// @f4 0x141a46db0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_LocalInfo {
struct Visitor;

struct Visitor
{
    virtual void reset();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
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
    virtual void vf43(void*);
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
    virtual void vf82(void*);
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
    virtual void vf121(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf43(obj);
    vf82(obj);
    vf4(obj);
    vf121(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_LocalInfo

// @f4 0x141a46e00  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:177
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method {
// src: PC_PDB_2019 0x141a46e00
// hkbInternal::hks::Visitor::visit_item<Method> (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): announces the
// compiled Lua function, and the first time it is seen records it and walks it (the slot names are reasoned).

namespace hkbInternal {

struct lua_State;

namespace hks {

    struct Method;

    // src: PC_PDB_2019 (hkbInternal::hks::Visitor)
    class Visitor
    {
    public:
        // src: PC_PDB_2019 (Visitor::Node, a binary search tree of visited objects)
        struct Node
        {
            bool contains(const void* p)
            {
                if (p < key && left)
                    return left->contains(p);
                if (p > key && right)
                    return right->contains(p);
                return p == key;
            }

            const void* key;    // 00
            Node* left;         // 08
            Node* right;        // 10
        };

        virtual ~Visitor();
        virtual void Unk001();
        virtual void Unk002();
        virtual void Unk003();
        virtual void Unk004();
        virtual void Unk005();
        virtual void Unk006();
        virtual void Unk007();
        virtual void Unk008();
        virtual void Unk009();
        virtual void Unk010();
        virtual void Unk011();
        virtual void Unk012();
        virtual void Unk013();
        virtual void Unk014();
        virtual void Unk015();
        virtual void Unk016();
        virtual void Unk017();
        virtual void Unk018();
        virtual void Unk019();
        virtual void Unk020();
        virtual void Unk021();
        virtual void Unk022();
        virtual void Unk023();
        virtual void Unk024();
        virtual void Unk025();
        virtual void Unk026();
        virtual void Unk027();
        virtual void Unk028();
        virtual void Unk029();
        virtual void Unk030();
        virtual void Unk031();
        virtual void Unk032();
        virtual void visit(Method* obj);    // slot 33
        virtual void Unk034();
        virtual void Unk035();
        virtual void Unk036();
        virtual void Unk037();
        virtual void Unk038();
        virtual void Unk039();
        virtual void Unk040();
        virtual void Unk041();
        virtual void Unk042();
        virtual void Unk043();
        virtual void Unk044();
        virtual void Unk045();
        virtual void Unk046();
        virtual void Unk047();
        virtual void Unk048();
        virtual void Unk049();
        virtual void Unk050();
        virtual void Unk051();
        virtual void Unk052();
        virtual void Unk053();
        virtual void Unk054();
        virtual void Unk055();
        virtual void Unk056();
        virtual void Unk057();
        virtual void Unk058();
        virtual void Unk059();
        virtual void Unk060();
        virtual void Unk061();
        virtual void Unk062();
        virtual void Unk063();
        virtual void Unk064();
        virtual void Unk065();
        virtual void Unk066();
        virtual void Unk067();
        virtual void Unk068();
        virtual void Unk069();
        virtual void Unk070();
        virtual void enter(Method* obj);    // slot 71
        virtual void Unk072();
        virtual void Unk073();
        virtual void Unk074();
        virtual void Unk075();
        virtual void Unk076();
        virtual void Unk077();
        virtual void Unk078();
        virtual void Unk079();
        virtual void Unk080();
        virtual void Unk081();
        virtual void Unk082();
        virtual void Unk083();
        virtual void Unk084();
        virtual void Unk085();
        virtual void Unk086();
        virtual void Unk087();
        virtual void Unk088();
        virtual void Unk089();
        virtual void Unk090();
        virtual void Unk091();
        virtual void Unk092();
        virtual void Unk093();
        virtual void Unk094();
        virtual void Unk095();
        virtual void Unk096();
        virtual void Unk097();
        virtual void Unk098();
        virtual void Unk099();
        virtual void Unk100();
        virtual void Unk101();
        virtual void Unk102();
        virtual void Unk103();
        virtual void Unk104();
        virtual void Unk105();
        virtual void Unk106();
        virtual void Unk107();
        virtual void Unk108();
        virtual void Unk109();
        virtual void visitChildren(Method* obj);    // slot 110
        virtual void Unk111();
        virtual void Unk112();
        virtual void Unk113();
        virtual void Unk114();
        virtual void Unk115();
        virtual void Unk116();
        virtual void Unk117();
        virtual void Unk118();
        virtual void Unk119();
        virtual void Unk120();
        virtual void Unk121();
        virtual void Unk122();
        virtual void Unk123();
        virtual void Unk124();
        virtual void Unk125();
        virtual void Unk126();
        virtual void Unk127();
        virtual void Unk128();
        virtual void Unk129();
        virtual void Unk130();
        virtual void Unk131();
        virtual void Unk132();
        virtual void Unk133();
        virtual void Unk134();
        virtual void Unk135();
        virtual void Unk136();
        virtual void Unk137();
        virtual void Unk138();
        virtual void Unk139();
        virtual void Unk140();
        virtual void Unk141();
        virtual void Unk142();
        virtual void Unk143();
        virtual void Unk144();
        virtual void Unk145();
        virtual void Unk146();
        virtual void Unk147();
        virtual void Unk148();
        virtual void leave(Method* obj);    // slot 149

    protected:
        bool isVisited(const void* obj) { return visited && visited->contains(obj); }
        void addToVisitedList(const void* obj);

        template <class T>
        void visit_item(T* obj);

        Node* visited;          // 08
        lua_State* m_state;     // 10
    };

    template <class T>
    void Visitor::visit_item(T* obj)
    {
        enter(obj);
        if (obj && !isVisited(obj)) {
            addToVisitedList(obj);
            visitChildren(obj);
            visit(obj);
            leave(obj);
        }
    }

    template void Visitor::visit_item<Method>(Method* obj);

}
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method

// @f4 0x141a46eb0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_HksClosure {
struct Visitor;

struct Visitor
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
    virtual void vf21(void*);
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
    virtual void vf60(void*);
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
    virtual void vf99(void*);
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
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf60(obj);
    vf99(obj);
    vf21(obj);
    vf138(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_HksClosure

// @f4 0x141a46f10  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ProtoList {
struct Visitor;

struct Visitor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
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
    virtual void vf41(void*);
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
    virtual void vf80(void*);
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
    virtual void vf119(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf41(obj);
    vf80(obj);
    vf2(obj);
    vf119(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ProtoList

// @f4 0x141a46f60  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_CClosure {
struct Visitor;

struct Visitor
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
    virtual void vf10(void*);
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
    virtual void vf49(void*);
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
    virtual void vf88(void*);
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
    virtual void vf127(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf49(obj);
    vf88(obj);
    vf10(obj);
    vf127(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_CClosure

// @f4 0x141a46fb0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
typedef void (*Callback0V)(void);
typedef void (*Callback2V)(uint64_t, uint64_t);

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Closure(int64_t *self,uint64_t obj)
{
  ((Callback0V)(*(uint64_t *)(*self + 400)))();
  ((Callback2V)(*(uint64_t *)(*self + 0x2c8)))((uint64_t)(self), (uint64_t)(obj));
  ((Callback2V)(*(uint64_t *)(*self + 0x58)))((uint64_t)(self), (uint64_t)(obj));
                     ((Callback2V)(*(uint64_t *)(*self + 0x400)))((uint64_t)(self), (uint64_t)(obj));
  return;
}

// @f4 0x141a47000  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_State {
struct Visitor;

struct Visitor
{
    virtual void reset();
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
    virtual void vf13(void*);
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
    virtual void vf52(void*);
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
    virtual void vf91(void*);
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
    virtual void vf130(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf52(obj);
    vf91(obj);
    vf13(obj);
    vf130(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_State

// @f4 0x141a47050  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Table {
struct Visitor;

struct Visitor
{
    virtual void reset();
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
    virtual void vf12(void*);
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
    virtual void vf51(void*);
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
    virtual void vf90(void*);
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
    virtual void vf129(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf51(obj);
    vf90(obj);
    vf12(obj);
    vf129(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Table

// @f4 0x141a470a0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Userdata {
struct Visitor;

struct Visitor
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
    virtual void vf9(void*);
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
    virtual void vf48(void*);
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
    virtual void vf87(void*);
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
    virtual void vf126(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf48(obj);
    vf87(obj);
    vf9(obj);
    vf126(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Userdata

// @f4 0x141a470f0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_ResumeStack {
struct Visitor;

struct Visitor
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
    virtual void vf15(void*);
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
    virtual void vf54(void*);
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
    virtual void vf93(void*);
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
    virtual void vf132(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf54(obj);
    vf93(obj);
    vf15(obj);
    vf132(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_ResumeStack

// @f4 0x141a47140  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:177
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UserData {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(StructProto*);
            virtual void target(InternString*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(lua_State*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(Method::LocalInfo&);
            virtual void target(HksGlobal*);
            virtual void target(UpValue*);
            virtual void target(Method::DebugInfo*);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(HksClosure*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(StructProto*);
            virtual void pre(InternString*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(lua_State*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(HksGlobal*);
            virtual void pre(UpValue*);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(HksClosure*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(StructProto*);
            virtual void post(InternString*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(lua_State*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(Method::LocalInfo&);
            virtual void post(HksGlobal*);
            virtual void post(UpValue*);
            virtual void post(Method::DebugInfo*);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(HksClosure*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* obj)
        {
            target(obj);
            if (obj && (visited == 0 || !visited->contains(obj)))
            {
                addToVisitedList(obj);
                pre(obj);
                visit_children(obj);
                post(obj);
            }
        }

        // src: PC_PDB_2019 0x141a47140
        template void Visitor::visit_item<UserData>(UserData* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UserData

// @f4 0x141a471f0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_WeakStack {
struct Visitor;

struct Visitor
{
    virtual void reset();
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
    virtual void vf31(void*);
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
    virtual void vf69(void*);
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
    virtual void vf108(void*);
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
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf69(obj);
    vf108(obj);
    vf31(obj);
    vf147(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_WeakStack

// @f4 0x141a47250  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:177
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_WeakStack_Entry {
// src: PC_PDB_2019 0x141a47250 (hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::WeakStack_Entry>): visits a weak-stack
// entry once (the visited set is a binary tree of addresses), then hands it to the visitor's per-type callbacks.

namespace hkbInternal
{
	struct lua_State;

	namespace hks
	{
		struct HashTable;

		// src: PC_PDB_2019 (WeakStack_Entry)
		struct WeakStack_Entry
		{
			int m_weakness;          // 00
			HashTable* m_table;      // 08
		};

		// src: PC_PDB_2019 (Visitor, reduced to the virtual slots used here)
		class Visitor
		{
		public:
			struct Node
			{
				bool contains(const void* p);

				const void* m_key;   // 00
				Node* m_left;        // 08
				Node* m_right;       // 10
			};

			virtual void VirtualSlot00();
			virtual void VirtualSlot01();
			virtual void VirtualSlot02();
			virtual void VirtualSlot03();
			virtual void VirtualSlot04();
			virtual void VirtualSlot05();
			virtual void VirtualSlot06();
			virtual void VirtualSlot07();
			virtual void VirtualSlot08();
			virtual void VirtualSlot09();
			virtual void VirtualSlot10();
			virtual void VirtualSlot11();
			virtual void VirtualSlot12();
			virtual void VirtualSlot13();
			virtual void VirtualSlot14();
			virtual void VirtualSlot15();
			virtual void VirtualSlot16();
			virtual void VirtualSlot17();
			virtual void VirtualSlot18();
			virtual void VirtualSlot19();
			virtual void VirtualSlot20();
			virtual void VirtualSlot21();
			virtual void VirtualSlot22();
			virtual void VirtualSlot23();
			virtual void VirtualSlot24();
			virtual void VirtualSlot25();
			virtual void VirtualSlot26();
			virtual void VirtualSlot27();
			virtual void VirtualSlot28();
			virtual void VirtualSlot29();
			virtual void VirtualSlot30();
			virtual void VirtualSlot31();
			virtual void VirtualSlot32(WeakStack_Entry* obj);
			virtual void VirtualSlot33();
			virtual void VirtualSlot34();
			virtual void VirtualSlot35();
			virtual void VirtualSlot36();
			virtual void VirtualSlot37();
			virtual void VirtualSlot38();
			virtual void VirtualSlot39();
			virtual void VirtualSlot40();
			virtual void VirtualSlot41();
			virtual void VirtualSlot42();
			virtual void VirtualSlot43();
			virtual void VirtualSlot44();
			virtual void VirtualSlot45();
			virtual void VirtualSlot46();
			virtual void VirtualSlot47();
			virtual void VirtualSlot48();
			virtual void VirtualSlot49();
			virtual void VirtualSlot50();
			virtual void VirtualSlot51();
			virtual void VirtualSlot52();
			virtual void VirtualSlot53();
			virtual void VirtualSlot54();
			virtual void VirtualSlot55();
			virtual void VirtualSlot56();
			virtual void VirtualSlot57();
			virtual void VirtualSlot58();
			virtual void VirtualSlot59();
			virtual void VirtualSlot60();
			virtual void VirtualSlot61();
			virtual void VirtualSlot62();
			virtual void VirtualSlot63();
			virtual void VirtualSlot64();
			virtual void VirtualSlot65();
			virtual void VirtualSlot66();
			virtual void VirtualSlot67();
			virtual void VirtualSlot68();
			virtual void VirtualSlot69();
			virtual void VirtualSlot70(WeakStack_Entry* obj);
			virtual void VirtualSlot71();
			virtual void VirtualSlot72();
			virtual void VirtualSlot73();
			virtual void VirtualSlot74();
			virtual void VirtualSlot75();
			virtual void VirtualSlot76();
			virtual void VirtualSlot77();
			virtual void VirtualSlot78();
			virtual void VirtualSlot79();
			virtual void VirtualSlot80();
			virtual void VirtualSlot81();
			virtual void VirtualSlot82();
			virtual void VirtualSlot83();
			virtual void VirtualSlot84();
			virtual void VirtualSlot85();
			virtual void VirtualSlot86();
			virtual void VirtualSlot87();
			virtual void VirtualSlot88();
			virtual void VirtualSlot89();
			virtual void VirtualSlot90();
			virtual void VirtualSlot91();
			virtual void VirtualSlot92();
			virtual void VirtualSlot93();
			virtual void VirtualSlot94();
			virtual void VirtualSlot95();
			virtual void VirtualSlot96();
			virtual void VirtualSlot97();
			virtual void VirtualSlot98();
			virtual void VirtualSlot99();
			virtual void VirtualSlot100();
			virtual void VirtualSlot101();
			virtual void VirtualSlot102();
			virtual void VirtualSlot103();
			virtual void VirtualSlot104();
			virtual void VirtualSlot105();
			virtual void VirtualSlot106();
			virtual void VirtualSlot107();
			virtual void VirtualSlot108();
			virtual void VirtualSlot109(WeakStack_Entry* obj);
			virtual void VirtualSlot110();
			virtual void VirtualSlot111();
			virtual void VirtualSlot112();
			virtual void VirtualSlot113();
			virtual void VirtualSlot114();
			virtual void VirtualSlot115();
			virtual void VirtualSlot116();
			virtual void VirtualSlot117();
			virtual void VirtualSlot118();
			virtual void VirtualSlot119();
			virtual void VirtualSlot120();
			virtual void VirtualSlot121();
			virtual void VirtualSlot122();
			virtual void VirtualSlot123();
			virtual void VirtualSlot124();
			virtual void VirtualSlot125();
			virtual void VirtualSlot126();
			virtual void VirtualSlot127();
			virtual void VirtualSlot128();
			virtual void VirtualSlot129();
			virtual void VirtualSlot130();
			virtual void VirtualSlot131();
			virtual void VirtualSlot132();
			virtual void VirtualSlot133();
			virtual void VirtualSlot134();
			virtual void VirtualSlot135();
			virtual void VirtualSlot136();
			virtual void VirtualSlot137();
			virtual void VirtualSlot138();
			virtual void VirtualSlot139();
			virtual void VirtualSlot140();
			virtual void VirtualSlot141();
			virtual void VirtualSlot142();
			virtual void VirtualSlot143();
			virtual void VirtualSlot144();
			virtual void VirtualSlot145();
			virtual void VirtualSlot146();
			virtual void VirtualSlot147();
			virtual void VirtualSlot148(WeakStack_Entry* obj);

			template <class T>
			void visit_item(T* obj);

		protected:
			void addToVisitedList(const void* p);

			bool isVisited(const void* p)
			{
				if (!visited)
					return false;
				if (p < visited->m_key && visited->m_left)
					return visited->m_left->contains(p);
				if (p > visited->m_key && visited->m_right)
					return visited->m_right->contains(p);
				return p == visited->m_key;
			}

			Node* visited;           // 08
			lua_State* m_state;      // 10
		};

		template <class T>
		void Visitor::visit_item(T* obj)
		{
			VirtualSlot70(obj);
			if (obj && !isVisited(obj))
			{
				addToVisitedList(obj);
				VirtualSlot109(obj);
				VirtualSlot32(obj);
				VirtualSlot148(obj);
			}
		}

		template void Visitor::visit_item<WeakStack_Entry>(WeakStack_Entry* obj);
	}
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_WeakStack_Entry

// @f4 0x141a47300  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:177
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_cclosure {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(StructProto*);
            virtual void target(InternString*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(lua_State*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(Method::LocalInfo&);
            virtual void target(HksGlobal*);
            virtual void target(UpValue*);
            virtual void target(Method::DebugInfo*);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(HksClosure*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(StructProto*);
            virtual void pre(InternString*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(lua_State*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(HksGlobal*);
            virtual void pre(UpValue*);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(HksClosure*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(StructProto*);
            virtual void post(InternString*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(lua_State*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(Method::LocalInfo&);
            virtual void post(HksGlobal*);
            virtual void post(UpValue*);
            virtual void post(Method::DebugInfo*);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(HksClosure*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* obj)
        {
            target(obj);
            if (obj && (visited == 0 || !visited->contains(obj)))
            {
                addToVisitedList(obj);
                pre(obj);
                visit_children(obj);
                post(obj);
            }
        }

        // src: PC_PDB_2019 0x141a47300
        template void Visitor::visit_item<cclosure>(cclosure* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_cclosure

// @f4 0x141a473b0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:177
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(lua_State*);
            virtual void target(UpValue*);
            virtual void target(StructProto*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(HksClosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(InternString*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(HksGlobal*);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(Method::LocalInfo&);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(Method::DebugInfo*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(lua_State*);
            virtual void pre(UpValue*);
            virtual void pre(StructProto*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(HksClosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(InternString*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(HksGlobal*);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(lua_State*);
            virtual void post(UpValue*);
            virtual void post(StructProto*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(HksClosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(InternString*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(HksGlobal*);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(Method::LocalInfo&);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(Method::DebugInfo*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* obj)
        {
            target(obj);
            if (obj && (visited == 0 || !visited->contains(obj)))
            {
                addToVisitedList(obj);
                pre(obj);
                visit_children(obj);
                post(obj);
            }
        }

        // src: PC_PDB_2019 0x141a473b0
        template void Visitor::visit_item<lua_State>(lua_State* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State

// @f4 0x141a47460  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_CallStack {
struct Visitor;

struct Visitor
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
    virtual void vf17(void*);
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
    virtual void vf56(void*);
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
    virtual void vf95(void*);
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
    virtual void vf134(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf56(obj);
    vf95(obj);
    vf17(obj);
    vf134(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_CallStack

// @f4 0x141a474c0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_GarbageCollector {
struct Visitor;

struct Visitor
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
    virtual void vf25(void*);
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
    virtual void vf64(void*);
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
    virtual void vf103(void*);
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
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf64(obj);
    vf103(obj);
    vf25(obj);
    vf142(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_GarbageCollector

// @f4 0x141a47520  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:177
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_InternString {
namespace hkbInternal {

struct lua_State;

namespace hks {

class GenericChunkHeader {
public:
    uint64_t m_flags;
};

class InternString : public GenericChunkHeader {
public:
    uint64_t m_lengthbits;  // 08
    unsigned int m_hash;    // 10
    char m_data[30];        // 14
};

class Visitor {
public:
    // Binary tree of already visited objects, ordered by address.
    class Node {
    public:
        bool contains(const void* object);

        // The root test written out; the children are searched by the out-of-line contains.
        bool ContainsFromRoot(const void* object)
        {
            if (object < key && left) {
                return left->contains(object);
            }
            if (object > key && right) {
                return right->contains(object);
            }
            return object == key;
        }

        const void* key;  // 00
        Node* left;       // 08
        Node* right;      // 10
    };

    virtual void reset();
protected:
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void visit_children(InternString* obj);
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void target(InternString* obj);
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void pre(InternString* obj);
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void post(InternString* obj);

    template <class T> void visit_item(T* obj);
    void addToVisitedList(const void* object);

    Node* visited;        // 08
    lua_State* m_state;   // 10
};

// src: PC_PDB_2019 0x141a47520
template <>
void Visitor::visit_item<InternString>(InternString* obj)
{
    target(obj);
    if (!obj) {
        return;
    }
    if (visited && visited->ContainsFromRoot(obj)) {
        return;
    }
    addToVisitedList(obj);
    pre(obj);
    visit_children(obj);
    post(obj);
}

}
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_InternString

// @f4 0x141a475d0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:177
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_LuaPlus_LuaObject {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(lua_State*);
            virtual void target(UpValue*);
            virtual void target(StructProto*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(HksClosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(InternString*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(HksGlobal*);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(Method::LocalInfo&);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(Method::DebugInfo*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(lua_State*);
            virtual void pre(UpValue*);
            virtual void pre(StructProto*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(HksClosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(InternString*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(HksGlobal*);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(lua_State*);
            virtual void post(UpValue*);
            virtual void post(StructProto*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(HksClosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(InternString*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(HksGlobal*);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(Method::LocalInfo&);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(Method::DebugInfo*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* obj)
        {
            target(obj);
            if (obj && (visited == 0 || !visited->contains(obj)))
            {
                addToVisitedList(obj);
                pre(obj);
                visit_children(obj);
                post(obj);
            }
        }

        // src: PC_PDB_2019 0x141a475d0
        template void Visitor::visit_item<LuaPlus::LuaObject>(LuaPlus::LuaObject* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_LuaPlus_LuaObject

// @f4 0x141a47680  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_MemoryManager {
struct Visitor;

struct Visitor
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
    virtual void vf26(void*);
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
    virtual void vf65(void*);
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
    virtual void vf104(void*);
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
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143(void*);
    void visit_item(void* apArg2);
};


void Visitor::visit_item(void* obj)
{
    vf65(obj);
    vf104(obj);
    vf26(obj);
    vf143(obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_MemoryManager

// @f4 0x141a476e0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:194
typedef void (*Callback0V)(void);
typedef void (*Callback2V)(uint64_t, uint64_t);

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StringTable(int64_t *self,uint64_t obj)
{
  ((Callback0V)(*(uint64_t *)(*self + 0x1e8)))();
  ((Callback2V)(*(uint64_t *)(*self + 800)))((uint64_t)(self), (uint64_t)(obj));
  ((Callback2V)(*(uint64_t *)(*self + 0xb0)))((uint64_t)(self), (uint64_t)(obj));
                     ((Callback2V)(*(uint64_t *)(*self + 0x458)))((uint64_t)(self), (uint64_t)(obj));
  return;
}

// @f4 0x141a47740  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:177
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StructInst {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(StructProto*);
            virtual void target(InternString*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(lua_State*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(Method::LocalInfo&);
            virtual void target(HksGlobal*);
            virtual void target(UpValue*);
            virtual void target(Method::DebugInfo*);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(HksClosure*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(StructProto*);
            virtual void pre(InternString*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(lua_State*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(HksGlobal*);
            virtual void pre(UpValue*);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(HksClosure*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(StructProto*);
            virtual void post(InternString*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(lua_State*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(Method::LocalInfo&);
            virtual void post(HksGlobal*);
            virtual void post(UpValue*);
            virtual void post(Method::DebugInfo*);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(HksClosure*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* obj)
        {
            target(obj);
            if (obj && (visited == 0 || !visited->contains(obj)))
            {
                addToVisitedList(obj);
                pre(obj);
                visit_children(obj);
                post(obj);
            }
        }

        // src: PC_PDB_2019 0x141a47740
        template void Visitor::visit_item<StructInst>(StructInst* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StructInst

// @f4 0x141a477f0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:177
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StructProto {
struct Visitor {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A(__int64);
};
typedef void (*Callback)(__int64, __int64);

void hkbInternal_hks_Visitor_addToVisitedList(__int64, __int64);
unsigned char hkbInternal_hks_Visitor_Node_contains(__int64, __int64);

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StructProto(__int64 obj, __int64 value)
{
    __int64 value2;
    __int64 ptr;
    __int64 value3;
    __int64 value4;
    unsigned char flag;
    __int64 value5;
    ((Visitor*)obj)->Unk_2A((__int64)&value);
    value2 = value;
    if (value2 != 0) {
        ptr = *(__int64*)(obj + 8);
        if (ptr != 0) {
            value3 = *(__int64*)ptr;
            if ((unsigned __int64)value2 < (unsigned __int64)value3) {
                value4 = *(__int64*)(ptr + 8);
                if (value4 != 0) {
                    flag = hkbInternal_hks_Visitor_Node_contains(value4, value2);
                    goto done;
                }
            }
            if ((unsigned __int64)value2 > (unsigned __int64)value3) {
                value5 = *(__int64*)(ptr + 0x10);
                if (value5 != 0) {
                    flag = hkbInternal_hks_Visitor_Node_contains(value5, value2);
                    goto done;
                }
            }
            flag = value2 == value3;
            done:
            if (flag != 0) return;
        }
        hkbInternal_hks_Visitor_addToVisitedList(obj, value2);
        ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x288))(obj, (__int64)&value);
        ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x18))(obj, (__int64)&value);
        ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x3c0))(obj, (__int64)&value);
    }
    return;
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StructProto

// @f4 0x141a478b0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:177
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UpValue {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(lua_State*);
            virtual void target(UpValue*);
            virtual void target(StructProto*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(HksClosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(InternString*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(HksGlobal*);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(Method::LocalInfo&);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(Method::DebugInfo*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(lua_State*);
            virtual void pre(UpValue*);
            virtual void pre(StructProto*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(HksClosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(InternString*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(HksGlobal*);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(lua_State*);
            virtual void post(UpValue*);
            virtual void post(StructProto*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(HksClosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(InternString*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(HksGlobal*);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(Method::LocalInfo&);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(Method::DebugInfo*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* obj)
        {
            target(obj);
            if (obj && (visited == 0 || !visited->contains(obj)))
            {
                addToVisitedList(obj);
                pre(obj);
                visit_children(obj);
                post(obj);
            }
        }

        // src: PC_PDB_2019 0x141a478b0
        template void Visitor::visit_item<UpValue>(UpValue* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UpValue

// @f4 0x141a48430  Havok/script/vm/luaplus/luafunction.h:42
void hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(void*);

void* hkbInternal_LuaPlus_LuaFunction_void_ctor(void* apArg1)
{
    hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(apArg1);
    return apArg1;
}

// @f4 0x141a48490  Havok/script/vm/luaplus/luastate_dumpobject.cpp:282
namespace ns_hkbInternal_LuaPlus_SimpleList_CNode_ctor {
// addr: 0x141a48490
// src: reasoned name -- constructor copying a pair of LuaObject members

void hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(void* destination, const void* source);

struct LocalLuaObject
{
    uint64_t data[5];

    LocalLuaObject(const LocalLuaObject& src) { hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(this, &src); }
};

struct Pair
{
    LocalLuaObject first;
    LocalLuaObject second;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    Pair pair;

    Object(const Pair& other);
};

Object::Object(const Pair& element)
    : pair(element)
{
}
}   // namespace ns_hkbInternal_LuaPlus_SimpleList_CNode_ctor

// @f4 0x141a484f0  Havok/script/vm/virtualmachine/compiler/compilerinterface.cpp:177
namespace ns_hkbInternal_hks_CompilerFuncObject_ctor {
namespace hkbInternal {

struct lua_State;

struct HksCompilerSettings {
    size_t getStripSize() const;
};

namespace hks {

typedef const char* (*ReaderFunction)(lua_State*, void*, unsigned __int64*);

class LookaheadReader {
public:
    lua_State* m_state;
    ReaderFunction m_reader;
    void* m_userData;
    int m_read;
    const char* m_lastReadData;
    unsigned __int64 m_lastReadSize;

    static const char* reader(lua_State*, void*, unsigned __int64*);
};

struct CompilerFuncArg {
    const HksCompilerSettings* m_options;
    ReaderFunction m_reader;
    void* m_readerData;
    const char* m_chunkName;
};

class CompilerStateInterface {
public:
    virtual void signalError(const char*) = 0;
};

class CompilerReader {
public:
    unsigned __int64 m_data[6];

    CompilerReader(lua_State*, ReaderFunction, void*);
};

struct SimpleCompilerState : CompilerStateInterface {
    SimpleCompilerState(lua_State* s) : m_state(s), m_lexer(nullptr), m_lastLine(0) {}

    void signalError(const char*) override;

    lua_State* m_state;
    void* m_lexer;
    unsigned __int64 m_lastLine;
};

class CompilerLexer {
public:
    CompilerLexer(lua_State*, CompilerReader, const char*, CompilerStateInterface*);

    unsigned __int64 m_data[19];
};

class CompilerParseAcceptor {
};

struct CodeGenerator : CompilerParseAcceptor {
    CodeGenerator(lua_State*, CompilerStateInterface*, const HksCompilerSettings&);

    unsigned __int64 m_data[4708];
};

struct Preprocessor : CompilerParseAcceptor {
    Preprocessor(lua_State*, CompilerParseAcceptor*, const HksCompilerSettings*, CompilerStateInterface*);

    unsigned __int64 m_data[833];
};

struct Parser {
    Parser(lua_State*, CompilerLexer*, CompilerParseAcceptor*, CompilerStateInterface*);

    unsigned __int64 m_data[7];
};

class CompilerFuncObject {
public:
    CompilerFuncObject(lua_State* s, LookaheadReader& lookahead, CompilerFuncArg* p);

    CompilerReader m_reader;
    SimpleCompilerState m_compilerState;
    CompilerLexer m_lexer;
    CodeGenerator m_generator;
    Preprocessor m_preprocessor;
    CompilerParseAcceptor* m_acceptor;
    Parser m_parser;
};

// src: PC_PDB_2019 0x141a484f0
CompilerFuncObject::CompilerFuncObject(lua_State* s, LookaheadReader& lookahead, CompilerFuncArg* p)
    : m_reader(s, LookaheadReader::reader, &lookahead),
      m_compilerState(s),
      m_lexer(s, m_reader, p->m_chunkName, &m_compilerState),
      m_generator(s, &m_compilerState, *p->m_options),
      m_preprocessor(s, &m_generator, p->m_options, &m_compilerState),
      m_acceptor(p->m_options->getStripSize() ? static_cast<CompilerParseAcceptor*>(&m_preprocessor) : &m_generator),
      m_parser(s, &m_lexer, m_acceptor, &m_compilerState) {
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CompilerFuncObject_ctor

// @f4 0x141a48670  Havok/script/vm/virtualmachine/compiler/CompilerLexer.h:104
namespace ns_hkbInternal_hks_CompilerToken_ctor {
struct CompilerToken;
struct lua_State;
struct HksGlobal;

struct CompilerToken
{
    int m_id; // +0x0
    uint8_t pad4[0x4];
    void* m_string; // +0x8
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

void* hkbInternal_hks_StringTable_internPinned(void*, void*, void*, void*);
void* hkbInternal_hks_HksCharacterBuffer_getBuffer(void*);
void* hkbInternal_hks_HksCharacterBuffer_getDataLen(void*, void*, int, void*);

void* hkbInternal_hks_CompilerToken_ctor(CompilerToken* apArg1, lua_State* s, int tokenId, void* buffer)
{
    apArg1->m_id = tokenId;
    void* result = hkbInternal_hks_HksCharacterBuffer_getDataLen(buffer, s, tokenId, buffer);
    void* result2 = hkbInternal_hks_HksCharacterBuffer_getBuffer(buffer);
    void* result3 = hkbInternal_hks_StringTable_internPinned(&s->m10->m1a8, s, result2, result);
    apArg1->m_string = result3;
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_CompilerToken_ctor

// @f4 0x141a48760  Havok/script/vm/debugger/DebugInstance.h:157
extern uint64_t hkbInternal_hks_CallStack_getPC(uint64_t, uint64_t, uint64_t);

int64_t * hkbInternal_hks_DebugInstance_restorePC_ctor(int64_t *self,int64_t s)
{
  uint32_t value1;
  int64_t value2;

  *self = s;
  value1 = (uint32_t)((*(int64_t *)(s + 0x28) - *(int64_t *)(s + 0x18)) / 0x18);
  *(uint32_t *)(self + 1) = value1;
  value2 = hkbInternal_hks_CallStack_getPC((uint64_t)(s + 0x18), (uint64_t)(s), (uint64_t)(value1));
  self[2] = value2;
  return self;
}

// @f4 0x141a487c0  Havok/script/vm/debugger/Debugger.cpp:28
namespace ns_hkbInternal_hks_Debugger_manageEntryPC_ctor {
namespace hkbInternal {
struct hksInstruction;
struct lua_State;
namespace hks {
class CallStack;
}
}
uint8_t * hkbInternal_hks_Debugger_manageEntryPC_ctor(uint8_t *self,uint8_t *a1,uint8_t *a2);
namespace hkbInternal {
namespace hks {
class CallStack {
public:
    hkbInternal::hksInstruction const * getPC(hkbInternal::lua_State *, int) const;
};
}
}

uint8_t * hkbInternal_hks_Debugger_manageEntryPC_ctor(uint8_t *self,uint8_t *dbg,uint8_t *s)
{
    int v1;
    uint8_t *v2;

    v2 = (uint8_t *)0x0;
    if (*(int64_t *)(dbg + 8) == 0) {
        *(uint8_t **)self = dbg;
        v1 = (int)((*(int64_t *)(s + 0x28) - *(int64_t *)(s + 0x18)) / 0x18);
        if (v1 >= 0) {
            v2 = ((uint8_t *)(((hkbInternal::hks::CallStack *)((uint8_t *)(s + 0x18)))->getPC((hkbInternal::lua_State *)(s), v1)));
        }
        *(uint8_t **)(dbg + 8) = (v2 == (uint8_t *)0x0 ? (uint8_t *)0xffffffffffffffff : v2);
        return self;
    }
    *(uint64_t *)self = 0;
    return self;
}
}   // namespace ns_hkbInternal_hks_Debugger_manageEntryPC_ctor

// @f4 0x141a489d0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.h:848
namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_ctor {
namespace hkbInternal {

struct lua_State;

namespace hks {

// Chunked vector with its first chunk stored inline (layout modelled from the
// constructor; field names are descriptive).
template <class T, int N, int M>
class HksDynamicVector
{
public:
    struct Chunk
    {
        Chunk() : m_begin(m_data), m_next(0), m_prev(0) {}

        T m_data[N];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    HksDynamicVector(lua_State* s)
        : m_state(s), m_firstChunk(), m_numChunks(0), m_bufferCurrentPlace(0), m_used(0), m_chunkSize(0)
    {
        m_headChunk = &m_firstChunk;
        m_currentChunk = &m_firstChunk;
        m_bufferCurrentPlace = m_currentChunk->m_begin;
        m_chunkSize = N;
    }

    lua_State* m_state;                 // 0x00
    Chunk m_firstChunk;                 // 0x08
    Chunk* m_headChunk;
    Chunk* m_currentChunk;
    size_t m_numChunks;
    T* m_bufferCurrentPlace;
    unsigned int m_used;
    unsigned int m_chunkSize;
};

class CodeGenerator
{
public:
    class FunctionGenerationState
    {
    public:
        class TypeInfo
        {
        public:
            int m_type;
            int pad04;
            const void* m_proto;
            int m_flag;
            int pad14;
        };

        class ExpListEntry
        {
        public:
            ExpListEntry(lua_State* s);

            HksDynamicVector<TypeInfo, 4, 2> m_listTyping;          // 0x00
            int m_hasTypeConstraints;                               // 0xa8
            HksDynamicVector<TypeInfo, 4, 2> m_typeConstraints;     // 0xb0
        };
    };
};

// src: PC_PDB_2019 0x141a489d0
CodeGenerator::FunctionGenerationState::ExpListEntry::ExpListEntry(lua_State* s)
    : m_listTyping(s), m_hasTypeConstraints(0), m_typeConstraints(s)
{
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_ctor

// @f4 0x141a48a80  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:37
namespace ns_hkbInternal_hks_FrequencyProfiler_ctor {
struct FrequencyProfiler;

struct FrequencyProfiler
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

extern unsigned char hkbInternal_hks_FrequencyProfiler_vftable[];

FrequencyProfiler* hkbInternal_hks_FrequencyProfiler_ctor(FrequencyProfiler* apArg1, void* name)
{
    apArg1->m8 = name;
    apArg1->m10 = 0;
    apArg1->m0 = hkbInternal_hks_FrequencyProfiler_vftable;
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_FrequencyProfiler_ctor

// @f4 0x141a48aa0  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:156
namespace ns_hkbInternal_hks_GettableProfiler_ctor {
namespace hkbInternal {
namespace hks {

class IProfiler {
public:
    IProfiler(const char* name) : m_opcodeName(name) {}
    virtual ~IProfiler() {}
    const char* m_opcodeName;
};

class GettableProfiler : public IProfiler {
public:
    struct NodeC {
        uint64_t m_freq[14];
    };
    struct NodeB {
        NodeC* m_children[14];
        uint64_t m_mtFreq[14];
    };
    GettableProfiler(const char* name);
    virtual ~GettableProfiler() {}
    NodeB m_operandTypeFreq;
};

GettableProfiler::GettableProfiler(const char* name)
    : IProfiler(name)
{
    NodeB* operands = &m_operandTypeFreq;
    for (int i = 0; i < 14; ++i) {
        operands->m_children[i] = nullptr;
        operands->m_mtFreq[i] = 0;
    }
}

}
}
}   // namespace ns_hkbInternal_hks_GettableProfiler_ctor

// @f4 0x141a48ae0  Havok/script/vm/virtualmachine/kernel/instruction.h:217
struct Params
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
};

Params* hkbInternal_hks_HksOpcodeDesc_ctor(Params* out, uint32_t a, uint32_t b, uint32_t c,
                                uint32_t d, uint32_t e, uint64_t f, uint32_t g,
                                uint32_t h, uint32_t i)
{
    out->unk00 = a;
    out->unk04 = b;
    out->unk0c = d;
    out->unk08 = c;
    out->unk10 = e;
    out->unk18 = f;
    out->unk20 = g;
    out->unk24 = h;
    out->unk28 = i;
    return out;
}

// @f4 0x141a48b20  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:25
namespace ns_hkbInternal_hks_IProfiler_ctor {
struct IProfiler;

struct IProfiler
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char hkbInternal_hks_IProfiler_vftable[];

IProfiler* hkbInternal_hks_IProfiler_ctor(IProfiler* apArg1, void* name)
{
    apArg1->m8 = name;
    apArg1->m0 = hkbInternal_hks_IProfiler_vftable;
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_IProfiler_ctor

// @f4 0x141a48b40  Havok/script/vm/virtualmachine/string/InternString.h:124
namespace ns_hkbInternal_hks_InternString_ctor {
struct InternString;

struct InternString
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    unsigned char m14; // +0x14
};

void hkbInternal_hkss_stringCopy(void*, int, void*, void*);

InternString* hkbInternal_hks_InternString_ctor(InternString* apArg1, void* lengthbits, unsigned int hash, void* data)
{
    apArg1->m8 = lengthbits;
    apArg1->m10 = hash;
    hkbInternal_hkss_stringCopy(&apArg1->m14, 0x1e, data, data);
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_InternString_ctor

// @f4 0x141a48b70
namespace ns_hkbInternal_LuaPlus_KeyValue_ctor {
struct KeyValue
{
    uint8_t unk00[0x28];
    uint8_t unk28[0x28];
};

void hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(void* dest, void* src);

KeyValue* hkbInternal_LuaPlus_KeyValue_ctor(KeyValue* dest, KeyValue* src)
{
    hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(dest, src);
    hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(dest->unk28, src->unk28);
    return dest;
}
}   // namespace ns_hkbInternal_LuaPlus_KeyValue_ctor

// @f4 0x141a48c50  Havok/script/vm/luaplus/LuaTableIterator.h:27
namespace ns_hkbInternal_LuaPlus_LuaTableIterator_ctor {
struct LuaObject;
struct LuaTableIterator;

struct LuaObject
{
    void* m0; // +0x0
};

struct LuaTableIterator
{
    void* m_table_m_state; // +0x0
    uint8_t pad8[0x20];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    unsigned char m_finished; // +0x78
};

void hkbInternal_LuaPlus_LuaObject_ctor_LuaState(void*, void*);
void hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(void*, void*);
void hkbInternal_LuaPlus_LuaObject_AssignNil(void*, void*);
void hkbInternal_LuaPlus_LuaTableIterator_Next(void*);

void* hkbInternal_LuaPlus_LuaTableIterator_ctor(LuaTableIterator* apArg1, LuaObject* table)
{
    hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(apArg1, table);
    hkbInternal_LuaPlus_LuaObject_ctor_LuaState(&apArg1->m28, table->m0);
    hkbInternal_LuaPlus_LuaObject_ctor_LuaState(&apArg1->m50, table->m0);
    void* value = apArg1->m_table_m_state;
    apArg1->m_finished = 0;
    hkbInternal_LuaPlus_LuaObject_AssignNil(&apArg1->m28, value);
    hkbInternal_LuaPlus_LuaTableIterator_Next(apArg1);
    return apArg1;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaTableIterator_ctor

// @f4 0x141a49330  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:71
uint64_t * hkbInternal_hks_GettableProfiler_NodeC_ctor(uint64_t *self)
{
  int64_t value1;
  uint64_t *value2;

  value2 = self;
  for (value1 = 0xe; value1 != 0; value1 = value1 + -1) {
    *value2 = 0;
    value2 = value2 + 1;
  }
  return self;
}

// @f4 0x141a49350  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:214
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_ctor {
struct PreprocessorStateProxy;
struct CompilerStateInterface;

struct PreprocessorStateProxy
{
    void* m0; // +0x0
    void* m_state; // +0x8
    void* m_lexer; // +0x10
    void* m_internedSourceName; // +0x18
};

struct CompilerStateInterface
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void getCurrentLine();
    virtual void getSourceName();
    virtual void getLastLine();
    virtual void setLexer();
    virtual void getCurrentToken();
    virtual void* getLexer(void*, CompilerStateInterface*);
};

extern unsigned char hkbInternal_hks_Preprocessor_PreprocessorStateProxy_vftable[];

PreprocessorStateProxy* hkbInternal_hks_Preprocessor_PreprocessorStateProxy_ctor(PreprocessorStateProxy* apArg1, void* s, CompilerStateInterface* prevState)
{
    apArg1->m_state = s;
    apArg1->m_lexer = 0;
    apArg1->m_internedSourceName = 0;
    apArg1->m0 = hkbInternal_hks_Preprocessor_PreprocessorStateProxy_vftable;
    apArg1->m_lexer = prevState->getLexer(s, prevState);
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_ctor

// @f4 0x141a494e0  Havok/script/vm/virtualmachine/lib/lib-serialize.cpp:52
namespace ns_hkbInternal_hks_StringReader_ctor {
namespace hkbInternal {

struct lua_State;

const char* luaL_checklstring(lua_State* L, int narg, unsigned __int64* len);

namespace hks {

enum AllocTypes { HKS_MEMCAT_STRING_READER = 22 };   // type name from the callee symbol; enumerator named here, value from the call

void* getMemoryNoHeader(lua_State* L, unsigned __int64 size, AllocTypes type);

// Reads a chunk from a Lua string on top of the stack.  src: PC_PDB_2019
class StringReader {
public:
    StringReader(lua_State* L);

    char* m_data;
    unsigned __int64 m_dataSize;
    unsigned __int64 m_size;
    lua_State* m_state;
};

// src: PC_PDB_2019 0x141a494e0
StringReader::StringReader(lua_State* L)
{
    m_state = L;
    const char* str = luaL_checklstring(L, -1, &m_dataSize);
    m_size = m_dataSize;
    m_data = static_cast<char*>(getMemoryNoHeader(m_state, m_size, HKS_MEMCAT_STRING_READER));
    memcpy(m_data, str, m_size);
}

}   // namespace hks
}   // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StringReader_ctor

// @f4 0x141a49880  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:769
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_Method {
// src: PC_PDB_2019 0x141a49880

extern "C" void hkbInternal_hks_MemoryManager_release(void* self, void* ptr, unsigned long long size, uint32_t allocType);

struct LocalInfo {
    uint8_t unk00[0x10];
};

struct Chunk {
    uint8_t unk00[0x100];
    LocalInfo* data;
    Chunk* next;
    uint8_t unk110[0x8];
};

struct lua_State {
    uint8_t unk00[0x10];
    void* memoryManager;
};

struct LocalHksDynamicDestructVector {
    lua_State* context;
    uint8_t unk08[0x118];
    Chunk* firstChunk;
    uint8_t unk128[0x8];
    uint64_t count;
    LocalInfo* endPtr;
    uint8_t unk140[0x8];
};

extern "C" void hkbInternal_hks_HksDynamicDestructVector_dtor_Method(LocalHksDynamicDestructVector* self)
{
    if (self->count != 0) {
        Chunk* chunk = self->firstChunk;
        LocalInfo* cur = chunk->data;
        if (cur != nullptr) {
            do {
                std::atomic_signal_fence(std::memory_order_seq_cst);
                if (cur == chunk->data + 15) {
                    chunk = chunk->next;
                    if (chunk != nullptr) {
                        cur = chunk->data;
                    } else {
                        cur = nullptr;
                        chunk = nullptr;
                    }
                } else {
                    ++cur;
                }
            } while (cur != self->endPtr && cur != nullptr);
        }
    }

    Chunk* node = self->firstChunk->next;
    if (node != nullptr) {
        do {
            void* mm = self->context->memoryManager;
            Chunk* next = node->next;
            hkbInternal_hks_MemoryManager_release(mm, node, 0x118, hkbInternal::hks::Alloc_Dynamic_Buffer);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_Method

// @f4 0x141a49950  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:769
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_Preprocessor {
void hkbInternal_hks_MemoryManager_release(__int64, __int64, int, int);

void hkbInternal_hks_HksDynamicDestructVector_dtor_Preprocessor(__int64 obj)
{
    __int64 ptr;
    __int64 cursor;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 ptr6;
    __int64 ptr7;
    if (*(__int64*)(obj + 0x1990) != 0) {
        ptr = *(__int64*)(obj + 0x1980);
        cursor = *(__int64*)(ptr + 0x1960);
        if (cursor != 0) {
            again:
            ptr2 = *(__int64*)((char*)*(__int64*)(cursor + 0x620) + 0x608);
            if (ptr2 != 0) {
                do {
                    ptr3 = *(__int64*)cursor;
                    ptr4 = *(__int64*)(ptr2 + 0x608);
                    hkbInternal_hks_MemoryManager_release(*(__int64*)(ptr3 + 0x10), ptr2, 1560, hkbInternal::hks::Alloc_Dynamic_Buffer);
                    ptr2 = ptr4;
                } while (ptr4 != 0);
            }
            if (cursor == *(__int64*)(ptr + 0x1960) + 4872) {
                ptr = *(__int64*)(ptr + 0x1968);
                if (ptr != 0) {
                    cursor = *(__int64*)(ptr + 0x1960);
                    goto done;
                }
                cursor = 0;
                ptr = 0;
                goto done;
            }
            cursor += 1624;
            done:
            if (cursor != *(__int64*)(obj + 0x1998)) {
                if (cursor != 0) goto again;
            }
        }
    }
    ptr5 = *(__int64*)((char*)*(__int64*)(obj + 0x1980) + 0x1968);
    if (ptr5 != 0) {
        do {
            ptr6 = *(__int64*)obj;
            ptr7 = *(__int64*)(ptr5 + 0x1968);
            hkbInternal_hks_MemoryManager_release(*(__int64*)(ptr6 + 0x10), ptr5, 6520, hkbInternal::hks::Alloc_Dynamic_Buffer);
            ptr5 = ptr7;
        } while (ptr7 != 0);
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_Preprocessor

// @f4 0x141a49a80  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:769
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_BlockState {
// src: PC_PDB_2019 0x141a49880
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" void hkbInternal_hks_MemoryManager_release(void* self, void* ptr, unsigned long long size, uint32_t allocType);

struct BlockState {
    uint8_t unk00[0x10];
};

struct Chunk {
    uint8_t unk00[0x100];
    BlockState* data;
    Chunk* next;
    uint8_t unk110[0x8];
};

struct lua_State {
    uint8_t unk00[0x10];
    void* memoryManager;
};

struct LocalHksDynamicDestructVector {
    lua_State* context;
    uint8_t unk08[0x118];
    Chunk* firstChunk;
    uint8_t unk128[0x8];
    uint64_t count;
    BlockState* endPtr;
    uint8_t unk140[0x8];
};

// hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::BlockState,16,2>::~HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::BlockSt in the 2019 PC symbols; placeholder name kept (template: hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::BlockState,16,2>::~HksDynamicDestr)
extern "C" void hkbInternal_hks_HksDynamicDestructVector_dtor_BlockState(LocalHksDynamicDestructVector* self)
{
    if (self->count != 0) {
        Chunk* chunk = self->firstChunk;
        BlockState* cur = chunk->data;
        if (cur != nullptr) {
            do {
                std::atomic_signal_fence(std::memory_order_seq_cst);
                if (cur == chunk->data + 15) {
                    chunk = chunk->next;
                    if (chunk != nullptr) {
                        cur = chunk->data;
                    } else {
                        cur = nullptr;
                        chunk = nullptr;
                    }
                } else {
                    ++cur;
                }
            } while (cur != self->endPtr && cur != nullptr);
        }
    }

    Chunk* node = self->firstChunk->next;
    if (node != nullptr) {
        do {
            void* mm = self->context->memoryManager;
            Chunk* next = node->next;
            hkbInternal_hks_MemoryManager_release(mm, node, 0x118, hkbInternal::hks::Alloc_Dynamic_Buffer);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_BlockState

// @f4 0x141a49b50  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:769
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_ConstructorState {
struct lua_State {
    uint8_t pad0[0x10];
    void* m10;
};

struct Node {
    uint8_t pad0[0x440];
    void* m440;
    void* m448;
};

struct Outer {
    lua_State* m0;
    uint8_t pad8[0x458];
    Node* m460;
    uint8_t pad468[0x8];
    void* m470;
    void* m478;
};

void hkbInternal_hks_MemoryManager_release(void*, void*, int, int);

void hkbInternal_hks_HksDynamicDestructVector_dtor_ConstructorState(Outer* p)
{
    if (p->m470 != 0) {
        Node* n = p->m460;
        void* x = n->m440;
        if (x != 0) {
            do {
                if (x == (uint8_t*)n->m440 + 0x330) {
                    n = (Node*)n->m448;
                    if (n != 0) {
                        x = n->m440;
                    } else {
                        x = 0;
                        n = 0;
                    }
                } else {
                    x = (uint8_t*)x + 0x110;
                }
                std::atomic_signal_fence(std::memory_order_seq_cst);
                if (x == p->m478) break;
            } while (x != 0);
        }
    }
    Node* q = (Node*)(p->m460)->m448;
    while (q != 0) {
        lua_State* mgr = p->m0;
        void* next = q->m448;
        hkbInternal_hks_MemoryManager_release(mgr->m10, q, 0x458, 0x21);
        q = (Node*)next;
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_ConstructorState

// @f4 0x141a49c20  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:769
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_ExpDescription_4 {
namespace hkbInternal
{

namespace hks
{

enum AllocTypes // src: PC_PDB_2019 0x141a064d0
{
    AllocType_VectorBlock = 0x21 // src: reasoned from the allocation released here
};

class MemoryManager
{
public:
    void release(void* allocation, size_t size, AllocTypes type) throw(); // src: PC_PDB_2019 0x141a064d0
};

} // namespace hks

struct lua_State // src: PC_PDB_2019
{
    std::aligned_storage<16, 8>::type gcHeader; // src: reasoned from the state object header
    hks::MemoryManager* memoryManager; // src: reasoned from the block release call
};

namespace hks
{

class CodeGenerator
{
public:
    class ExpDescription // src: PC_PDB_2019 0x141a49c20
    {
        std::aligned_storage<112, 8>::type expression; // src: reasoned from the element stride
    };
};

template <class T, int BlockSize, int Growth>
class HksDynamicVector // src: PC_PDB_2019 0x141a4a550
{
protected:
    struct Block
    {
        typename std::aligned_storage<sizeof(T) * BlockSize, __alignof(T)>::type storage;
        T* data;
        Block* next;
        Block* previous;
    }; // src: reasoned from block traversal and allocation size

    // src: reasoned from the inline block and the active element range
    lua_State* state;
    Block inlineBlock;
    Block* head;
    Block* tail;
    size_t count;
    T* endItem;
    Block* endBlock;
};

template <class T, int BlockSize, int Growth>
class HksDynamicDestructVector : public HksDynamicVector<T, BlockSize, Growth>
{
public:
    ~HksDynamicDestructVector();
};

// src: PC_PDB_2019 0x141a49c20
template <>
HksDynamicDestructVector<CodeGenerator::ExpDescription, 4, 2>::~HksDynamicDestructVector()
{
    if (count)
    {
        CodeGenerator::ExpDescription* item = head->data;
        Block* current = head;
        while (item)
        {
            item->~ExpDescription();
            if (item == current->data + 3)
            {
                current = current->next;
                if (current)
                {
                    item = current->data;
                }
                else
                {
                    item = 0;
                    current = 0;
                }

                if (item == endItem)
                    break;
            }
            else if (++item == endItem)
            {
                break;
            }
        }
    }

    Block* block = head->next;
    while (block)
    {
        Block* next = block->next;
        state->memoryManager->release(block, sizeof(Block), AllocType_VectorBlock);
        block = next;
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_ExpDescription_4

// @f4 0x141a49cf0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:769
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_ExpDescription_8 {
namespace hkbInternal {
namespace hks {

// Chunk types of the script heap.
enum AllocTypes : __int32
{
    Alloc_Dynamic_Buffer = 0x21
};

// hkbInternal::hks::MemoryManager::release
void hkbInternal_hks_MemoryManager_release(void* memory, void* block, unsigned __int64 size, AllocTypes type);

struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

struct HksGlobal
{
    void* m_memory;
};

struct lua_State : ChunkHeader
{
    HksGlobal* m_global;
};

class CodeGenerator
{
public:
    // One row of the expression table; 0x70 bytes wide.
    class ExpDescription
    {
    public:
        unsigned __int64 m_storage[14];
    };
};

template <class T, int N, int M>
class HksDynamicVector
{
public:
    struct Node
    {
        unsigned __int64 m_bufferStorage[N * sizeof(T) / 8];
        T* m_buffer;
        Node* m_nextNode;
        Node* m_prevNode;
    };

    lua_State* m_state;
    Node m_stackNode;
    Node* m_firstNode;
    Node* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;
};

template <class T, int N, int M>
class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
{
public:
    ~HksDynamicDestructVector();
};

// src: PC_PDB_2019 0x141a49cf0
template <>
HksDynamicDestructVector<CodeGenerator::ExpDescription, 8, 2>::~HksDynamicDestructVector()
{
    typedef CodeGenerator::ExpDescription ExpDescription;

    if (this->m_bufferCurrentPlace != 0)
    {
        HksDynamicVector<ExpDescription, 8, 2>::Node* node = this->m_firstNode;
        ExpDescription* buffer = node->m_buffer;
        if (buffer != 0)
        {
            do
            {
                // Q14: keeps the end pointer read inside the loop, as the original does
                std::atomic_signal_fence(std::memory_order_seq_cst);
                if (buffer == node->m_buffer + 7)
                {
                    node = node->m_nextNode;
                    if (node != 0)
                    {
                        buffer = node->m_buffer;
                    }
                    else
                    {
                        buffer = 0;
                        node = 0;
                    }
                }
                else
                {
                    ++buffer;
                }
            }
            while (buffer != this->m_bufferNextPlace && buffer != 0);
        }
    }

    HksDynamicVector<ExpDescription, 8, 2>::Node* nextNode = this->m_firstNode->m_nextNode;
    while (nextNode != 0)
    {
        HksDynamicVector<ExpDescription, 8, 2>::Node* followingNode = nextNode->m_nextNode;
        hkbInternal_hks_MemoryManager_release(&this->m_state->m_global->m_memory, nextNode, sizeof(*nextNode), Alloc_Dynamic_Buffer);
        nextNode = followingNode;
    }
}

}
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_ExpDescription_8

// @f4 0x141a49dc0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:769
void hkbInternal_hks_MemoryManager_release(__int64, __int64, int, int);
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(__int64);

void hkbInternal_hks_HksDynamicDestructVector_dtor_ExpListEntry(__int64 obj)
{
    __int64 ptr;
    __int64 index;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    if (*(__int64*)(obj + 0x590) != 0) {
        ptr = *(__int64*)(obj + 0x580);
        index = *(__int64*)(ptr + 0x560);
        if (index != 0) {
            again:
            hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(index);
            if (index == *(__int64*)(ptr + 0x560) + 1032) {
                ptr = *(__int64*)(ptr + 0x568);
                if (ptr != 0) {
                    index = *(__int64*)(ptr + 0x560);
                    goto done;
                }
                index = 0;
                ptr = 0;
                goto done;
            }
            index += 344;
            done:
            if (index != *(__int64*)(obj + 0x598)) {
                if (index != 0) goto again;
            }
        }
    }
    ptr2 = *(__int64*)((char*)*(__int64*)(obj + 0x580) + 0x568);
    if (ptr2 != 0) {
        do {
            ptr3 = *(__int64*)obj;
            ptr4 = *(__int64*)(ptr2 + 0x568);
            hkbInternal_hks_MemoryManager_release(*(__int64*)(ptr3 + 0x10), ptr2, 1400, ::hkbInternal::hks::Alloc_Dynamic_Buffer);
            ptr2 = ptr4;
        } while (ptr4 != 0);
    }
}

// @f4 0x141a49ea0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:769
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_FunctionGenerationState_4 {
struct LocalNode;

struct Node {
    uint8_t unk00[0x7840];
    Node* unk7840;
    Node* unk7848;
};

struct lua_State {
    uint8_t unk00[0x10];
    void* unk10;
};

struct Root {
    lua_State* unk00;
    uint8_t unk08[0x7858];
    Node* unk7860;
    uint8_t unk7868[0x8];
    Node* unk7870;
    Node* unk7878;
};

void hkbInternal_hks_CodeGenerator_FunctionGenerationState_dtor(Node* node);
void hkbInternal_hks_MemoryManager_release(void*,LocalNode*,uint32_t,uint32_t);

void hkbInternal_hks_HksDynamicDestructVector_dtor_FunctionGenerationState_4(Root* root)
{
    if (root->unk7870) {
        Node* container = root->unk7860;
        Node* node = container->unk7840;
        while (node) {
            hkbInternal_hks_CodeGenerator_FunctionGenerationState_dtor(node);
            Node* current = container->unk7840;
            if (node == (Node*)((uint8_t*)current + 0x5a30)) {
                container = container->unk7848;
                if (container)
                    node = container->unk7840;
                else {
                    node = 0;
                    container = 0;
                }
            } else {
                node = (Node*)((uint8_t*)node + 0x1e10);
            }
            if (node == root->unk7878)
                break;
            if (!node)
                break;
        }
    }

    Node* node = root->unk7860->unk7848;
    while (node) {
        Node* next = node->unk7848;
        hkbInternal_hks_MemoryManager_release(root->unk00->unk10, (LocalNode*)node, 0x7858, 0x21);
        node = next;
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_FunctionGenerationState_4

// @f4 0x141a49f80  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:769
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_LoopState {

namespace hkbInternal { namespace hks {
enum AllocTypes { AllocType_21 = 0x21 };
class MemoryManager { public: void release(void*, unsigned __int64, AllocTypes); };
struct LoopState { unsigned char pad0[0x18]; };
struct Block { unsigned char pad0[0x60]; LoopState* data; Block* next; unsigned char pad70[8]; };
struct Owner { unsigned char pad0[0x10]; MemoryManager* manager; };
struct Vector { Owner* owner; unsigned char pad8[0x78]; Block* blocks; unsigned char pad88[8]; unsigned __int64 size; LoopState* end; };
}}

// src: PC_PDB_2019 0x141a49f80
void hkbInternal_hks_HksDynamicDestructVector_dtor_LoopState(hkbInternal::hks::Vector* self)
{
    if (self->size != 0) {
        hkbInternal::hks::LoopState* current = self->blocks->data;
        hkbInternal::hks::Block* block = self->blocks;
        do {
            if (current == 0)
                break;
            if (current == block->data + 3) {
                block = block->next;
                if (block != 0) {
                    current = block->data;
                } else {
                    current = 0;
                    block = 0;
                }
            } else {
                current = current + 1;
            }
        } while (current != self->end && current != 0);
    }
    hkbInternal::hks::Block* blockToFree = self->blocks->next;
    if (blockToFree != 0) {
        do {
            hkbInternal::hks::Block* next = blockToFree->next;
            self->owner->manager->release(blockToFree, sizeof(hkbInternal::hks::Block), hkbInternal::hks::AllocType_21);
            blockToFree = next;
        } while (blockToFree != 0);
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_LoopState

// @f4 0x141a4a020  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:769
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_UpvalueDescription {
void hkbInternal_hks_MemoryManager_release(__int64, __int64, int, int);

void hkbInternal_hks_HksDynamicDestructVector_dtor_UpvalueDescription(__int64 self)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    unsigned int v1012;
    __int64 v1013;
    unsigned int v1014;
    v1003 = (__int64)((__int64)(self));
    if ((__int64)*(__int64*)((char*)((__int64)(self)) + 176) != (__int64)0) {
        v1004 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 160));
        v1005 = (__int64)(*(__int64*)((char*)(v1004) + 128));
        if (v1005 != (__int64)0) {
            LocalL:;
            v1006 = (__int64)(*(__int64*)((char*)(v1004) + 128));
            v1007 = (__int64)(v1006 + (__int64)112);
            if (v1005 == v1007) {
                v1004 = (__int64)(*(__int64*)((char*)(v1004) + 136));
                if (v1004 != (__int64)0) {
                    v1005 = (__int64)(*(__int64*)((char*)(v1004) + 128));
                    goto LCopy;
                }
                std::atomic_signal_fence(std::memory_order_seq_cst);
                v1005 = (unsigned int)((unsigned int)0);
                v1004 = (unsigned int)((unsigned int)0);
                goto LCopy;
            }
            v1005 = (__int64)(v1005 + (__int64)16);
            LCopy:;
            if (v1005 != (__int64)*(__int64*)((char*)(v1003) + 184)) {
                if (v1005 != (__int64)0) goto LocalL;
            }
        }
    }
    v1008 = (__int64)(*(__int64*)((char*)(v1003) + 160));
    v1009 = (__int64)(*(__int64*)((char*)(v1008) + 136));
    if (v1009 != (__int64)0) {
        do {
            v1010 = (__int64)(*(__int64*)((char*)(v1003)));
            v1011 = (__int64)(*(__int64*)((char*)(v1009) + 136));
            v1012 = (unsigned int)((int)33);
            v1013 = (__int64)(*(__int64*)((char*)(v1010) + 16));
            v1014 = (unsigned int)(v1012 + (unsigned int)119);
            hkbInternal_hks_MemoryManager_release((__int64)(v1013), (__int64)(v1009), (int)((int)(v1014)), (int)((int)(v1012)));
            v1009 = (__int64)(v1011);
        } while (v1011 != (__int64)0);
    }
    return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_UpvalueDescription

// @f4 0x141a4a0e0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_short_16_2_dtor {
// src: PC_PDB_2019 0x141a4a0e0

namespace hkbInternal
{

namespace hks
{

// The allocator type the script vectors are handed back with.
enum AllocTypes
{
    ALLOC_TYPE_VECTOR_NODE = 0x21
};

class MemoryManager
{
public:
    void release(void* pMemory, size_t uiSize, AllocTypes eType);
};

}

// The script VM state. Its memory manager is the allocator every script object is freed through.
class lua_State
{
public:
    void* m_unk00;                        // 0x00
    void* m_unk08;                        // 0x08
    hks::MemoryManager* m_memoryManager;  // 0x10
};

namespace hks
{

// A vector that keeps its first elements in the object and grows through a chain of heap nodes.
template <typename T, int STACK_SIZE, int GROWTH>
class HksDynamicVector
{
public:
    // One link of the growth chain: an element block and the next link.
    struct Node
    {
        T* m_bufferCurrentPlace;     // 0x00
        T* m_bufferNextPlace;        // 0x08
        unsigned int m_size;         // 0x10
        unsigned int m_storageSize;  // 0x14
        void* m_unk18;               // 0x18
        void* m_unk20;               // 0x20
        Node* m_next;                // 0x28
        T m_stackBuffer[4];          // 0x30
    };

    ~HksDynamicVector();

    lua_State* m_state;         // 0x00
    Node m_stackNode;           // 0x08
    Node* m_firstNode;          // 0x40
    Node* m_currentNode;        // 0x48
    T* m_bufferCurrentPlace;    // 0x50
    T* m_bufferNextPlace;       // 0x58
    unsigned int m_size;        // 0x60
    unsigned int m_storageSize; // 0x64
};

// The growth nodes after the head were taken from the memory manager; the head node is not given
// back here, so the destructor starts at m_firstNode->m_next and walks the chain.
template <typename T, int STACK_SIZE, int GROWTH>
HksDynamicVector<T, STACK_SIZE, GROWTH>::~HksDynamicVector()
{
    Node* pNode = m_firstNode->m_next;
    while (pNode)
    {
        Node* pNext = pNode->m_next;
        m_state->m_memoryManager->release(pNode, sizeof(Node), ALLOC_TYPE_VECTOR_NODE);
        pNode = pNext;
    }
}

template class HksDynamicVector<unsigned short, 16, 2>;

}

}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_short_16_2_dtor

// @f4 0x141a4a130  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_dtor(int64_t *self)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(self[0x84] + 0x408);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x408);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*self + 0x10)), (uint64_t)(value2), (uint64_t)(0x418), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}

// @f4 0x141a4a1a0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_dtor {
struct Node
{
    uint8_t unk00[0x48];
    Node* next;
};

struct lua_State
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct Root
{
    lua_State* unk00;
    uint8_t unk08[0x58];
    Node* unk60;
};

void hkbInternal_hks_MemoryManager_release(void* target, Node* node, uint32_t arg3, uint32_t arg4);

void hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_dtor(Root* root)
{
    Node* node = root->unk60->next;
    if (node == 0)
        return;
    do
    {
        Node* next = node->next;
        hkbInternal_hks_MemoryManager_release(root->unk00->unk10, node, 0x58, 0x21);
        node = next;
    } while (node != 0);
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_dtor

// @f4 0x141a4a1f0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_Action {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_Action(int64_t *self)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(self[0xc4] + 0x608);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x608);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*self + 0x10)), (uint64_t)(value2), (uint64_t)(0x618), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_Action

// @f4 0x141a4a260  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_dtor(int64_t *self)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(self[0x44] + 0x208);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x208);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*self + 0x10)), (uint64_t)(value2), (uint64_t)(0x218), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}

// @f4 0x141a4a2d0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_Method {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_Method(int64_t *self)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(self[0x24] + 0x108);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x108);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*self + 0x10)), (uint64_t)(value2), (uint64_t)(0x118), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_Method

// @f4 0x141a4a340  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_NamePart {
struct Node;

struct LocalNode
{
    uint8_t unk00[0x48];
    LocalNode* next;
};

struct lua_State
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct Root
{
    lua_State* unk00;
    uint8_t unk08[0x58];
    LocalNode* unk60;
};
void hkbInternal_hks_MemoryManager_release(void*,Node*,uint32_t,uint32_t);

void hkbInternal_hks_HksDynamicVector_dtor_NamePart(Root* root)
{
    LocalNode* node = root->unk60->next;
    if (node == 0)
        return;
    do
    {
        LocalNode* next = node->next;
        hkbInternal_hks_MemoryManager_release(root->unk00->unk10, (Node*)node, 0x58, 0x21);
        node = next;
    } while (node != 0);
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_NamePart

// @f4 0x141a4a390  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_Statement(int64_t *self)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(self[0x330] + 0x1968);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x1968);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*self + 0x10)), (uint64_t)(value2), (uint64_t)(0x1978), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}

// @f4 0x141a4a400  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_hksInstruction_256_2_dtor {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_hkbInternal_hksInstruction_256_2_dtor(int64_t *self)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(self[0x84] + 0x408);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x408);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*self + 0x10)), (uint64_t)(value2), (uint64_t)(0x418), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_hksInstruction_256_2_dtor

// @f4 0x141a4a470  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_BlockState(int64_t *self)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(self[0x24] + 0x108);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x108);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*self + 0x10)), (uint64_t)(value2), (uint64_t)(0x118), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}

// @f4 0x141a4a4e0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_ConstructorState {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_ConstructorState(int64_t *self)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(self[0x8c] + 0x448);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x448);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*self + 0x10)), (uint64_t)(value2), (uint64_t)(0x458), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_ConstructorState

// @f4 0x141a4a550  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_ExpDescription_4(int64_t *self)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(self[0x3c] + 0x1c8);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x1c8);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*self + 0x10)), (uint64_t)(value2), (uint64_t)(0x1d8), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}

// @f4 0x141a4a5c0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_ExpDescription_8 {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_ExpDescription_8(int64_t *self)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(self[0x74] + 0x388);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x388);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*self + 0x10)), (uint64_t)(value2), (uint64_t)(0x398), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_ExpDescription_8

// @f4 0x141a4a630  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_ExpListEntry(int64_t *self)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(self[0xb0] + 0x568);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x568);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*self + 0x10)), (uint64_t)(value2), (uint64_t)(0x578), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}

// @f4 0x141a4a6a0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_FunctionGenerationState_4 {
namespace hkbInternal {
namespace hks {
enum AllocTypes { kAllocCodeGen = 0x21 };
class MemoryManager {
public:
    void release(void* p, size_t size, AllocTypes type);
};
}
struct lua_State {
    uint64_t unk00;
    uint64_t unk08;
    hks::MemoryManager* m_memory;   // 10
};
namespace hks {
class CodeGenerator { public: class FunctionGenerationState { public: uint8_t data[0x1e12]; }; };
template <class T, int N, int M>
class HksDynamicVector {
public:
    struct Block {
        uint8_t m_data[0x7848];
        Block* m_next;     // 7848
        uint64_t m_count;  // 7850
    };
    ~HksDynamicVector();
    lua_State* m_state;    // 00
    Block m_first;         // 08
    Block* m_head;         // 7860
};
}
}

using namespace hkbInternal::hks;
typedef HksDynamicVector<CodeGenerator::FunctionGenerationState, 4, 4> FGSVector;

// src: PC_PDB_2019 0x141a4a6a0
template <>
FGSVector::~HksDynamicVector() {
    Block* pBlock = m_head->m_next;
    while (pBlock) {
        Block* pNext = pBlock->m_next;
        m_state->m_memory->release(pBlock, sizeof(Block), kAllocCodeGen);
        pBlock = pNext;
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_FunctionGenerationState_4

// @f4 0x141a4a710  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_LoopState {
namespace hkbInternal {
namespace hks {
enum AllocTypes { kAllocCodeGen = 0x21 };
class MemoryManager {
public:
    void release(void* p, size_t size, AllocTypes type);
};
}
struct lua_State {
    uint64_t unk00;
    uint64_t unk08;
    hks::MemoryManager* m_memory;   // 10
};
namespace hks {
class CodeGenerator { public: class LoopState { public: uint8_t data[0x1a]; }; };
template <class T, int N, int M>
class HksDynamicVector {
public:
    struct Block {
        uint8_t m_data[0x68];
        Block* m_next;     // 68
        uint64_t m_count;  // 70
    };
    ~HksDynamicVector();
    lua_State* m_state;    // 00
    Block m_first;         // 08
    Block* m_head;         // 80
};
}
}

using namespace hkbInternal::hks;
typedef HksDynamicVector<CodeGenerator::LoopState, 4, 2> FGSVector;

// src: PC_PDB_2019 0x141a4a710
template <>
FGSVector::~HksDynamicVector() {
    Block* pBlock = m_head->m_next;
    while (pBlock) {
        Block* pNext = pBlock->m_next;
        m_state->m_memory->release(pBlock, sizeof(Block), kAllocCodeGen);
        pBlock = pNext;
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_LoopState

// @f4 0x141a4a760  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_FunctionGenerationState_TypeInfo {
// src: PC_PDB_2019 0x141a4a760
namespace hkbInternal {
namespace hks {
enum AllocTypes { AT_Dummy };
struct MemoryManager { void release(void* p, unsigned long long size, AllocTypes t); };
}
struct lua_State { char pad[0x10]; hks::MemoryManager* m_global; };
namespace hks {
struct Node { char pad[0x68]; Node* next; };
struct Vec {
  lua_State* m_state;
  char pad[0x78];
  Node* m_firstNode;
};
void hkbInternal_hks_HksDynamicVector_dtor_FunctionGenerationState_TypeInfo_4(Vec* self)
{
  Node* n = self->m_firstNode->next;
  while (n) {
    Node* next = n->next;
    self->m_state->m_global->release(n, 0x78, (AllocTypes)0x21);
    n = next;
  }
}
}
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_FunctionGenerationState_TypeInfo

// @f4 0x141a4a7b0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_TypeInfo_16 {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_FunctionGenerationState_TypeInfo_16(int64_t *self)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(self[0x34] + 0x188);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x188);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*self + 0x10)), (uint64_t)(value2), (uint64_t)(0x198), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_TypeInfo_16

// @f4 0x141a4a820  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:338
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_UpvalueDescription {
struct Node;

struct LocalNode
{
    uint8_t unk00[0x88];
    LocalNode* next;
};

struct Owner
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct Root
{
    uint8_t unk00[0xA0];
    LocalNode* unkA0;
};
void hkbInternal_hks_MemoryManager_release(void*,Node*,uint32_t,uint32_t);

void hkbInternal_hks_HksDynamicVector_dtor_UpvalueDescription(Root* root)
{
    LocalNode* node = root->unkA0->next;
    while (node != 0)
    {
        void* target = (*(Owner**)root)->unk10;
        LocalNode* next = node->next;
        int r9d = 0x21;
        int r8d = r9d + 0x77;
        hkbInternal_hks_MemoryManager_release(target, (Node*)node, r8d, r9d);
        node = next;
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_UpvalueDescription

// @f4 0x141a4a940
namespace ns_hkbInternal_hks_CompilerFuncObject_dtor {
struct CompilerFuncObject;

struct CompilerFuncObject
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    uint8_t pad38[0x20];
    unsigned char m58; // +0x58
    uint8_t pad59[0x8f];
    unsigned char me8; // +0xe8
    uint8_t pade9[0x931f];
    unsigned char m9408; // +0x9408
};

extern unsigned char hkbInternal_hks_CompilerStateInterface_vftable[];
void hkbInternal_hks_HksCharacterBuffer_dtor(void*);
void hkbInternal_hks_CodeGenerator_dtor(void*);
void hkbInternal_hks_Preprocessor_dtor(void*);

void* hkbInternal_hks_CompilerFuncObject_dtor(CompilerFuncObject* apArg1)
{
    hkbInternal_hks_Preprocessor_dtor(&apArg1->m9408);
    hkbInternal_hks_CodeGenerator_dtor(&apArg1->me8);
    hkbInternal_hks_HksCharacterBuffer_dtor(&apArg1->m58);
    apArg1->m30 = hkbInternal_hks_CompilerStateInterface_vftable;
    return hkbInternal_hks_CompilerStateInterface_vftable;
}
}   // namespace ns_hkbInternal_hks_CompilerFuncObject_dtor

// @f4 0x141a4a9e0
namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ExpListEntry;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct ExpListEntry
{
    ~ExpListEntry();
    Object7* m_listTyping_m_state; // +0x0
    uint8_t pad8[0x78];
    Object5* m_listTyping_m_firstNode; // +0x80
    uint8_t pad88[0x28];
    Object4* m_typeConstraints_m_state; // +0xb0
    uint8_t padb8[0x78];
    Object2* m_typeConstraints_m_firstNode; // +0x130
};

struct Object2
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

struct Object3
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object5
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

struct Object6
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

struct Object7
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkbInternal_hks_MemoryManager_release(void*, void*, int, int);

// src: PC_PDB_2019 0x141a4a9e0
ExpListEntry::~ExpListEntry()
{
    if (this->m_typeConstraints_m_firstNode->m68 != 0)
    {
        void* value2 = this->m_typeConstraints_m_firstNode->m68;
        Object3* cur = (Object3*)value2;
        void* value4;
        do
        {
            value4 = cur->m68;
            hkbInternal_hks_MemoryManager_release(this->m_typeConstraints_m_state->m10, cur, 0x21 + 0x57, 0x21);
            cur = (Object3*)value4;
        } while (cur != 0);
    }
    if (this->m_listTyping_m_firstNode->m68 != 0)
    {
        void* value5 = this->m_listTyping_m_firstNode->m68;
        Object6* cur2 = (Object6*)value5;
        void* value8;
        do
        {
            value8 = cur2->m68;
            hkbInternal_hks_MemoryManager_release(this->m_listTyping_m_state->m10, cur2, 0x21 + 0x57, 0x21);
            cur2 = (Object6*)value8;
        } while (cur2 != 0);
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor

// @f4 0x141a4aaa0
namespace ns_hkbInternal_LuaPlus_KeyValue_dtor {
struct KeyValue;

struct KeyValue
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void hkbInternal_LuaPlus_LuaObject_dtor(void*);

void hkbInternal_LuaPlus_KeyValue_dtor(KeyValue* apArg1)
{
    hkbInternal_LuaPlus_LuaObject_dtor(&apArg1->m28);
    hkbInternal_LuaPlus_LuaObject_dtor(apArg1);
}
}   // namespace ns_hkbInternal_LuaPlus_KeyValue_dtor

// @f4 0x141a4ab20  Havok/script/vm/luaplus/LuaTableIterator.h:31
namespace ns_hkbInternal_LuaPlus_LuaTableIterator_dtor {
struct LuaTableIterator;

struct LuaTableIterator
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
};

void hkbInternal_LuaPlus_LuaObject_dtor(void*);

void hkbInternal_LuaPlus_LuaTableIterator_dtor(LuaTableIterator* apArg1)
{
    hkbInternal_LuaPlus_LuaObject_dtor(&apArg1->m50);
    hkbInternal_LuaPlus_LuaObject_dtor(&apArg1->m28);
    hkbInternal_LuaPlus_LuaObject_dtor(apArg1);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaTableIterator_dtor

// @f4 0x141a4aba0  Havok/script/vm/virtualmachine/memoryutils.h:138
namespace ns_hkbInternal_hks_StringPinner_dtor {
namespace hkbInternal {
struct lua_State;
namespace hks {
struct GenericChunkHeader {
  unsigned long long m_flags;
};
struct ChunkHeader : GenericChunkHeader {
  ChunkHeader *m_next;
};
struct InternString : GenericChunkHeader {
  static const unsigned long long STATIC_BIT_MASK = 1ULL << 63;
  static const unsigned long long COMPILER_BIT_MASK = 1ULL << 62;
  unsigned long long m_lengthbits;
  unsigned m_hash;
  char m_data[30];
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
class StringPinner {
  struct Node {
    InternString *m_strings[32];
    Node *m_prev;
  };
  lua_State *m_state;
  StringPinner *m_prev;
  InternString **m_nextStringsPlace;
  Node m_firstNode;
  Node *m_currentNode;

  void unpin(InternString *const &slot) {
    slot->m_lengthbits &= ~InternString::COMPILER_BIT_MASK;
    InternString *string = slot;
    if (m_state->m_global->m_collector.isSweeping() &&
        !(string->m_lengthbits & InternString::STATIC_BIT_MASK))
      string->m_flags |= 1;
  }
  Node *releaseNode(Node *node) {
    Node *previous = node->m_prev;
    if (previous)
      m_state->m_global->m_memory.release(node, sizeof(Node), StringPinnerNode);
    return previous;
  }

public:
  ~StringPinner();
};

// src: PC_PDB_2019 0x141a4aba0
StringPinner::~StringPinner() {
  // The empty range has a sentinel one slot before the first string.
  // Keep that sentinel as an address and form a pointer only for occupied
  // slots.
  const size_t slotSize = sizeof(InternString *);
  for (uintptr_t slot =
           reinterpret_cast<uintptr_t>(m_nextStringsPlace) - slotSize;
       slot >= reinterpret_cast<uintptr_t>(m_currentNode->m_strings);
       slot -= slotSize)
    unpin(*reinterpret_cast<InternString **>(slot));
  Node *node = releaseNode(m_currentNode);
  while (node) {
    for (InternString **slot = node->m_strings; slot < node->m_strings + 32;
         ++slot)
      unpin(*slot);
    node = releaseNode(node);
  }
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StringPinner_dtor

// @f4 0x141a4ad60
struct View {
    uint64_t data;
    uint64_t unk08;
    uint64_t begin;
    uint64_t end;

    View& operator=(const View& other)
    {
        if (this != &other)
        {
            if (other.end >= other.begin)
                end = begin - other.begin + other.end;
            else
                end = begin - 1;
            data = other.data;
            unk08 = other.unk08;
        }
        return *this;
    }
};

struct CopyObject {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
    View view;
    uint32_t unk60;
    uint32_t unk64;
    uint64_t unk68;
};

CopyObject* hkbInternal_hks_CodeGenerator_ExpDescription_operator_assign(CopyObject* dest, const CopyObject* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;
    dest->unk18 = src->unk18;
    dest->unk20 = src->unk20;
    dest->unk28 = src->unk28;
    dest->unk30 = src->unk30;
    dest->unk38 = src->unk38;
    dest->unk3c = src->unk3c;
    dest->view = src->view;
    dest->unk60 = src->unk60;
    dest->unk68 = src->unk68;
    return dest;
}

// @f4 0x141a4ae00  Havok/script/vm/virtualmachine/compiler/CompilerLexer.h:134
// Compare the token's leading integer identifier to the supplied value.
bool hkbInternal_hks_CompilerToken_operator_eq(const int* token, int other)
{
    return *token == other;
}

// @f4 0x141a4ae10  Havok/script/vm/luaplus/LuaObject.inl:83
namespace ns_hkbInternal_LuaPlus_LuaObject_operator_eq {
struct Object;

struct Object
{
    void* m0; // +0x0
};

int hkbInternal_LuaPlus_LuaState_Equal(void*, void*, void*);

bool hkbInternal_LuaPlus_LuaObject_operator_eq(Object* apArg1, void* right)
{
    return ((hkbInternal_LuaPlus_LuaState_Equal(apArg1->m0, apArg1, right)) != 0);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_operator_eq

// @f4 0x141a4ae90  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:553
namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_Action {
// src: PC_PDB_2019 0x141a4ae90
namespace hkbInternal {
namespace hks {
struct Action { char pad[0x30]; };
struct Node { char buf[0x600]; Action* data; Node* next; };
struct Vec {
  void* m_state;
  char pad[0x618];
  Node* m_firstNode;
  Node* m_currentNode;
  char pad3[0x10];
  unsigned int m_size;
};
Action& hkbInternal_hks_HksDynamicVector_operator_index_Action(const Vec* self, unsigned int index)
{
  unsigned int blk = index >> 5;
  unsigned int idx = index & 0x1f;
  if ((self->m_size >> 5) == blk)
    return self->m_currentNode->data[idx];
  Node* n = self->m_firstNode;
  if (blk) {
    unsigned long long i = blk;
    do { n = n->next; } while (--i);
  }
  return n->data[idx];
}
}
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_Action

// @f4 0x141a4aef0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:553
namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_HksObject {
namespace hkbInternal {
struct HksObject { uint64_t m_type; void* m_value; };
namespace hks {
template <class T, unsigned N, unsigned M>
class HksDynamicVector {
public:
    struct Page {
        T m_storage[N];   // 000
        T* m_data;        // 200
        Page* m_next;     // 208
    };
    T& operator[](unsigned index) const;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    Page* m_firstPage;   // 220
    Page* m_lastPage;    // 228
    uint64_t unk230;
    uint64_t unk238;
    unsigned m_size;     // 240
};
}}

using namespace hkbInternal;
using namespace hkbInternal::hks;

// src: PC_PDB_2019 0x141a4aef0
template <>
HksObject& HksDynamicVector<HksObject, 32, 2>::operator[](unsigned index) const {
    unsigned pageIndex = index / 32;
    unsigned offset = index % 32;
    if (m_size / 32 == pageIndex)
        return m_lastPage->m_data[offset];
    Page* page = m_firstPage;
    for (unsigned i = 0; i < pageIndex; ++i)
        page = page->m_next;
    return page->m_data[offset];
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_HksObject

// @f4 0x141a4af50  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:553
namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_Method {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal { namespace hks {

namespace Method {
struct LocalInfo
{
    uint8_t unknown000[0x10];
};
}

struct DynamicVectorBlock
{
    uint8_t unknown000[0x100];
    Method::LocalInfo* data;
    DynamicVectorBlock* next;
};

class HksDynamicVector
{
public:
    Method::LocalInfo& hkbInternal_hks_HksDynamicVector_operator_index_Method(uint32_t index) const;

    uint8_t unknown000[0x120];
    DynamicVectorBlock* largeBlock;
    DynamicVectorBlock* smallBlock;
    uint8_t unknown130[0x10];
    uint32_t capacity;
};

Method::LocalInfo& HksDynamicVector::hkbInternal_hks_HksDynamicVector_operator_index_Method(uint32_t index) const
{
    uint32_t blockIndex = index >> 4;
    uint32_t smallIndex = index & 0xf;
    if ((capacity >> 4) == blockIndex)
    {
        return smallBlock->data[smallIndex];
    }
    DynamicVectorBlock* block = largeBlock;
    if (blockIndex != 0)
    {
        uint64_t steps = blockIndex;
        do
        {
            block = block->next;
        } while (--steps != 0);
    }
    return block->data[smallIndex];
}

} }
}   // namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_Method

// @f4 0x141a4afb0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:553
namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_Statement {
// src: PC_PDB_2019 0x141a4afb0
namespace hkbInternal {
namespace hks {
struct Statement { char pad[0x658]; };
struct Node { char buf[0x1960]; Statement* data; Node* next; };
struct Vec {
  void* m_state;
  char pad[0x1978];
  Node* m_firstNode;
  Node* m_currentNode;
  char pad3[0x10];
  unsigned int m_size;
};
Statement& hkbInternal_hks_HksDynamicVector_operator_index_Statement(const Vec* self, unsigned int index)
{
  unsigned int blk = index >> 2;
  unsigned int idx = index & 3;
  if ((self->m_size >> 2) == blk)
    return self->m_currentNode->data[idx];
  Node* n = self->m_firstNode;
  if (blk) {
    unsigned long long i = blk;
    do { n = n->next; } while (--i);
  }
  return n->data[idx];
}
}
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_Statement

// @f4 0x141a4b010  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:553
namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_hksInstruction {
// src: PC_PDB_2019 0x141a4b010
namespace hkbInternal {
struct hksInstruction { unsigned int code; };
namespace hks {
struct Node { hksInstruction buf[256]; hksInstruction* data; Node* next; };
struct Vec {
  void* m_state;
  char pad[0x418];
  Node* m_firstNode;
  Node* m_currentNode;
  char pad3[0x10];
  unsigned int m_size;
};
hksInstruction& hkbInternal_hks_HksDynamicVector_operator_index_hksInstruction(const Vec* self, unsigned int index)
{
  unsigned int blk = index >> 8;
  unsigned int idx = index & 0xff;
  if ((self->m_size >> 8) == blk)
    return self->m_currentNode->data[idx];
  Node* n = self->m_firstNode;
  if (blk) {
    unsigned long long i = blk;
    do { n = n->next; } while (--i);
  }
  return n->data[idx];
}
}
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_hksInstruction

// @f4 0x141a4b070  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:553
namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_CodeGenerator_FunctionGenerationState {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class FunctionGenerationState
{
public:
    uint8_t unknown000[0x1e10];
};

struct DynamicVector
{
    uint8_t unknown000[0x7840];
    FunctionGenerationState* data;
    DynamicVector* next;
    uint8_t unknown850[0x10];
    DynamicVector* firstPage;
    DynamicVector* inlinePage;
    uint8_t unknown870[0x10];
    uint32_t count;
};

FunctionGenerationState& hkbInternal_hks_HksDynamicVector_operator_index_CodeGenerator(const DynamicVector* object, uint32_t index)
{
    uint32_t pageIndex = index >> 2;
    uint32_t elementIndex = index & 3;
    if ((object->count >> 2) == pageIndex)
    {
        DynamicVector* page = object->inlinePage;
        return page->data[elementIndex];
    }
    DynamicVector* page = object->firstPage;
    if (pageIndex != 0)
    {
        uint64_t remaining = pageIndex;
        do
        {
            page = page->next;
        } while (--remaining != 0);
    }
    return page->data[elementIndex];
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_CodeGenerator_FunctionGenerationState

// @f4 0x141a4b0d0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:553
namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_TypeInfo {
// src: PC_PDB_2019 0x141a4b0d0
// Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp: element access of the chunked vector. Elements live in
// nodes of NodeSize items; the current (last) node is reached directly, others by walking from the first node.

namespace hkbInternal
{
    struct lua_State;
    enum HksObjectType { };

namespace hks
{
    struct StructProto;

    template <typename T, unsigned int NodeSize, unsigned int Growth>
    class HksDynamicVector
    {
    public:
        struct Node
        {
            T m_storage[NodeSize];      // 0x000
            T* m_data;                  // 0x180
            Node* m_next;               // 0x188
            Node* m_prev;               // 0x190
        };

        T& operator[](unsigned int index) const;

        lua_State* m_state;             // 0x000
        Node m_stackNode;               // 0x008
        Node* m_firstNode;              // 0x1a0
        Node* m_currentNode;            // 0x1a8
        T* m_bufferCurrentPlace;        // 0x1b0
        T* m_bufferNextPlace;           // 0x1b8
        unsigned int m_size;            // 0x1c0
        unsigned int m_storageSize;     // 0x1c4
    };

    template <typename T, unsigned int NodeSize, unsigned int Growth>
    T& HksDynamicVector<T, NodeSize, Growth>::operator[](unsigned int index) const
    {
        unsigned int nodeIndex = index / NodeSize;
        unsigned int offset = index % NodeSize;
        if (m_size / NodeSize == nodeIndex)
        {
            return m_currentNode->m_data[offset];
        }
        Node* node = m_firstNode;
        for (unsigned int i = 0; i < nodeIndex; ++i)
        {
            node = node->m_next;
        }
        return node->m_data[offset];
    }

    class CodeGenerator
    {
    public:
        class FunctionGenerationState
        {
        public:
            class TypeInfo
            {
            public:
                HksObjectType m_type;           // 0x00
                const StructProto* m_proto;     // 0x08
                int m_isStaticType;             // 0x10
            };
        };
    };

    template class HksDynamicVector<CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>;
}
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_TypeInfo

// @f4 0x141a4b130  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:153
int64_t hkbInternal_hks_HksStaticVector_operator_index(int64_t self,uint64_t index)
{
  return *(int64_t *)(self + 0x168) + (index & 0xffffffff) * 0x18;
}

// @f4 0x141a4b150  Havok/script/vm/luaplus/LuaTableIterator.h:79
struct Obj
{
    char pad[120];
    unsigned char f;
    unsigned char hkbInternal_LuaPlus_LuaTableIterator_operator_cast_bool();
};

unsigned char Obj::hkbInternal_LuaPlus_LuaTableIterator_operator_cast_bool()
{
    return f;
}

// @f4 0x141a4b160  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:494
namespace ns_hkbInternal_hks_SafePattern_operator_enum_hkbInternal_hks_state_type {
// src: PC_PDB_2019 0x141a4b160
// hkbInternal::hks::`anonymous namespace'::SafePattern::operator enum hkbInternal::hks::state_type
// The pattern keeps a pointer to its runtime state record; the record's first byte is the state.

namespace hkbInternal {
namespace hks {
namespace {

enum state_type : unsigned char {
    STATE_INVALID = 0,
    STATE_ACTIVE,
    STATE_INACTIVE,
};

struct PatternState {
    state_type state;   // +0x00
};

class SafePattern {
public:
    PatternState* m_pState;   // +0x00

    operator state_type();
};

SafePattern::operator state_type()
{
    return m_pState->state;
}

} // namespace
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_SafePattern_operator_enum_hkbInternal_hks_state_type

// @f4 0x141a4b170  Havok/script/vm/virtualmachine/lib/lib-string-regex.cpp:455
struct Cursor {
    uint8_t* begin;
    uint8_t* limit;
};

uint8_t hkbInternal_hks_SafePattern_operator_mul(Cursor* cursor)
{
    uint8_t result = 0;
    uint8_t* p = cursor->begin;
    if (p <= cursor->limit)
        result = *p;
    return result;
}

// @f4 0x141a4b180  Havok/script/vm/luaplus/LuaTableIterator.h:68
void hkbInternal_LuaPlus_LuaTableIterator_Next(void*);

void* hkbInternal_LuaPlus_LuaTableIterator_operator_inc(void* apArg1)
{
    hkbInternal_LuaPlus_LuaTableIterator_Next(apArg1);
    return apArg1;
}

// @f4 0x141a4b1b0  Havok/script/vm/luaplus/luastate_dumpobject.cpp:117
namespace ns_hkbInternal_LuaPlus_KeyValue_operator_lt {
// src: PC_PDB_2019 0x141a4b1b0

namespace hkbInternal { namespace LuaPlus {

class LuaObject;
class LuaState { public: int LessThan(const LuaObject&, const LuaObject&); };
class LuaObject {
public:
    LuaState* state;
    unsigned int tag;
    unsigned char storage[28];

    unsigned int RawType() const { return tag & 15; }
    unsigned int Type() const {
        const unsigned int type = RawType();
        if (type == 9 || type == 10) return 6;
        return type;
    }
    bool IsNumber() const { return Type() == 3; }
    bool IsString() const { return Type() == 4; }
    bool IsWString() const { return Type() == 9; }
    bool operator<(const LuaObject& other) const {
        return state->LessThan(*this, other) != 0;
    }
};
struct KeyValue { LuaObject key, value; bool operator<(const KeyValue&) const; };

bool KeyValue::operator<(const KeyValue& right) const
{
    if (key.Type() == right.key.Type())
        return key < right.key;
    if (key.IsNumber())
        return true;
    if (key.IsString())
    {
        if (right.key.IsWString() || right.key.IsNumber())
            return false;
        return true;
    }
    return false;
}
} }
}   // namespace ns_hkbInternal_LuaPlus_KeyValue_operator_lt

// @f4 0x141a4b230  Havok/script/vm/luaplus/LuaObject.inl:89
namespace ns_hkbInternal_LuaPlus_LuaObject_operator_lt {
struct Object;

struct Object
{
    void* m0; // +0x0
};

int hkbInternal_LuaPlus_LuaState_LessThan(void*, void*, void*);

bool hkbInternal_LuaPlus_LuaObject_operator_lt(Object* apArg1, void* right)
{
    return ((hkbInternal_LuaPlus_LuaState_LessThan(apArg1->m0, apArg1, right)) != 0);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_operator_lt

// @f4 0x141a4b250
namespace ns_hkbInternal_LuaPlus_SimpleList_CNode_scalar_deleting_dtor {
namespace hkbInternal {
namespace LuaPlus {

struct LuaObject
{
    char pad[0x28];
    ~LuaObject();
};

}
}

void FreeDefaultAlignedAllocation(void* ptr);

struct Target
{
    char pad0[0x10];
    hkbInternal::LuaPlus::LuaObject m10;
    hkbInternal::LuaPlus::LuaObject m38;
};

void* hkbInternal_LuaPlus_SimpleList_CNode_scalar_deleting_dtor(Target* aObject, int aFlag)
{
    hkbInternal::LuaPlus::LuaObject* object38 = &aObject->m38;
    hkbInternal::LuaPlus::LuaObject* object10 = &aObject->m10;
    object38->~LuaObject();
    object10->~LuaObject();
    if (aFlag & 1)
        FreeDefaultAlignedAllocation(aObject);
    return aObject;
}
}   // namespace ns_hkbInternal_LuaPlus_SimpleList_CNode_scalar_deleting_dtor

// @f4 0x141a4b2a0
namespace ns_hkbInternal_hks_ChunkVisitor_scalar_deleting_dtor {
struct ChunkVisitor;

struct ChunkVisitor
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_Visitor_vftable[];
void operator_delete_BGSAIWorldLocation(void*);
void hkbInternal_hks_Visitor_reset(ChunkVisitor*, int);

void* hkbInternal_hks_ChunkVisitor_scalar_deleting_dtor(ChunkVisitor* apArg1, int apArg2)
{
    apArg1->m0 = hkbInternal_hks_Visitor_vftable;
    hkbInternal_hks_Visitor_reset(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_scalar_deleting_dtor

// @f4 0x141a4b2e0
namespace ns_hkbInternal_hks_CodeGenerator_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void*);
void hkbInternal_hks_CodeGenerator_dtor(void*, int);

void* hkbInternal_hks_CodeGenerator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_CodeGenerator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_scalar_deleting_dtor

// @f4 0x141a4b310
namespace ns_hkbInternal_hks_CompilerFuncObject_scalar_deleting_dtor {
struct CompilerFuncObject;

struct CompilerFuncObject
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    uint8_t pad38[0x20];
    unsigned char m58; // +0x58
    uint8_t pad59[0x8f];
    unsigned char me8; // +0xe8
    uint8_t pade9[0x931f];
    unsigned char m9408; // +0x9408
};

extern unsigned char hkbInternal_hks_CompilerStateInterface_vftable[];
void operator_delete_BGSAIWorldLocation(void*);
void hkbInternal_hks_HksCharacterBuffer_dtor(void*);
void hkbInternal_hks_CodeGenerator_dtor(void*);
void hkbInternal_hks_Preprocessor_dtor(void*, int);

void* hkbInternal_hks_CompilerFuncObject_scalar_deleting_dtor(CompilerFuncObject* apArg1, int apArg2)
{
    hkbInternal_hks_Preprocessor_dtor(&apArg1->m9408, apArg2);
    hkbInternal_hks_CodeGenerator_dtor(&apArg1->me8);
    hkbInternal_hks_HksCharacterBuffer_dtor(&apArg1->m58);
    apArg1->m30 = hkbInternal_hks_CompilerStateInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_CompilerFuncObject_scalar_deleting_dtor

// @f4 0x141a4b370
namespace ns_hkbInternal_hks_CompilerParseAcceptor_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *hkbInternal_hks_CompilerParseAcceptor_vftable;

struct CompilerParseAcceptor {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
CompilerParseAcceptor *hkbInternal_hks_CompilerParseAcceptor_scalar_deleting_dtor(CompilerParseAcceptor *object, unsigned char flags)
{
    object->vftable = &hkbInternal_hks_CompilerParseAcceptor_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_hkbInternal_hks_CompilerParseAcceptor_scalar_deleting_dtor

// @f4 0x141a4b3a0
namespace ns_hkbInternal_hks_CompilerStateInterface_scalar_deleting_dtor {
struct CompilerStateInterface;

struct CompilerStateInterface
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_CompilerStateInterface_vftable[];
void operator_delete_BGSAIWorldLocation(CompilerStateInterface*, unsigned char);

void* hkbInternal_hks_CompilerStateInterface_scalar_deleting_dtor(CompilerStateInterface* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkbInternal_hks_CompilerStateInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_CompilerStateInterface_scalar_deleting_dtor

// @f4 0x141a4b3d0
void operator_delete_BGSAIWorldLocation(void*);
void hkbInternal_hks_DebugInstance_dtor(void*, int);

void* hkbInternal_hks_DebugInstance_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_DebugInstance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x141a4b400
namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void*);
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(void*, int);

void* hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_scalar_deleting_dtor

// @f4 0x141a4b430
namespace ns_hkbInternal_hks_FrequencyProfiler_scalar_deleting_dtor {
struct FrequencyProfiler;

struct FrequencyProfiler
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_IProfiler_vftable[];
void operator_delete_BGSAIWorldLocation(FrequencyProfiler*, unsigned char);

void* hkbInternal_hks_FrequencyProfiler_scalar_deleting_dtor(FrequencyProfiler* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkbInternal_hks_IProfiler_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_FrequencyProfiler_scalar_deleting_dtor

// @f4 0x141a4b460
void operator_delete_BGSAIWorldLocation(void*);
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_dtor(void*, int);

void* hkbInternal_hks_CodeGenerator_FunctionGenerationState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_CodeGenerator_FunctionGenerationState_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x141a4b490
namespace ns_hkbInternal_hks_GettableProfiler_scalar_deleting_dtor {
struct GettableProfiler;

struct GettableProfiler
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_IProfiler_vftable[];
void operator_delete_BGSAIWorldLocation(GettableProfiler*, unsigned char);

void* hkbInternal_hks_GettableProfiler_scalar_deleting_dtor(GettableProfiler* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkbInternal_hks_IProfiler_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_GettableProfiler_scalar_deleting_dtor

// @f4 0x141a4b4c0
namespace ns_hkbInternal_hks_HeapVisualizer_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void*);
void hkbInternal_hks_HeapVisualizer_dtor(void*, int);

void* hkbInternal_hks_HeapVisualizer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_HeapVisualizer_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_scalar_deleting_dtor

// @f4 0x141a4b4f0
namespace ns_hkbInternal_hks_IProfiler_scalar_deleting_dtor {
struct IProfiler;

struct IProfiler
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_IProfiler_vftable[];
void operator_delete_BGSAIWorldLocation(IProfiler*, unsigned char);

void* hkbInternal_hks_IProfiler_scalar_deleting_dtor(IProfiler* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkbInternal_hks_IProfiler_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_IProfiler_scalar_deleting_dtor

// @f4 0x141a4b520
void operator_delete_BGSAIWorldLocation(void*);
void hkbInternal_LuaPlus_LuaStateOutFile_dtor(void*, int);

void* hkbInternal_LuaPlus_LuaStateOutFile_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_LuaPlus_LuaStateOutFile_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x141a4b550
namespace ns_hkbInternal_hks_MemoryAllocationsByType_scalar_deleting_dtor {
struct MemoryAllocationsByType;

struct MemoryAllocationsByType
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_Visitor_vftable[];
void operator_delete_BGSAIWorldLocation(void*);
void hkbInternal_hks_Visitor_reset(MemoryAllocationsByType*, int);

void* hkbInternal_hks_MemoryAllocationsByType_scalar_deleting_dtor(MemoryAllocationsByType* apArg1, int apArg2)
{
    apArg1->m0 = hkbInternal_hks_Visitor_vftable;
    hkbInternal_hks_Visitor_reset(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_scalar_deleting_dtor

// @f4 0x141a4b590
namespace ns_hkbInternal_hks_Preprocessor_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void*);
void hkbInternal_hks_Preprocessor_dtor(void*, int);

void* hkbInternal_hks_Preprocessor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_Preprocessor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_scalar_deleting_dtor

// @f4 0x141a4b5c0
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_scalar_deleting_dtor {
struct PreprocessorStateProxy;

struct PreprocessorStateProxy
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_CompilerStateInterface_vftable[];
void operator_delete_BGSAIWorldLocation(PreprocessorStateProxy*, unsigned char);

void* hkbInternal_hks_Preprocessor_PreprocessorStateProxy_scalar_deleting_dtor(PreprocessorStateProxy* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkbInternal_hks_CompilerStateInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_scalar_deleting_dtor

// @f4 0x141a4b5f0
namespace ns_hkbInternal_hks_ReachableChunksAreValid_scalar_deleting_dtor {
struct ReachableChunksAreValid;

struct ReachableChunksAreValid
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_Visitor_vftable[];
void operator_delete_BGSAIWorldLocation(void*);
void hkbInternal_hks_Visitor_reset(ReachableChunksAreValid*, int);

void* hkbInternal_hks_ReachableChunksAreValid_scalar_deleting_dtor(ReachableChunksAreValid* apArg1, int apArg2)
{
    apArg1->m0 = hkbInternal_hks_Visitor_vftable;
    hkbInternal_hks_Visitor_reset(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_ReachableChunksAreValid_scalar_deleting_dtor

// @f4 0x141a4b630
namespace ns_hkbInternal_hks_SimpleCompilerState_scalar_deleting_dtor {
struct SimpleCompilerState;

struct SimpleCompilerState
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_CompilerStateInterface_vftable[];
void operator_delete_BGSAIWorldLocation(SimpleCompilerState*, unsigned char);

void* hkbInternal_hks_SimpleCompilerState_scalar_deleting_dtor(SimpleCompilerState* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkbInternal_hks_CompilerStateInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_SimpleCompilerState_scalar_deleting_dtor

// @f4 0x141a4b660
void operator_delete_BGSAIWorldLocation(void*);
void hkbInternal_hks_HksDynamicVector_dtor_Action(void*, int);

void* hkbInternal_hks_Preprocessor_Statement_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_HksDynamicVector_dtor_Action(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x141a4b690
namespace ns_hkbInternal_hks_StringPinner_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void*);
void hkbInternal_hks_StringPinner_dtor(void*, int);

void* hkbInternal_hks_StringPinner_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_StringPinner_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_StringPinner_scalar_deleting_dtor

// @f4 0x141a4b6c0
namespace ns_hkbInternal_hks_Visitor_scalar_deleting_dtor {
struct Visitor;

struct Visitor
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_Visitor_vftable[];
void operator_delete_BGSAIWorldLocation(void*);
void hkbInternal_hks_Visitor_reset(Visitor*, int);

void* hkbInternal_hks_Visitor_scalar_deleting_dtor(Visitor* apArg1, int apArg2)
{
    apArg1->m0 = hkbInternal_hks_Visitor_vftable;
    hkbInternal_hks_Visitor_reset(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_Visitor_scalar_deleting_dtor

// @f4 0x141a4b700
void operator_delete_BGSAIWorldLocation(void*);
void hkbInternal_hks_netTransport_dtor(void*, int);

void* hkbInternal_hks_netTransport_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_netTransport_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x141a4b730
namespace ns_hkbInternal_hks_netTransportTCPIP_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void*);
void hkbInternal_hks_netTransport_dtor(void*, int);

void* hkbInternal_hks_netTransportTCPIP_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_netTransport_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_netTransportTCPIP_scalar_deleting_dtor

// @f4 0x141a4b8b0  Havok/script/vm/luaplus/LuaState.inl:174
extern void hkbInternal_lua_createtable(uint64_t, uint64_t, uint64_t);

int64_t * hkbInternal_LuaPlus_LuaState_CreateTable(int64_t argument1,int64_t *argument2,uint32_t argument3,uint32_t argument4)
{
  int64_t value1;

  hkbInternal_lua_createtable((uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(argument4));
  value1 = *(int64_t *)(argument1 + 0x48);
  *argument2 = argument1;
  *(int *)(argument2 + 1) = (int)((value1 - *(int64_t *)(argument1 + 0x50)) >> 4);
  return argument2;
}

// @f4 0x141a4b9d0  Havok/script/vm/luaplus/LuaObject.inl:138
namespace ns_hkbInternal_LuaPlus_LuaObject_GetBoolean {
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t m_Type;
        uint32_t m_Pad;
        uint32_t m_Value;
        uint32_t m_Pad2;
    };
    struct LuaState;
    namespace LuaPlus
    {
        class LuaObject
        {
        public:
            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
            bool GetBoolean() const;
        };
    }
}

// src: PC_PDB_2019 0x141a4b9d0
bool hkbInternal::LuaPlus::LuaObject::GetBoolean() const
{
    unsigned int t = m_object.m_Type & 0xFu;
    return !!(t ? (t != 1 || m_object.m_Value != 0) : 0);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_GetBoolean

// @f4 0x141a4ba00  Havok/script/vm/luaplus/LuaObject.inl:124
// src: PC_PDB_2019 0x141a4ba00
struct hkbInternal_LuaPlus_LuaObject_GetCState
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkbInternal_LuaPlus_LuaObject_GetCState::getPtr() const
{
    return ptr;
}

// @f4 0x141a4ba10  Havok/script/vm/luaplus/LuaState.h:246
// src: PC_PDB_2019 0x141a4ba10  hkbInternal::lua_State* hkbInternal::LuaPlus::LuaState::GetCState() const
struct hkbInternal_LuaPlus_LuaState_GetCState
{
    hkbInternal_LuaPlus_LuaState_GetCState();
};

hkbInternal_LuaPlus_LuaState_GetCState::hkbInternal_LuaPlus_LuaState_GetCState()
{
}

// @f4 0x141a4ba20  Havok/script/vm/luaplus/LuaState.inl:241
namespace ns_hkbInternal_LuaPlus_LuaState_GetGlobal {
struct ErrorContext
{
    void* unk00;
    int32_t code;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ErrorSource
{
    void* unk00;
    int32_t code;
};

void hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(ErrorContext* context, ErrorSource* source);
void hkbInternal_LuaPlus_LuaObject_operator_index_char(ErrorContext* context, void* target, void* arg);
void hkbInternal_LuaPlus_LuaObject_dtor(ErrorContext* context);

void* hkbInternal_LuaPlus_LuaState_GetGlobal(void* target, void* arg, void* name)
{
    ErrorSource source;
    source.unk00 = target;
    source.code = -10002;

    ErrorContext context;
    hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(&context, &source);
    hkbInternal_LuaPlus_LuaObject_operator_index_char(&context, arg, name);
    hkbInternal_LuaPlus_LuaObject_dtor(&context);

    return arg;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaState_GetGlobal

// @f4 0x141a4ba80  Havok/script/vm/luaplus/LuaState.inl:225
namespace ns_hkbInternal_LuaPlus_LuaState_GetGlobals {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

void hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(void*, void*);

void* hkbInternal_LuaPlus_LuaState_GetGlobals(void* apArg1, void* apArg2)
{
    StackObj20 tmp;
    tmp.m0 = apArg1;
    tmp.m8 = 0xffffd8ee;
    hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(apArg2, &tmp);
    return apArg2;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaState_GetGlobals

// @f4 0x141a4bba0  Havok/script/vm/debugger/Breakpoint.h:59
namespace ns_hkbInternal_hks_Breakpoint_Init {
extern void hkbInternal_hkss_stringCopy(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_Breakpoint_Init(int64_t self,uint64_t file,int line)
{
  hkbInternal_hkss_stringCopy((uint64_t)(self), (uint64_t)(0x200), (uint64_t)(file));
  *(uint32_t *)(self + 0x420) = line;
  *(uint8_t *)(self + 0x200) = 0;
  *(uint64_t *)(self + 0x400) = 0;
  *(uint64_t *)(self + 0x408) = 0;
  *(uint64_t *)(self + 0x410) = 0;
  *(uint64_t *)(self + 0x418) = 0;
  *(uint64_t *)(self + 0x424) = 0;
  *(uint32_t *)(self + 0x42c) = 2;
  return;
}
}   // namespace ns_hkbInternal_hks_Breakpoint_Init

// @f4 0x141a4bdd0  Havok/script/vm/virtualmachine/vm-types.h:631
namespace ns_hkbInternal_MakeString {
// src: PC_PDB_2019 0x141a4bdd0
//
// hkbInternal::MakeString: wrap an interned script string in the tagged value the
// script VM passes around, and hand that value back.

namespace hkbInternal
{
	namespace hks
	{
		// Header every chunk of the script heap starts with.
		class GenericChunkHeader
		{
		public:
			void* m_pChunk;      // +0x00
		};

		// An interned string: its length bits, a hash and the characters.
		class InternString : public GenericChunkHeader
		{
		public:
			unsigned long long m_lengthbits;   // +0x08
			unsigned int       m_hash;         // +0x10
			char               m_data[30];     // +0x14
		};
	}

	// The value part of a script object: whichever of these the tag selects.
	union HksValue
	{
		void*              m_pObject;
		hks::InternString* m_pString;
		int                m_int;
		double             m_real;
	};

	// A tagged script value.
	struct HksObject
	{
		unsigned int t;   // +0x00
		HksValue     v;   // +0x08
	};

	HksObject MakeString(hks::InternString* str);
}

hkbInternal::HksObject hkbInternal::MakeString(hks::InternString* str)
{
	// The tag the VM uses for a string value.
	enum { HKS_TYPE_STRING = 4 };

	HksObject obj;
	obj.t = HKS_TYPE_STRING;
	obj.v.m_pString = str;
	HksObject copy = obj;
	return copy;
}
}   // namespace ns_hkbInternal_MakeString

// @f4 0x141a4bdf0  Havok/script/vm/debugger/Breakpoint.h:30
struct Breakpoint;

struct Breakpoint
{
    uint8_t pad0[0x420];
    int m_line; // +0x420
    bool Matches(void* apArg2, int apArg3);
};

unsigned char hkbInternal_hks_Breakpoint_SameFileAs(Breakpoint*, void*, int);

bool Breakpoint::Matches(void* apArg2, int apArg3)
{
    if (apArg3 != m_line)
    {
        return 0;
    }
    return ((hkbInternal_hks_Breakpoint_SameFileAs(this, apArg2, apArg3)) != 0);
}

// @f4 0x141a4c220  Havok/script/vm/virtualmachine/lib/lib-serialize.cpp:79
namespace ns_hkbInternal_hks_StringReader_Read {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


void* hkbInternal_hks_StringReader_Read(void* L, Object* data, Object2* size)
{
    if (data->m10 == 0)
    {
        return 0;
    }
    size->m0 = data->m10;
    void* value = data->m0;
    data->m10 = 0;
    return value;
}
}   // namespace ns_hkbInternal_hks_StringReader_Read

// @f4 0x141a4c2f0  Havok/script/vm/luaplus/LuaTableIterator.h:34
namespace ns_hkbInternal_LuaPlus_LuaTableIterator_Reset {
struct LuaTableIterator;

struct LuaTableIterator
{
    void* m_table_m_state; // +0x0
    uint8_t pad8[0x20];
    unsigned char m28; // +0x28
    void Reset();
};

void hkbInternal_LuaPlus_LuaObject_AssignNil(void*, void*);
void hkbInternal_LuaPlus_LuaTableIterator_Next(void*);

void LuaTableIterator::Reset()
{
    hkbInternal_LuaPlus_LuaObject_AssignNil(&m28, m_table_m_state);
    hkbInternal_LuaPlus_LuaTableIterator_Next(this);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaTableIterator_Reset

// @f4 0x141a4c350  Havok/script/vm/virtualmachine/kernel/instruction.h:391
namespace ns_hkbInternal_hks_SET_INSN_ARGB {
struct HksInsnDesc
{
    unsigned long long q0;
    unsigned int d8;
    unsigned int mode;
    unsigned long long q10;
    unsigned long long q18;
    unsigned long long q20;
    unsigned long long q28;
};

extern const HksInsnDesc hkbInternal_hks_s_opcodeDesc[];

namespace hkbInternal
{
namespace hks
{
// src: PC_PDB_2019 0x141a4c350
unsigned int SET_INSN_ARGB(unsigned int op, unsigned int newB)
{
    const HksInsnDesc desc = hkbInternal_hks_s_opcodeDesc[static_cast<unsigned char>(op >> 25) & 0x7f];
    if (desc.mode == 2 || desc.mode == 4)
        return static_cast<unsigned int>((static_cast<unsigned long long>(op) & 0xfc01ffffULL) | (static_cast<unsigned long long>(newB & 0x1ffu) << 17));
    return static_cast<unsigned int>((static_cast<unsigned long long>(op) & 0xfe01ffffULL) | (static_cast<unsigned long long>(newB & 0xffu) << 17));
}
}
}
}   // namespace ns_hkbInternal_hks_SET_INSN_ARGB

// @f4 0x141a4c450  Havok/script/vm/virtualmachine/kernel/instruction.h:474
namespace ns_hkbInternal_hks_SET_INSN_OPCODE {
namespace hkbInternal {
namespace hks {

// One row of the opcode description table (48 bytes); only the argument modes at +4 and +0xc are read here.
struct OpcodeInfo {
    int m_opcode;
    int m_argModeA;
    int m_reserved08;
    int m_argModeB;
    const char* m_name;     // 0x10 (assumed)
    void* m_reserved18[3];
};

unsigned int SET_INSN_OPCODE(unsigned int op, unsigned int newOpcode);

}
}

extern const hkbInternal::hks::OpcodeInfo hkbInternal_hks_s_opcodeDesc[];   // the opcode description table

// src: PC_PDB_2019 0x141a4c450
unsigned int hkbInternal::hks::SET_INSN_OPCODE(unsigned int op, unsigned int newOpcode)
{
    const OpcodeInfo desc = hkbInternal_hks_s_opcodeDesc[static_cast<unsigned char>(op >> 25) & 0x7f];
    if (desc.m_argModeA == 0 && (desc.m_argModeB == 2 || desc.m_argModeB == 4))
        return static_cast<unsigned int>((static_cast<size_t>(newOpcode & 0x7e) << 25) | (op & 0x3ffffff));
    return static_cast<unsigned int>((static_cast<size_t>(newOpcode & 0x7f) << 25) | (op & 0x1ffffff));
}
}   // namespace ns_hkbInternal_hks_SET_INSN_OPCODE

// @f4 0x141a4c540  Havok/script/vm/virtualmachine/State.h:528
namespace ns_hkbInternal_hks_S_API_STACK_PUSH3 {
struct HksObject {
    uint64_t x;
    uint64_t y;
};

struct lua_State {
    uint8_t unk00[0x48];
    HksObject* cursor;
};

HksObject* hkbInternal_hks_S_API_STACK_PUSH3(lua_State* s, HksObject* obj1, HksObject* obj2, HksObject* obj3)
{
    HksObject* out = s->cursor;

    HksObject va = *obj1;
    HksObject vb = *obj2;
    HksObject vc = *obj3;

    out[0] = va;
    out[1] = vb;
    out[2] = vc;

    s->cursor = out + 3;
    return out + 3;
}
}   // namespace ns_hkbInternal_hks_S_API_STACK_PUSH3

// @f4 0x141a4c5a0  Havok/script/vm/virtualmachine/State.h:543
namespace ns_hkbInternal_hks_S_API_STACK_PUSH {
struct HksObject {
    uint64_t x;
    uint64_t y;
};

struct lua_State {
    uint8_t unk00[0x48];
    HksObject* cursor;
};

HksObject* hkbInternal_hks_S_API_STACK_PUSH(lua_State* s, HksObject* obj1, HksObject* obj2, HksObject* obj3)
{
    HksObject* out = s->cursor;

    HksObject va = *obj1;
    HksObject vb = *obj2;
    HksObject vc = *obj3;

    out[0] = va;
    out[1] = vb;
    out[2] = vc;

    s->cursor = out + 3;
    return out + 3;
}
}   // namespace ns_hkbInternal_hks_S_API_STACK_PUSH

// @f4 0x141a4c710  Havok/script/vm/luaplus/luastate_dumpobject.cpp:227
namespace ns_hkbInternal_LuaPlus_SimpleList_hkbInternal_LuaPlus_KeyValue_Sort {
namespace hkbInternal
{
    namespace LuaPlus
    {
        class LuaObject;

        class LuaState
        {
        public:
            int LessThan(const LuaObject& lhs, const LuaObject& rhs);
        };

        enum
        {
            LUA_TNUMBER = 3,
            LUA_TSTRING = 4,
            LUA_TFUNCTION = 6,
            LUA_TIFUNCTION = 9,
            LUA_TCFUNCTION = 10
        };

        class LuaObject
        {
        public:
            int Type() const
            {
                int type = m_type & 0xF;
                if (type == LUA_TIFUNCTION || type == LUA_TCFUNCTION)
                    return LUA_TFUNCTION;
                return type;
            }

            bool IsNumber() const
            {
                return Type() == LUA_TNUMBER;
            }

            bool IsString() const
            {
                return Type() == LUA_TSTRING;
            }

            bool operator<(const LuaObject& rhs) const
            {
                if (Type() == rhs.Type())
                    return m_state->LessThan(*this, rhs) != 0;
                if (IsNumber())
                    return true;
                if (IsString() && !rhs.IsNumber())
                    return true;
                return false;
            }

            LuaState* m_state;
            uint32_t m_type;
            uint32_t unk0C;
            uint64_t m_value;
        };

        struct KeyValue
        {
            bool operator<(const KeyValue& rhs) const
            {
                return key < rhs.key;
            }

            LuaObject key;
            LuaObject value;
        };

        template <class T>
        class SimpleList
        {
        public:
            struct CNode
            {
                CNode* next;
                CNode* prev;
                T data;
            };

            void Sort();

            CNode* head;
            CNode* tail;
        };

        // src: PC_PDB_2019 0x141a4c710
        template <class T>
        void SimpleList<T>::Sort()
        {
            if (!head)
                return;
            CNode* node = head->next;
            while (node)
            {
                CNode* insertBefore = node;
                while (insertBefore->prev && node->data < insertBefore->prev->data)
                    insertBefore = insertBefore->prev;

                CNode* next = node->next;
                if (node != insertBefore)
                {
                    if (node == tail)
                        tail = node->prev;
                    else
                        node->next->prev = node->prev;
                    node->prev->next = node->next;

                    if (insertBefore->prev)
                        insertBefore->prev->next = node;
                    else
                        head = node;
                    node->prev = insertBefore->prev;
                    node->next = insertBefore;
                    insertBefore->prev = node;
                }
                node = next;
            }
        }

        template void SimpleList<KeyValue>::Sort();
    }
}
}   // namespace ns_hkbInternal_LuaPlus_SimpleList_hkbInternal_LuaPlus_KeyValue_Sort

// @f4 0x141a4c920  Havok/script/vm/virtualmachine/lib/lib-serialize.h:39
extern void hkbInternal_hks_MemoryBuffer_grow(uint64_t);

uint64_t hkbInternal_hks_MemoryBuffer_Write(uint64_t s,uint8_t *data,int64_t numBytes,int64_t *writer)
{
  for (; numBytes != 0; numBytes = numBytes + -1) {
    if (writer[2] == writer[1]) {
      hkbInternal_hks_MemoryBuffer_grow((uint64_t)(writer));
    }
    *(uint8_t *)(writer[2] + *writer) = *data;
    writer[2] = writer[2] + 1;
    data = data + 1;
  }
  return 0;
}

// @f4 0x141a4ca10  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:117
namespace ns_hkbInternal_hks_Visitor_addToVisitedList {
namespace hkbInternal {

struct lua_Alloc
{
    void* (*alloc)(void* ud, void* ptr, size_t osize, size_t nsize);
    void* ud;
};

struct lua_State
{
    char pad00[0x10];
    lua_Alloc* pAlloc;      // 0x10
};

namespace hks {

class Visitor
{
public:
    virtual void v0();

protected:
    class Node
    {
    public:
        Node(const void* o) throw() : obj(o), left(0), right(0) {}
        void insert(Node* node) throw();

        const void* obj;
        Node* left;
        Node* right;
    };

    void addToVisitedList(const void* obj);

    Node* visited;          // 0x08
    lua_State* m_state;     // 0x10
};

// src: PC_PDB_2019 0x141a4ca10
void Visitor::addToVisitedList(const void* obj)
{
    lua_Alloc* a = m_state->pAlloc;
    Node* node = new (a->alloc(a->ud, 0, 0, sizeof(Node))) Node(obj);
    Node* root = visited;
    if (root)
    {
        if (node->obj < root->obj)
        {
            if (root->left)
                root->left->insert(node);
            else
                root->left = node;
        }
        else if (node->obj > root->obj)
        {
            if (root->right)
                root->right->insert(node);
            else
                root->right = node;
        }
    }
    else
    {
        visited = node;
    }
}

}
}
}   // namespace ns_hkbInternal_hks_Visitor_addToVisitedList

// @f4 0x141a4cae0  Havok/script/vm/virtualmachine/kernel/CallStack.inl:103
namespace ns_hkbInternal_hks_CallStack_adjustLuaParams {
namespace hkbInternal
{
    struct lua_State;
    struct hksInstruction;

    // src: PC_PDB_2019 (HksObject, 16 bytes): a type tag and a value
    struct HksObject
    {
        unsigned int t;            // 0x00
        unsigned __int64 v;        // 0x08 HksValue
    };

    namespace hks
    {
        struct Method;
        struct HashTable;
        struct UpValue;
        struct HksGlobal;

        // src: PC_PDB_2019 (ChunkHeader); fields reasoned
        struct ChunkHeader
        {
            void* m_vtable;
            int m_refCount;
            unsigned int m_flags;
        };

        // src: PC_PDB_2019 (HksClosure, 0x40 bytes)
        struct HksClosure : public ChunkHeader
        {
            // A copy of the method's call facts.  src: PC_PDB_2019 (HksClosure::MethodCache at 0x21, packed); fields reasoned
#pragma pack(push, 1)
            struct MethodCache
            {
                const hksInstruction* m_code;     // 0x00
                HksObject* m_consts;              // 0x08
                unsigned short m_maxStackSize;    // 0x10
                unsigned char m_flags;            // 0x12 2: takes varargs, 4: wants the arg table
                unsigned char m_numParams;        // 0x13
                unsigned char m_pad14[3];
            };
#pragma pack(pop)

            Method* m_method;                   // 0x10
            HashTable* m_env;                   // 0x18
            unsigned char m_mayHaveUpvalues;    // 0x20
            MethodCache m_cache;                // 0x21
            UpValue* m_upvalues[1];             // 0x38
        };

        // src: PC_PDB_2019 (ApiStack); fields reasoned from the stack operations
        struct ApiStack
        {
            HksObject* top;      // 0x00
            HksObject* base;     // 0x08
            HksObject* limit;    // 0x10
            HksObject* bottom;   // 0x18
        };

        // src: PC_PDB_2019 (CallStack, 0x30 bytes)
        class CallStack
        {
        public:
            // src: PC_PDB_2019 (CallStack::ActivationRecord); fields before m_numVarArgs not modelled
            struct ActivationRecord
            {
                unsigned char m_unk00[0x12];
                unsigned short m_numVarArgs;   // 0x12
            };

            HksObject* adjustLuaParams(lua_State* s, HksClosure* closure, HksObject* function, HksObject* arg_end);
            void growApiStack(lua_State* s, int amount);   // src: PC_PDB_2019 0x141a076a0

        private:
            void createArgTable(lua_State* s, HksClosure* closure, HksObject* argTable, HksObject* function);   // src: PC_PDB_2019 0x141a07540

        public:
            ActivationRecord* m_records;                  // 0x00
            ActivationRecord* m_lastrecord;               // 0x08
            ActivationRecord* m_current;                  // 0x10
            const hksInstruction* m_current_lua_pc;       // 0x18
            const hksInstruction* m_hook_return_addr;     // 0x20
            int m_hook_level;                             // 0x28
        };
    }

    // src: PC_PDB_2019 (lua_State, 0xe8 bytes); only the fields up to the API stack
    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;        // 0x10
        hks::CallStack m_callStack;      // 0x18
        hks::ApiStack m_apistack;        // 0x48
    };

    namespace ktl
    {
        template <class T>
        void krotate(T* first, int num, int amount);   // src: PC_PDB_2019 0x141a45a60 (HksObject)
    }

    // src: PC_PDB_2019 0x141a4cae0
    // Moves the arguments of a call to a vararg function so that its fixed parameters follow the extra ones, and sets up
    // the new frame's base and top.
    HksObject* hks::CallStack::adjustLuaParams(lua_State* s, HksClosure* closure, HksObject* function, HksObject* arg_end)
    {
        // Q14: the argument count first, then the parameter count and the stack size (other orders change the register and
        // spill slot of the parameter count)
        const int numArgs = static_cast<int>(arg_end - function);
        const int numParams = closure->m_cache.m_numParams;
        const unsigned int maxStackSize = closure->m_cache.m_maxStackSize;
        HksObject* newTop = arg_end + 1 + maxStackSize;

        if (newTop > s->m_apistack.limit)
        {
            const __int64 functionIndex = function - s->m_apistack.bottom;
            const __int64 argEndIndex = arg_end - s->m_apistack.bottom;
            growApiStack(s, static_cast<int>(newTop - s->m_apistack.top));
            function = s->m_apistack.bottom + functionIndex;
            arg_end = s->m_apistack.bottom + argEndIndex;
        }

        HksObject* base = function + 1;
        if (closure->m_cache.m_flags & 2)
        {
            const int numExtra = static_cast<int>(arg_end - numParams - base);
            const int numVarArgs = numExtra > 0 ? numExtra : 0;
            if (numVarArgs)
            {
                m_current->m_numVarArgs = static_cast<unsigned short>(numVarArgs);
                ktl::krotate<HksObject>(function, numArgs, numVarArgs);
                base += numVarArgs;
            }
            if (closure->m_cache.m_flags & 4)
                createArgTable(s, closure, base + numParams, function);
            else
                base[numParams].t = 0;
        }

        s->m_apistack.base = base;
        while (arg_end < base + numParams)
        {
            arg_end->t = 0;
            ++arg_end;
        }
        s->m_apistack.top = base + maxStackSize;
        return base;
    }
}
}   // namespace ns_hkbInternal_hks_CallStack_adjustLuaParams

// @f4 0x141a4ccd0  Havok/script/vm/virtualmachine/hksstruct.inl:111
namespace ns_hkbInternal_hks_StructInst_arrayInsert {
// src: PC_PDB_2019 0x141a4ccd0

namespace hkbInternal {

struct lua_State;
struct HksObject;

namespace hks {

struct HashTable {
    void insertInteger(lua_State* s, int k, const HksObject* value);
};

struct StructInst {
    HashTable* ensureBackTableForArrayInsert(lua_State* s, unsigned int arraySize, unsigned int hashSize, int k);
    void arrayInsert(lua_State* s, int k, const HksObject* value);
};

void StructInst::arrayInsert(lua_State* s, int k, const HksObject* value) {
    HashTable* backTable = ensureBackTableForArrayInsert(s, 0, 0, k);
    backTable->insertInteger(s, k, value);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StructInst_arrayInsert

// @f4 0x141a4cd70  Havok/script/vm/virtualmachine/utils.h:119
namespace ns_hkbInternal_hks_callCFunction {
typedef void (*Callback1V)(uint64_t);
extern void hkbInternal_hksi_luaL_error(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_callCFunction(int64_t s,int64_t cc)
{
  uint64_t value1;

  value1 = *(uint64_t *)(cc + 0x10);
  *(int *)(s + 0x98) = *(int *)(s + 0x98) + 1;
  if (0x80 < *(int *)(s + 0x98)) {
    hkbInternal_hksi_luaL_error((uint64_t)(s), (uint64_t)("C stack overflow: too many (%d) nested C function calls.\n"), (uint64_t)(0x80));
  }
  ((Callback1V)(value1))((uint64_t)(s));
  *(int *)(s + 0x98) = *(int *)(s + 0x98) + -1;
  return;
}
}   // namespace ns_hkbInternal_hks_callCFunction

// @f4 0x141a4cdc0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:103
uint64_t hkbInternal_hks_HksStaticVector_canPush(int64_t self)
{
  if ((*(uint64_t *)(self + 0x170) < *(uint64_t *)(self + 0x168)) ||
     ((uint32_t)((int64_t)(*(uint64_t *)(self + 0x170) - *(uint64_t *)(self + 0x168)) / 0x18) <
      0xe)) {
    return 1;
  }
  return 0;
}

// @f4 0x141a4ce00  Havok/script/vm/virtualmachine/hksstruct.inl:26
namespace ns_hkbInternal_hks_StructSlot_checkAssignmentType {
namespace hkbInternal
{
namespace hks
{

struct Metatable;
struct HashTable;

// Value payload of a script object; only the closure form is read here.
union HksValue  // src: PDB 1.10.155
{
    struct cclosure* cClosure;
    struct HashTable* table;
    void* ptr;
    float number;
    int boolean;
};

// Tagged script value; t carries the value type in its low four bits.
struct HksObject  // src: PDB 1.10.155
{
    unsigned int t;
    HksValue v;
};

// Common header of every script heap chunk.
struct ChunkHeader  // src: PDB 1.10.155
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

struct Metatable  // src: PDB 1.10.155
{
};

// Environment (hash) table owned by a closure; m_meta carries the prototype tag.
struct HashTable : ChunkHeader  // src: PDB 1.10.155
{
    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
};

// Script closure with a closure environment.
struct cclosure : ChunkHeader  // src: PDB 1.10.155
{
    int (*m_function)(void*);
    HashTable* m_env;
};

// One named slot of a struct prototype.
struct StructSlot  // src: PDB 1.10.155
{
    void* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;

    int checkAssignmentType(const HksObject* obj) const;  // src: PC_PDB_2019 0x141a4ce00
};

// A slot accepts an object when the object is empty, or when its type matches
// the slot type; closure-typed slots also require the same prototype index.
int StructSlot::checkAssignmentType(const HksObject* obj) const
{
    if ((obj->t & 0xF) != 0)
    {
        unsigned char slotType = m_type;
        if (slotType != 0)
        {
            if ((obj->t & 0xF) != slotType)
            {
                return false;
            }
            if (slotType == 12
                && *reinterpret_cast<const unsigned short*>(
                       reinterpret_cast<const char*>(&obj->v.cClosure->m_env->m_meta) + 4) != m_protoIndex)
            {
                return false;
            }
        }
    }
    return true;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StructSlot_checkAssignmentType

// @f4 0x141a4ce50  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:150
namespace ns_hkbInternal_hks_GarbageCollector_checkIncrement {
// src: PC_PDB_2019 0x141a4ce50

namespace hkbInternal
{
namespace hks
{

struct VisitData_Header
{
};

// The collector hands its remaining steps to the visitor; only what this check touches is
// declared here.
class GarbageCollector
{
private:
    void checkIncrement(VisitData_Header* data);

    __declspec(noreturn) void yield(VisitData_Header* data);

    int m_target;     // 0x00
    int m_stepsLeft;  // 0x04
    int m_stepLimit;  // 0x08
};

void GarbageCollector::checkIncrement(VisitData_Header* endOfVisitDataList)
{
    if (m_stepsLeft < m_target)
        yield(endOfVisitDataList);
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_GarbageCollector_checkIncrement

// @f4 0x141a4ce80  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:158
namespace ns_hkbInternal_hks_GarbageCollector_checkLocalIncrement {
// src: PC_PDB_2019 0x141a4ce80

namespace hkbInternal
{

struct VisitData_Header
{
};

namespace hks
{

// The collector reports to the state it runs for; only what this check touches is declared here.
class GarbageCollector
{
private:
    void checkLocalIncrement(int localStepsLeft);

    int m_target;     // 0x00
    int m_stepsLeft;  // 0x04
    int m_stepLimit;  // 0x08
};

// Hands the collector over to the visitor.
__declspec(noreturn) void hkbInternal_hks_GarbageCollector_yield(GarbageCollector* self, VisitData_Header* data);

void GarbageCollector::checkLocalIncrement(int localStepsLeft)
{
    if (localStepsLeft < m_target)
        hkbInternal_hks_GarbageCollector_yield(this, 0);
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_GarbageCollector_checkLocalIncrement

// @f4 0x141a4cfc0  Havok/script/vm/virtualmachine/compiler/compilerinterface.cpp:182
namespace ns_hkbInternal_hks_CompilerFuncObject_compile {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct CompilerFuncObject;

struct CompilerFuncObject
{
    uint8_t pad0[0xae10];
    void* m_acceptor; // +0xae10
    unsigned char mae18; // +0xae18
    void compile(void* apArg2);
};

void hkbInternal_hks_runProtectedAndFixStack(void*, void (*)(), void*, int);
void hkbInternal_hks_CompilerFuncInner();

void CompilerFuncObject::compile(void* s)
{
    StackObj20 passer;
    passer.m0 = &mae18;
    passer.m8 = m_acceptor;
    hkbInternal_hks_runProtectedAndFixStack(s, hkbInternal_hks_CompilerFuncInner, &passer, 1);
}
}   // namespace ns_hkbInternal_hks_CompilerFuncObject_compile

// @f4 0x141a4d000  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:91
namespace ns_hkbInternal_hks_Visitor_Node_contains {
struct Node
{
    uint64_t key;
    Node* left;
    Node* right;
};

bool hkbInternal_hks_Visitor_Node_contains(Node* node, uint64_t o)
{
    for (;;)
    {
        uint64_t nodeKey = node->key;
        if (o < nodeKey)
        {
            Node* left = node->left;
            if (left != 0)
            {
                node = left;
                continue;
            }
        }
        if (o > nodeKey)
        {
            Node* right = node->right;
            if (right != 0)
            {
                node = right;
                continue;
            }
        }
        break;
    }
    return o == node->key;
}
}   // namespace ns_hkbInternal_hks_Visitor_Node_contains

// @f4 0x141a4d040  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:569
namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_copyOut {
struct HksDynVecCopy {
    struct Block {
        uint32_t items[256];
        uint32_t* begin;
        Block* next;
        Block* prev;
    };

    void* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    uint32_t* cur;
    uint32_t* end;
    uint32_t size;
    uint32_t capacity;

    void copyOut(uint32_t* dst, size_t maxCount);
};

// src: PC_PDB_2019 0x141a4d040
void HksDynVecCopy::copyOut(uint32_t* destination, size_t) {
    uint32_t total = size;
    Block* blk = firstBlock;
    uint32_t copied = 0;
    while (total - copied > 256U) {
        memcpy(&destination[copied], blk->begin, 256U * sizeof(uint32_t));
        blk = blk->next;
        copied += 256U;
    }
    memcpy(&destination[copied], blk->begin, static_cast<size_t>(total - copied) * sizeof(uint32_t));
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_copyOut

// @f4 0x141a4d1e0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:569
namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_copyOut {
namespace hkbInternal
{
    struct lua_State;

    struct HksObject
    {
        unsigned int t;
        union
        {
            void*  ptr;
            double number;
        } v;
    };

    namespace hks
    {
        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T     m_data[N];
                T*    m_items;
                Node* m_next;
                Node* m_prev;
            };

            // Copies all elements to dst, one node at a time.
            // src: PC_PDB_2019 0x141a4d1e0
            void copyOut(T* destination, unsigned __int64 destinationSize)
            {
                unsigned int size = m_size;
                Node* node = m_firstNode;
                unsigned int i = 0;
                for (; size - i > N; i += N)
                {
                    memcpy(destination + i, node->m_items, N * sizeof(T));
                    node = node->m_next;
                }
                memcpy(destination + i, node->m_items, (size - i) * sizeof(T));
            }

            lua_State* m_state;
            Node       m_stackNode;
            Node*      m_firstNode;
            Node*      m_currentNode;
            T*         m_bufferCurrentPlace;
            T*         m_bufferNextPlace;
            unsigned   m_size;
            unsigned   m_storageSize;
        };

        template void HksDynamicVector<HksObject, 32, 2>::copyOut(HksObject* dst, unsigned __int64 dstSize);
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_copyOut

// @f4 0x141a4d2e0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:569
namespace ns_hkbInternal_hks_HksDynamicVector_copyOut_Method {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct InternString;

        class Method
        {
        public:
            struct LocalInfo
            {
                InternString* m_name;
                int           m_startPc;
                int           m_endPc;
            };
        };
    }

    namespace hks
    {
        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T     m_data[N];
                T*    m_items;
                Node* m_next;
                Node* m_prev;
            };

            // Copies all elements to dst, one node at a time.
            // src: PC_PDB_2019 0x141a4d2e0
            void copyOut(T* destination, unsigned __int64 destinationSize)
            {
                unsigned int size = m_size;
                Node* node = m_firstNode;
                unsigned int i = 0;
                for (; size - i > N; i += N)
                {
                    memcpy(destination + i, node->m_items, N * sizeof(T));
                    node = node->m_next;
                }
                memcpy(destination + i, node->m_items, (size - i) * sizeof(T));
            }

            lua_State* m_state;
            Node       m_stackNode;
            Node*      m_firstNode;
            Node*      m_currentNode;
            T*         m_bufferCurrentPlace;
            T*         m_bufferNextPlace;
            unsigned   m_size;
            unsigned   m_storageSize;
        };

        template void HksDynamicVector<Method::LocalInfo, 16, 2>::copyOut(Method::LocalInfo* dst, unsigned __int64 dstSize);
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_copyOut_Method

// @f4 0x141a4d3e0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:569
namespace ns_hkbInternal_hks_HksDynamicVector_copyOut_hksInstruction {
struct HksDynVecCopy {
    struct Block {
        uint32_t items[256];
        uint32_t* begin;
        Block* next;
        Block* prev;
    };

    void* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    uint32_t* cur;
    uint32_t* end;
    uint32_t size;
    uint32_t capacity;

    void copyOut(uint32_t* dst, size_t maxCount);
};

// src: PC_PDB_2019 0x141a4d3e0
void HksDynVecCopy::copyOut(uint32_t* destination, size_t) {
    uint32_t total = size;
    Block* blk = firstBlock;
    uint32_t copied = 0;
    while (total - copied > 256U) {
        memcpy(&destination[copied], blk->begin, 256U * sizeof(uint32_t));
        blk = blk->next;
        copied += 256U;
    }
    memcpy(&destination[copied], blk->begin, static_cast<size_t>(total - copied) * sizeof(uint32_t));
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_copyOut_hksInstruction

// @f4 0x141a4d590  Havok/script/vm/virtualmachine/kstable/table.cpp:1548
namespace ns_hkbInternal_hks_HashTable_countArrayKeys {
// src: PC_PDB_2019 0x141a4d590
namespace hkbInternal { namespace hks {

struct HksObject
{
    unsigned int t;
    unsigned int pad;
    void* v;
};

inline bool hks_obj_isnil(HksObject obj) { return (obj.t & 0xf) == 0; }

struct HashTable
{
    char pad[0x28];
    HksObject* m_array;          // +0x28
    unsigned int m_arraySize;    // +0x30
protected:
    unsigned int countArrayKeys(unsigned int* const slicedIntCount);
};

unsigned int HashTable::countArrayKeys(unsigned int* const slicedIntCount)
{
    unsigned int lg;
    unsigned int ttlg;
    unsigned int ause = 0;
    unsigned int i = 1;
    for (lg = 0, ttlg = 1; lg < 24; lg++, ttlg *= 2)
    {
        unsigned int lc = 0;
        unsigned int lim = ttlg;
        if (lim > m_arraySize)
        {
            lim = m_arraySize;
            if (i > lim)
                break;
        }
        for (; i <= lim; i++)
        {
            if (!hks_obj_isnil(m_array[i - 1]))
                lc++;
        }
        slicedIntCount[lg] += lc;
        ause += lc;
    }
    return ause;
}

} }
}   // namespace ns_hkbInternal_hks_HashTable_countArrayKeys

// @f4 0x141a4d710  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:467
namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_decrement {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem {
    uint8_t data[0x4];
};

struct HksDynVec {
    struct Block {
        Elem items[256];
        Elem* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem* cur;
    Elem* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4d710
void HksDynVec::decrement() {
    Block* blk = curBlock;
    Elem* p = cur;
    Elem* base = blk->begin;
    if (p > base && p < base + 256) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem* prevEnd = prev->begin + 255;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 255 == p) {
        cur = p - 1;
        end = prev->begin + 255;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 256;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_decrement

// @f4 0x141a4d880  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:467
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_Preprocessor {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Statement {
    uint8_t data[0x658];
};

struct HksDynVec {
    struct Block {
        Statement items[4];
        Statement* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Statement* cur;
    Statement* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4d880
void HksDynVec::decrement() {
    Block* blk = curBlock;
    Statement* p = cur;
    Statement* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Statement* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 1) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_Preprocessor

// @f4 0x141a4d9f0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:467
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hksInstruction {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct hksInstruction {
    uint8_t data[0x4];
};

struct HksDynVec {
    struct Block {
        hksInstruction items[256];
        hksInstruction* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    hksInstruction* cur;
    hksInstruction* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4d9f0
void HksDynVec::decrement() {
    Block* blk = curBlock;
    hksInstruction* p = cur;
    hksInstruction* base = blk->begin;
    if (p > base && p < base + 256) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            hksInstruction* prevEnd = prev->begin + 255;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 255 == p) {
        cur = p - 1;
        end = prev->begin + 255;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 256;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hksInstruction

// @f4 0x141a4db60  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:467
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_BlockState {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct BlockState {
    uint8_t data[0x10];
};

struct HksDynVec {
    struct Block {
        BlockState items[16];
        BlockState* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    BlockState* cur;
    BlockState* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4db60
void HksDynVec::decrement() {
    Block* blk = curBlock;
    BlockState* p = cur;
    BlockState* base = blk->begin;
    if (p > base && p < base + 16) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            BlockState* prevEnd = prev->begin + 15;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 15 == p) {
        cur = p - 1;
        end = prev->begin + 15;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 16;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_BlockState

// @f4 0x141a4dcc0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:467
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_ConstructorState {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct ConstructorState {
    uint8_t data[0x110];
};

struct HksDynVec {
    struct Block {
        ConstructorState items[4];
        ConstructorState* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    ConstructorState* cur;
    ConstructorState* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4dcc0
void HksDynVec::decrement() {
    Block* blk = curBlock;
    ConstructorState* p = cur;
    ConstructorState* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            ConstructorState* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_ConstructorState

// @f4 0x141a4de30  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:467
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_ExpDescription_4 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct ExpDescription {
    uint8_t data[0x70];
};

struct HksDynVec {
    struct Block {
        ExpDescription items[4];
        ExpDescription* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    ExpDescription* cur;
    ExpDescription* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4de30
void HksDynVec::decrement() {
    Block* blk = curBlock;
    ExpDescription* p = cur;
    ExpDescription* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            ExpDescription* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_ExpDescription_4

// @f4 0x141a4df90  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:467
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_ExpDescription_8 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct ExpDescription {
    uint8_t data[0x70];
};

struct HksDynVec {
    struct Block {
        ExpDescription items[8];
        ExpDescription* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    ExpDescription* cur;
    ExpDescription* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4df90
void HksDynVec::decrement() {
    Block* blk = curBlock;
    ExpDescription* p = cur;
    ExpDescription* base = blk->begin;
    if (p > base && p < base + 8) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            ExpDescription* prevEnd = prev->begin + 7;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 7 == p) {
        cur = p - 1;
        end = prev->begin + 7;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 8;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_ExpDescription_8

// @f4 0x141a4e0f0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:467
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_ExpListEntry {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct ExpListEntry {
    uint8_t data[0x158];
};

struct HksDynVec {
    struct Block {
        ExpListEntry items[4];
        ExpListEntry* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    ExpListEntry* cur;
    ExpListEntry* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4e0f0
void HksDynVec::decrement() {
    Block* blk = curBlock;
    ExpListEntry* p = cur;
    ExpListEntry* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            ExpListEntry* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_ExpListEntry

// @f4 0x141a4e260  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:467
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_FunctionGenerationState_4 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct FunctionGenerationState {
    uint8_t data[0x1e10];
};

struct HksDynVec {
    struct Block {
        FunctionGenerationState items[4];
        FunctionGenerationState* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    FunctionGenerationState* cur;
    FunctionGenerationState* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4e260
void HksDynVec::decrement() {
    Block* blk = curBlock;
    FunctionGenerationState* p = cur;
    FunctionGenerationState* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            FunctionGenerationState* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 4) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_FunctionGenerationState_4

// @f4 0x141a4e3d0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:467
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_LoopState {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct LoopState {
    uint8_t data[0x18];
};

struct HksDynVec {
    struct Block {
        LoopState items[4];
        LoopState* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    LoopState* cur;
    LoopState* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4e3d0
void HksDynVec::decrement() {
    Block* blk = curBlock;
    LoopState* p = cur;
    LoopState* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            LoopState* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_LoopState

// @f4 0x141a4e510  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:467
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_TypeInfo {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct TypeInfo {
    uint8_t data[0x18];
};

struct HksDynVec {
    struct Block {
        TypeInfo items[4];
        TypeInfo* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    TypeInfo* cur;
    TypeInfo* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4e510
void HksDynVec::decrement() {
    Block* blk = curBlock;
    TypeInfo* p = cur;
    TypeInfo* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            TypeInfo* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_TypeInfo

// @f4 0x141a4e660  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:182
namespace ns_hkbInternal_hks_GarbageCollector_decrementCheckIncrement {
// src: PC_PDB_2019 0x141a4e660

namespace hkbInternal
{
namespace hks
{

struct VisitData_Header
{
};

// The collector hands its remaining steps to the visitor; only what this check touches is
// declared here.
class GarbageCollector
{
public:
    void decrementCheckIncrement(int amount, VisitData_Header* endOfVisitDataList);

private:
    __declspec(noreturn) void yield(VisitData_Header* endOfVisitDataList);

    int m_target;     // 0x00
    int m_stepsLeft;  // 0x04
    int m_stepLimit;  // 0x08
};

void GarbageCollector::decrementCheckIncrement(int amount, VisitData_Header* endOfVisitDataList)
{
    int newValue = m_stepsLeft - amount;
    if (newValue < m_target)
        yield(endOfVisitDataList);

    m_stepsLeft = newValue;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_GarbageCollector_decrementCheckIncrement

// @f4 0x141a4e6b0  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:59
namespace ns_hkbInternal_hks_FrequencyProfiler_destroy {
namespace hkbInternal {

struct lua_State;

namespace hks {

struct IProfiler {
    virtual ~IProfiler();
    virtual void destroy(lua_State* s) = 0;
};

struct FrequencyProfiler : IProfiler {
    virtual void destroy(lua_State* s);
};

// src: PC_PDB_2019 0x141a4e6b0
void FrequencyProfiler::destroy(lua_State* s) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_FrequencyProfiler_destroy

// @f4 0x141a4e6c0  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:209
namespace ns_hkbInternal_hks_GettableProfiler_destroy {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct Allocator
    {
        void (*release)(void* context, void* object, uint32_t size, uint32_t flags);
        void* context;
    };

    struct lua_State
    {
        uint8_t unknown000[0x10];
        Allocator* allocator;
    };

    namespace hks
    {
        class GettableProfiler
        {
        public:
            virtual void destroy(lua_State* state);
            uint8_t unknown008[8];
            void* slots[14];
        };
    }
}

void hkbInternal_hks_GettableProfiler_destroy(hkbInternal::hks::GettableProfiler* object, hkbInternal::lua_State* s)
{
    for (uint64_t index = 0; index != 14; ++index)
    {
        void*& slot = object->slots[index];
        if (slot != nullptr)
        {
            hkbInternal::Allocator* allocator = s->allocator;
            allocator->release(allocator->context, slot, 0x70, 0);
            slot = nullptr;
        }
    }
}
}   // namespace ns_hkbInternal_hks_GettableProfiler_destroy

// @f4 0x141a4e720  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:42
struct Self {
    uint64_t unk00;
    Self* first;
    Self* second;
};

struct Delegate {
    void (*unk00)(void* obj, void* target, uint32_t size, uint32_t flags);
    void* obj;
};

struct Arg {
    uint64_t unk00;
    uint64_t unk08;
    Delegate* delegate;
};

void hkbInternal_hks_Visitor_Node_destroy(Self* self, Arg* arg)
{
    if (self->first) {
        hkbInternal_hks_Visitor_Node_destroy(self->first, arg);
        self->first = 0;
    }
    if (self->second) {
        hkbInternal_hks_Visitor_Node_destroy(self->second, arg);
        self->second = 0;
    }
    Delegate* delegate = arg->delegate;
    delegate->unk00(delegate->obj, self, 0x18, 0);
}

// @f4 0x141a4e780  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:111
namespace ns_hkbInternal_hks_GettableProfiler_NodeB_destroy {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct HksGlobal
{
    void (*deallocate)(void* context, void* node, uint32_t size, uint32_t flags);
    void* context;
};

struct lua_State
{
    uint8_t unknown000[0x10];
    HksGlobal* deallocator;
};

struct NodeB
{
    void* nodes[14];
    void destroy(lua_State* state);
};

void NodeB::destroy(lua_State* s)
{
    void** slot = nodes;
    uint64_t count = 14;
    do
    {
        void* node = *slot;
        if (node != NULL)
        {
            HksGlobal* deallocator = s->deallocator;
            deallocator->deallocate(deallocator->context, node, 0x70, 0);
            *slot = NULL;
        }
        ++slot;
    } while (--count != 0);
}
}   // namespace ns_hkbInternal_hks_GettableProfiler_NodeB_destroy

// @f4 0x141a4e7e0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:460
namespace ns_hkbInternal_hks_HksDynamicVector_destructDecrement {
struct Object;

struct Object
{
    uint8_t pad0[0x1990];
    void* m1990; // +0x1990
};

void hkbInternal_hks_HksDynamicVector_dtor_Action(void*);
void hkbInternal_hks_HksDynamicVector_decrement_Preprocessor(void*);

void hkbInternal_hks_HksDynamicVector_destructDecrement(Object* apArg1)
{
    hkbInternal_hks_HksDynamicVector_dtor_Action(apArg1->m1990);
    hkbInternal_hks_HksDynamicVector_decrement_Preprocessor(apArg1);
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_destructDecrement

// @f4 0x141a4e840  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:49
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_FrequencyProfiler_dump(int64_t self,uint64_t s,Callback4V UNRECOVERED_JUMPTABLE)
{
                     (*UNRECOVERED_JUMPTABLE)((uint64_t)(s), (uint64_t)("[%10llu] %s\n"), (uint64_t)(*(uint64_t *)(self + 0x10)), (uint64_t)(*(uint64_t *)(self + 8)));
  return;
}

// @f4 0x141a4e860  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:179
namespace ns_hkbInternal_hks_GettableProfiler_dump {
// src: PC_PDB_2019 0x141a4e860
// virtual void hkbInternal::hks::GettableProfiler::dump(lua_State* s, void (*log)(lua_State*, const char*, ...))
// (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): logs the profiler's total and name, then every
// non-zero entry of the operand type frequency table (object type x key type) with its metatable count.

namespace hkbInternal
{
    typedef unsigned __int64 hkUint64;

    // src: PC_PDB_2019 (hkbInternal::lua_State, opaque here)
    struct lua_State;

    // src: PC_PDB_2019 (hkbInternal::hksi_lua_typename)
    const char* hksi_lua_typename(lua_State* s, int t);

    namespace hks
    {
        // src: PC_PDB_2019 (hkbInternal::hks::IProfiler, reduced)
        class IProfiler
        {
        public:
            virtual ~IProfiler();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void dump(lua_State* s, void (*log)(lua_State*, const char*, ...)) = 0;
            // reasoned name: the count printed in front of the profiler's name
            virtual hkUint64 getCount() const;

            const char* m_name;     // 08
        };

        // src: PC_PDB_2019 (hkbInternal::hks::GettableProfiler)
        class GettableProfiler : public IProfiler
        {
        public:
            enum { NUM_TYPES = 14 };    // lua types from LUA_TNONE (-1)

            // src: PC_PDB_2019 (GettableProfiler::NodeA, reduced: counts per key type)
            struct NodeA
            {
                hkUint64 m_freq[NUM_TYPES];
            };

            // src: PC_PDB_2019 (GettableProfiler::NodeB: per object type, the key type table and the metatable count)
            struct NodeB
            {
                NodeA* m_children[NUM_TYPES];   // 00
                hkUint64 m_mtCount[NUM_TYPES];  // 70
            };

            virtual void dump(lua_State* s, void (*log)(lua_State*, const char*, ...));

            NodeB m_operandTypeFreq;    // 10
        };

        void GettableProfiler::dump(lua_State* s, void (*log)(lua_State*, const char*, ...))
        {
            log(s, "[%10llu] %s\n", getCount(), m_name);
            for (unsigned int i = 0; (int)i < NUM_TYPES; ++i)
            {
                if (m_operandTypeFreq.m_children[i])
                {
                    for (int j = 0; j < NUM_TYPES; ++j)
                    {
                        hkUint64 freq = m_operandTypeFreq.m_children[i]->m_freq[j];
                        if (freq)
                        {
                            log(s, "\t\t%s(#mt = %llu)[%s] (%llu)\n", hksi_lua_typename(s, (int)i - 1),
                                m_operandTypeFreq.m_mtCount[i], hksi_lua_typename(s, j - 1), freq);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_GettableProfiler_dump

// @f4 0x141a4e940  Havok/script/vm/virtualmachine/hksstruct.inl:202
namespace ns_hkbInternal_hks_StructInst_ensureBackTableForArrayInsert {
struct Inner {
    uint8_t unk00[0x14];
    uint32_t unk14;
};

struct Sub {
    uint8_t unk00[0x0c];
    uint32_t unk0c;
    uint8_t unk10[8];
    Inner* inner;
};

struct Context {
    uint8_t unk00[0x18];
    Sub* sub;
    uint8_t unk20[8];
    void* cachedResult;
};

struct GarbageCollector {
    uint8_t unk00[0x60];
    uint32_t flag;
};

struct HksGlobal {
    uint8_t unk00[0x58];
    GarbageCollector target;
};

struct lua_State {
    uint8_t unk00[0x10];
    HksGlobal* holder;
};

struct Local {
    uint32_t unk00;
    void* result;
};

extern uint8_t str_Cannot_set_value_for_a_numeric_key_d_on;

void hkbInternal_hksi_luaL_error(lua_State* arg2, void* data, uint32_t arg5, void* inner);
void* hkbInternal_hks_HashTable_Create(lua_State* arg2, uint32_t arg3, uint32_t arg4);
void hkbInternal_hks_GarbageCollector_writeBarrier(GarbageCollector* target, Context* context, Local* local);

void* hkbInternal_hks_StructInst_ensureBackTableForArrayInsert(Context* context, lua_State* s, uint32_t arraySize, uint32_t hashSize, int index)
{
    void* result = context->cachedResult;
    if (result == 0) {
        Sub* sub = context->sub;
        if (sub->unk0c == 0)
            hkbInternal_hksi_luaL_error(s, &str_Cannot_set_value_for_a_numeric_key_d_on, index, &sub->inner->unk14);

        result = hkbInternal_hks_HashTable_Create(s, arraySize, hashSize);

        Local tk;
        tk.unk00 = 5;
        context->cachedResult = result;
        HksGlobal* holder = s->holder;
        tk.result = result;

        GarbageCollector* target = &holder->target;
        if (target->flag == 1)
            hkbInternal_hks_GarbageCollector_writeBarrier(target, context, &tk);
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_StructInst_ensureBackTableForArrayInsert

// @f4 0x141a4e9f0  Havok/script/vm/virtualmachine/hksstruct.inl:228
extern unsigned char str_Cannot_set_key_of_type_s_on_instances_of[];
extern unsigned char hkbInternal_hks_s_compilerTypeName_2[];
void hkbInternal_hks_GarbageCollector_writeBarrier(__int64, __int64, __int64);
void hkbInternal_hksi_luaL_error(__int64, __int64, __int64, __int64);
__int64 hkbInternal_hks_HashTable_Create(__int64, int, int);

__int64 hkbInternal_hks_StructInst_ensureBackTableForInsert(__int64 obj, __int64 obj2, int value, int value2, __int64 obj3)
{
    struct Locals {
        int first;
        int second;
        __int64 third;
    } locals;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value3;
    __int64 result = *(__int64*)(obj + 0x28);
    if (result == 0) {
        ptr = *(__int64*)(obj + 0x18);
        if (*(int*)(ptr + 0xc) == (int)(unsigned int)result) {
            hkbInternal_hksi_luaL_error(obj2, (__int64)str_Cannot_set_key_of_type_s_on_instances_of, *(__int64*)((char*)(__int64)hkbInternal_hks_s_compilerTypeName_2 + (__int64)((unsigned int)*(int*)obj3 & 15) * 8), *(__int64*)(ptr + 0x18) + 20);
        }
        result = hkbInternal_hks_HashTable_Create(obj2, (unsigned int)value, (unsigned int)value2);
        locals.first = 5;
        *(__int64*)(obj + 0x28) = result;
        ptr2 = *(__int64*)(obj2 + 0x10);
        locals.third = result;
        ptr3 = ptr2 + 88;
        value3 = result;
        if (*(int*)(ptr3 + 0x60) == 1) {
            hkbInternal_hks_GarbageCollector_writeBarrier(ptr3, obj, (__int64)&locals);
            result = value3;
        }
    }
    return result;
}

// @f4 0x141a4eab0  Havok/script/vm/virtualmachine/hksstruct.inl:242
namespace ns_hkbInternal_hks_StructInst_ensureBackTableForNumberInsert {
extern const char str_Cannot_set_value_for_a_numeric_key_0_8g[];

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad4;
    void* v;
};

struct lua_State;

int hksi_luaL_error(lua_State* s, const char* fmt, ...);

namespace hks {

class GenericChunkHeader {
public:
    uint8_t pad00[0x10];
};

struct ChunkHeader : public GenericChunkHeader {
};

struct GarbageCollector {
    uint8_t pad00[0x60];
    uint32_t m_gcState;
    void writeBarrier(const GenericChunkHeader* obj, const HksObject* val);
};

struct HksGlobal {
    uint8_t pad00[0x58];
    GarbageCollector m_collector;
};

struct HashTable : public ChunkHeader {
    static HashTable* Create(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    uint8_t pad10[72 - 16];
};

struct InternString {
    uint8_t pad00[0x14];
    char m_data[1];
};

struct StructDef {
    uint8_t pad00[0x0c];
    uint32_t m_flags;
    uint8_t pad10[0x18 - 0x10];
    InternString* m_name;
};

class StructInst : public ChunkHeader {
public:
    HashTable* ensureBackTableForNumberInsert(lua_State* s, unsigned int arraySize, unsigned int hashSize, float key);

    uint8_t pad10[8];
    StructDef* m_def;
    uint8_t pad20[8];
    HashTable* m_backTable;
};

}

struct lua_State : public hks::ChunkHeader {
    hks::HksGlobal* m_global;
};

namespace hks {

// src: PC_PDB_2019 0x141a4eab0
HashTable* StructInst::ensureBackTableForNumberInsert(lua_State* s, unsigned int arraySize, unsigned int hashSize, float key) {
    HashTable* result = m_backTable;
    unsigned int tableHashSize = hashSize;
    unsigned int tableArraySize = arraySize;
    lua_State* state = s;
    StructInst* self = this;

    if (result == nullptr) {
        if (m_def->m_flags == 0) {
            hksi_luaL_error(state, str_Cannot_set_value_for_a_numeric_key_0_8g, (double)key, m_def->m_name->m_data);
        }
        HashTable* t = HashTable::Create(state, tableArraySize, tableHashSize);
        HksObject tk;
        tk.t = 5;
        self->m_backTable = t;
        tk.v = t;
        result = t;
        GarbageCollector* collector = &state->m_global->m_collector;
        if (collector->m_gcState == 1) {
            collector->writeBarrier(self, &tk);
        }
    }
    return result;
}

}
}
}   // namespace ns_hkbInternal_hks_StructInst_ensureBackTableForNumberInsert

// @f4 0x141a4eb60  Havok/script/vm/virtualmachine/hksstruct.inl:215
namespace ns_hkbInternal_hks_StructInst_ensureBackTableForStringInsert {
extern unsigned char str_Key_s_is_not_defined_on_instances_of_str[];
void hkbInternal_hks_GarbageCollector_writeBarrier(__int64, __int64, __int64);
void hkbInternal_hksi_luaL_error(__int64, __int64, __int64, __int64);
__int64 hkbInternal_hks_HashTable_Create(__int64, int, int);

__int64 hkbInternal_hks_StructInst_ensureBackTableForStringInsert(__int64 obj, __int64 s, unsigned int arraySize, unsigned int hashSize, __int64 key)
{
    struct Locals {
        int first;
        int second;
        __int64 third;
    } tk;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value4;
    __int64 result = *(__int64*)(obj + 0x28);
    if (result == 0) {
        ptr = *(__int64*)(obj + 0x18);
        if (*(int*)(ptr + 0xc) == (int)(unsigned int)result) {
            hkbInternal_hksi_luaL_error(s, (__int64)str_Key_s_is_not_defined_on_instances_of_str, key + 20, *(__int64*)(ptr + 0x18) + 20);
        }
        result = hkbInternal_hks_HashTable_Create(s, (unsigned int)arraySize, (unsigned int)hashSize);
        tk.first = 5;
        *(__int64*)(obj + 0x28) = result;
        ptr2 = *(__int64*)(s + 0x10);
        tk.third = result;
        ptr3 = ptr2 + 88;
        value4 = result;
        if (*(int*)(ptr3 + 0x60) == 1) {
            hkbInternal_hks_GarbageCollector_writeBarrier(ptr3, obj, (__int64)&tk);
            result = value4;
        }
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_StructInst_ensureBackTableForStringInsert

// @f4 0x141a4ec90  Havok/script/vm/virtualmachine/string/InternString.cpp:63
namespace ns_hkbInternal_hks_StringTable_findItem {
namespace hkbInternal {
namespace hks {

class InternString {
public:
    unsigned __int64 m_flags;
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[30];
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
    int m_gcState;
};

class StringPinner;

}

struct lua_State {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    hks::HksGlobal* m_global;
};

namespace hks {

class StringTable {
public:
    InternString** m_data;
    unsigned int m_count;
    unsigned int m_mask;
    StringPinner* m_pinnedStrings;

private:
    InternString* findItem(lua_State* s, const char* data, unsigned __int64 length, unsigned int hash);
};

// src: PC_PDB_2019 0x141a4ec90
InternString* StringTable::findItem(lua_State* s, const char* data, unsigned __int64 length, unsigned int hash)
{
    unsigned int idx = hash;
    for (InternString* item = m_data[idx & m_mask]; item; item = m_data[++idx & m_mask]) {
        if (item->m_hash != hash || (item->m_lengthbits & 0x3fffffffffffffffULL) != length)
            continue;
        if (length != 0) {
            bool equal = true;
            unsigned __int64 i = 0;
            do {
                // Q14: loop-invariant m_hash check prevents IV strength reduction on the byte loop
                // and is folded away afterwards against the outer check.
                if (item->m_hash != hash || data[i] != item->m_data[i]) {
                    equal = false;
                    break;
                }
                ++i;
            } while (i < length);
            if (!equal)
                continue;
        }
        // Q14: taking the field address coalesces the GC state load into ecx instead of edx.
        int* gcState = &s->m_global->m_gcState;
        if (*gcState == 2 || *gcState == 3 || *gcState == 4) {
            if (!(item->m_lengthbits & 0x8000000000000000ULL))
                item->m_flags |= 1;
        }
        return item;
    }
    return 0;
}

}
}
}   // namespace ns_hkbInternal_hks_StringTable_findItem
