#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbVariableValue.h"

struct hkbRoleAttribute {
  short m_role, m_flags;
};
class hkbVariableInfo {
public:
  enum VariableType { VARIABLE_TYPE_INVALID = -1, VARIABLE_TYPE_BOOL, VARIABLE_TYPE_INT8, VARIABLE_TYPE_INT16, VARIABLE_TYPE_INT32, VARIABLE_TYPE_REAL, VARIABLE_TYPE_POINTER };
  hkbRoleAttribute m_role;
  hkEnum<VariableType, hkInt8> m_type;
};
struct hkbVariableBounds {
  hkbVariableValue m_min;
  hkbVariableValue m_max;
};
namespace hkTrait { template<> struct IsPodType<hkbVariableBounds> : public TypeIsPod {}; }
struct hkbBehaviorGraphStringData {
  char pad[0x30];
  hkArray<hkStringPtr> m_variableNames;
};
class hkbVariableValueSet {
public:
  int addObject(hkReferencedObject *obj);
};
class hkbBehaviorGraphData {
public:
  int addVariableObject(const char *name, hkReferencedObject *obj);
  char pad0[0x20];
  hkArray<hkbVariableInfo> m_variableInfos;
  char pad1[0x20];
  hkArray<hkbVariableBounds> m_variableBounds;
  hkbVariableValueSet *m_variableInitialValues;
  hkbBehaviorGraphStringData *m_stringData;
};

// src: PC_PDB_2019 0x1419af900
int hkbBehaviorGraphData::addVariableObject(const char *name, hkReferencedObject *obj)
{
  hkbVariableInfo info;
  info.m_type = hkbVariableInfo::VARIABLE_TYPE_POINTER;
  info.m_role.m_role = 0;
  info.m_role.m_flags = 0;
  m_stringData->m_variableNames.pushBack(name);
  m_variableInfos.pushBack(info);

  hkbVariableBounds bounds;
  bounds.m_min.m_value = 0;
  bounds.m_max.m_value = 0;
  m_variableBounds.pushBack(bounds);

  return m_variableInitialValues->addObject(obj);
}
