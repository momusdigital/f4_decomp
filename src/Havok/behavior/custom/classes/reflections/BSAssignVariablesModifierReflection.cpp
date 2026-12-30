// Functions of Havok/behavior/custom/classes/reflections/BSAssignVariablesModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141df0620  Havok/behavior/custom/classes/reflections/BSAssignVariablesModifierReflection.cpp:757
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSAssignVariablesModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSAssignVariablesModifier(void* apThis)
{
	if (apThis)
		BSAssignVariablesModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df0640  Havok/behavior/custom/classes/reflections/BSAssignVariablesModifierReflection.cpp:763
namespace ns_cleanupLoadedObjectBSAssignVariablesModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSAssignVariablesModifier;

struct BSAssignVariablesModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSAssignVariablesModifier(BSAssignVariablesModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSAssignVariablesModifier

// @f4 0x141df0650  Havok/behavior/custom/classes/reflections/BSAssignVariablesModifierReflection.cpp:767
namespace ns_getVtableBSAssignVariablesModifier {
// src: PC_PDB_2019 0x141df0650


class BSAssignVariablesModifier
{
public:
    BSAssignVariablesModifier(hkFinishLoadedObjectFlag flag);

private:
    uint8_t m_body[0x118];
};

const void* getVtableBSAssignVariablesModifier()
{
    BSAssignVariablesModifier u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtableBSAssignVariablesModifier

// @f4 0x142b06050  Havok/behavior/custom/classes/reflections/BSAssignVariablesModifierReflection.cpp:747
extern unsigned char BSAssignVariablesModifierClass_Members[];
extern unsigned char BSAssignVariablesModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSAssignVariablesModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSAssignVariablesModifierClass()
{
    hkClass_ctor(BSAssignVariablesModifierClass, "BSAssignVariablesModifier", hkbModifierClass, 280, 0, 0, 0, 0, BSAssignVariablesModifierClass_Members, 48, BSAssignVariablesModifier_Default, 0, 0, 1);
}

// @f4 0x142b060c0  Havok/behavior/custom/classes/reflections/BSAssignVariablesModifierReflection.cpp:789
extern const char* BSAssignVariablesModifierTypeInfo;
extern const char* BSAssignVariablesModifierTypeInfo_m_scopedName;
extern void* BSAssignVariablesModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* BSAssignVariablesModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* BSAssignVariablesModifierTypeInfo_m_vtable;
extern unsigned __int64 BSAssignVariablesModifierTypeInfo_m_size;
void* getVtableBSAssignVariablesModifier();
void finishLoadedObjectBSAssignVariablesModifier(void* apObject);
void cleanupLoadedObjectBSAssignVariablesModifier(void* apObject);

void init_BSAssignVariablesModifierTypeInfo()
{
	void* pType = getVtableBSAssignVariablesModifier();
	BSAssignVariablesModifierTypeInfo = "BSAssignVariablesModifier";
	BSAssignVariablesModifierTypeInfo_m_scopedName = "!BSAssignVariablesModifier";
	BSAssignVariablesModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSAssignVariablesModifier;
	BSAssignVariablesModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSAssignVariablesModifier;
	BSAssignVariablesModifierTypeInfo_m_vtable = pType;
	BSAssignVariablesModifierTypeInfo_m_size = 0x118;
}
