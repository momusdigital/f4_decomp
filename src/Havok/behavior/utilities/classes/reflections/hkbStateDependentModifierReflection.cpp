// Functions of Havok/behavior/utilities/classes/reflections/hkbStateDependentModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141def4a0  Havok/behavior/utilities/classes/reflections/hkbStateDependentModifierReflection.cpp:73
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbStateDependentModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbStateDependentModifier(void* apThis)
{
	if (apThis)
		hkbStateDependentModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141def4c0  Havok/behavior/utilities/classes/reflections/hkbStateDependentModifierReflection.cpp:79
namespace ns_cleanupLoadedObjecthkbStateDependentModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbStateDependentModifier;

struct hkbStateDependentModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbStateDependentModifier(hkbStateDependentModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbStateDependentModifier

// @f4 0x141def4d0  Havok/behavior/utilities/classes/reflections/hkbStateDependentModifierReflection.cpp:83
namespace ns_getVtablehkbStateDependentModifier {
// src: PC_PDB_2019 0x141def4d0


class hkbStateDependentModifier
{
public:
    hkbStateDependentModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x90];
};

void* getVtablehkbStateDependentModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbStateDependentModifier u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehkbStateDependentModifier

// @f4 0x142b052b0  Havok/behavior/utilities/classes/reflections/hkbStateDependentModifierReflection.cpp:63
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkbStateDependentModifierClass;
extern const hkClass hkbModifierClass;
extern const hkClassMember hkbStateDependentModifier_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkbStateDependentModifierClass()
{
    hkClass_ctor(&hkbStateDependentModifierClass, "hkbStateDependentModifier", &hkbModifierClass, 0x88,
        0, 0, 0, 0, hkbStateDependentModifier_Members, 5, 0, 0, 0, 0);
}

// @f4 0x142b05320  Havok/behavior/utilities/classes/reflections/hkbStateDependentModifierReflection.cpp:105
extern const void* hkbStateDependentModifierTypeInfo;
extern const void* hkbStateDependentModifierTypeInfo_m_scopedName;
extern void (*hkbStateDependentModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbStateDependentModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbStateDependentModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbStateDependentModifierTypeInfo_m_size;
extern char str_hkbStateDependentModifier[];
extern char str_hkbStateDependentModifier_2[];
void* getVtablehkbStateDependentModifier();
void finishLoadedObjecthkbStateDependentModifier();
void cleanupLoadedObjecthkbStateDependentModifier();

void init_hkbStateDependentModifierTypeInfo()
{
	void* pResult = getVtablehkbStateDependentModifier();
	hkbStateDependentModifierTypeInfo = str_hkbStateDependentModifier;
	hkbStateDependentModifierTypeInfo_m_scopedName = str_hkbStateDependentModifier_2;
	hkbStateDependentModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbStateDependentModifier;
	hkbStateDependentModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbStateDependentModifier;
	hkbStateDependentModifierTypeInfo_m_vtable = pResult;
	hkbStateDependentModifierTypeInfo_m_size = 0x88;
}
