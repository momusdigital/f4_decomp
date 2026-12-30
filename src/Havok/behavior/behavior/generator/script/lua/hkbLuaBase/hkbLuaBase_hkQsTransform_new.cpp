#include "hkPlanarPrelude.h"
class hkQsTransformf;
class hkQuaternionf;
class hkVector4f;
extern int hkbInternal_lua_gettop(void *s);
extern class hkQsTransformf &hkbLuaBase_hkQsTransform_push(void *L,
                                           class hkQsTransformf const &a);
extern bool hkbLuaBase_hkQsTransform_isType(void *L, int i);
extern class hkQsTransformf &hkbLuaBase_hkQsTransform_check(void *L, int i);
extern bool hkbLuaBase_hkVector4_isType(void *L, int i);
extern class hkVector4f &hkbLuaBase_hkVector4_check(void *L, int i);
extern bool hkbLuaBase_hkQuaternion_isType(void *L, int i);
extern class hkQuaternionf &hkbLuaBase_hkQuaternion_check(void *L, int i);
extern int hkbInternal_lua_isnumber(void *s, int index);
extern float hkbLuaBase_hkReal_check(void *L, int i);
extern void hkQuaternionf_setAxisAngle_float(hkQuaternionf *self, class hkVector4f const &axis,
                          float angle);
extern bool hkbLuaBase_hkReal_isType(void *L, int i);
extern int hkbInternal_luaL_error(void *s, char const *fmt, ...);
extern const hkQsTransformf hkQsTransformf_identityStorage_2;
extern const char str_hkQsTranform_can_only_be_initialized_fro[];
namespace hkbInternal {
struct lua_State;
}
class hkbLuaBase {
public:
  static int hkQsTransform_new(hkbInternal::lua_State *);
};
// src: PC_PDB_2019 0x141a00b80
int hkbLuaBase::hkQsTransform_new(hkbInternal::lua_State *L) {
  int argc = hkbInternal_lua_gettop(L);
  if (argc == 0)
    hkbLuaBase_hkQsTransform_push(L, hkQsTransformf_identityStorage_2);
  else if (argc == 1) {
    if (hkbLuaBase_hkQsTransform_isType(L, 1))
      hkbLuaBase_hkQsTransform_push(L, hkbLuaBase_hkQsTransform_check(L, 1));
    else if (hkbLuaBase_hkVector4_isType(L, 1)) {
      hkQsTransformf &t = hkbLuaBase_hkQsTransform_push(L, hkQsTransformf_identityStorage_2);
      t.m_translation = hkbLuaBase_hkVector4_check(L, 1);
    } else if (hkbLuaBase_hkQuaternion_isType(L, 1)) {
      hkQsTransformf &t = hkbLuaBase_hkQsTransform_push(L, hkQsTransformf_identityStorage_2);
      t.m_rotation = hkbLuaBase_hkQuaternion_check(L, 1);
    } else
      hkbInternal_luaL_error(L, str_hkQsTranform_can_only_be_initialized_fro);
  } else if (argc == 2) {
    if (hkbInternal_lua_isnumber(L, 2)) {
      hkVector4f axis = hkbLuaBase_hkVector4_check(L, 1);
      float angle = hkbLuaBase_hkReal_check(L, 2);
      hkQsTransformf &t = hkbLuaBase_hkQsTransform_push(L, hkQsTransformf_identityStorage_2);
      hkQuaternionf_setAxisAngle_float(&t.m_rotation, axis, angle);
    } else if (hkbLuaBase_hkQuaternion_isType(L, 2)) {
      hkVector4f pos = hkbLuaBase_hkVector4_check(L, 1);
      hkQuaternionf rot = hkbLuaBase_hkQuaternion_check(L, 2);
      hkQsTransformf &t = hkbLuaBase_hkQsTransform_push(L, hkQsTransformf_identityStorage_2);
      t.m_translation = pos;
      t.m_rotation = rot;
    } else
      hkbInternal_luaL_error(L, str_hkQsTranform_can_only_be_initialized_fro);
  } else if (argc == 3) {
    if (hkbInternal_lua_isnumber(L, 1)) {
      float z = hkbLuaBase_hkReal_check(L, 3);
      float y = hkbLuaBase_hkReal_check(L, 2);
      float x = hkbLuaBase_hkReal_check(L, 1);
      hkQsTransformf &t = hkbLuaBase_hkQsTransform_push(L, hkQsTransformf_identityStorage_2);
      t.m_translation.set(x, y, z);
    } else if (hkbLuaBase_hkVector4_isType(L, 1) && hkbLuaBase_hkVector4_isType(L, 2) &&
               hkbLuaBase_hkReal_isType(L, 3)) {
      hkVector4f axis = hkbLuaBase_hkVector4_check(L, 2);
      float angle = hkbLuaBase_hkReal_check(L, 3);
      hkQsTransformf &t = hkbLuaBase_hkQsTransform_push(L, hkQsTransformf_identityStorage_2);
      t.m_translation = hkbLuaBase_hkVector4_check(L, 1);
      hkQuaternionf_setAxisAngle_float(&t.m_rotation, axis, angle);
    } else if (hkbLuaBase_hkVector4_isType(L, 1) && hkbLuaBase_hkVector4_isType(L, 2) &&
               hkbLuaBase_hkVector4_isType(L, 3)) {
      hkVector4f pos = hkbLuaBase_hkVector4_check(L, 1);
      hkQuaternionf rot = hkbLuaBase_hkQuaternion_check(L, 2);
      hkVector4f scale = hkbLuaBase_hkVector4_check(L, 3);
      hkQsTransformf &t = hkbLuaBase_hkQsTransform_push(L, hkQsTransformf_identityStorage_2);
      t.m_translation = pos;
      t.m_rotation = rot;
      t.m_scale = scale;
    } else
      hkbInternal_luaL_error(L, str_hkQsTranform_can_only_be_initialized_fro);
  } else if (argc == 4) {
    hkQuaternionf rot;
    rot.m_vec.set(hkbLuaBase_hkReal_check(L, 1), hkbLuaBase_hkReal_check(L, 2), hkbLuaBase_hkReal_check(L, 3),
                  hkbLuaBase_hkReal_check(L, 4));
    hkbLuaBase_hkQsTransform_push(L, hkQsTransformf_identityStorage_2).m_rotation = rot;
  } else
    hkbInternal_luaL_error(L, str_hkQsTranform_can_only_be_initialized_fro);
  return 1;
}
