// Functions of Havok/behavior/custom/classes/reflections/BSTweenerModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141df2c10  Havok/behavior/custom/classes/reflections/BSTweenerModifierReflection.cpp:166
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSTweenerModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSTweenerModifier(void* apThis)
{
	if (apThis)
		BSTweenerModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df2c30  Havok/behavior/custom/classes/reflections/BSTweenerModifierReflection.cpp:172
namespace ns_cleanupLoadedObjectBSTweenerModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSTweenerModifier;

struct BSTweenerModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSTweenerModifier(BSTweenerModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSTweenerModifier

// @f4 0x141df2c40  Havok/behavior/custom/classes/reflections/BSTweenerModifierReflection.cpp:176
namespace ns_getVtableBSTweenerModifier {
// src: PC_PDB_2019 0x141df2c40


class BSTweenerModifier
{
public:
    BSTweenerModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xd0];
};

void* getVtableBSTweenerModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSTweenerModifier u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtableBSTweenerModifier

// @f4 0x142b08f30  Havok/behavior/custom/classes/reflections/BSTweenerModifierReflection.cpp:156
extern unsigned char BSTweenerModifierClass_Members[];
extern const char BSTweenerModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSTweenerModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_BSTweenerModifierClass()
{
    hkClass_ctor(BSTweenerModifierClass, "BSTweenerModifier", hkbModifierClass, 208, 0, 0, 0, 0, BSTweenerModifierClass_Members, 9, BSTweenerModifier_Default, 0, 0, 1);
}

// @f4 0x142b08fa0  Havok/behavior/custom/classes/reflections/BSTweenerModifierReflection.cpp:198
extern const void* BSTweenerModifierTypeInfo;
extern const void* BSTweenerModifierTypeInfo_m_scopedName;
extern void (*BSTweenerModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSTweenerModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSTweenerModifierTypeInfo_m_vtable;
extern unsigned __int64 BSTweenerModifierTypeInfo_m_size;
extern char str_BSTweenerModifier[];
extern char str_BSTweenerModifier_2[];
void* getVtableBSTweenerModifier();
void finishLoadedObjectBSTweenerModifier();
void cleanupLoadedObjectBSTweenerModifier();

void init_BSTweenerModifierTypeInfo()
{
	void* pResult = getVtableBSTweenerModifier();
	BSTweenerModifierTypeInfo = str_BSTweenerModifier;
	BSTweenerModifierTypeInfo_m_scopedName = str_BSTweenerModifier_2;
	BSTweenerModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSTweenerModifier;
	BSTweenerModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSTweenerModifier;
	BSTweenerModifierTypeInfo_m_vtable = pResult;
	BSTweenerModifierTypeInfo_m_size = 0xd0;
}
