// Functions of Havok/behavior/custom/classes/reflections/BSTimerModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141df2ba0  Havok/behavior/custom/classes/reflections/BSTimerModifierReflection.cpp:129
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSTimerModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSTimerModifier(void* apThis)
{
	if (apThis)
		BSTimerModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df2bc0  Havok/behavior/custom/classes/reflections/BSTimerModifierReflection.cpp:135
namespace ns_cleanupLoadedObjectBSTimerModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct BSTimerModifier;

struct BSTimerModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSTimerModifier(BSTimerModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSTimerModifier

// @f4 0x141df2bd0  Havok/behavior/custom/classes/reflections/BSTimerModifierReflection.cpp:139
namespace ns_getVtableBSTimerModifier {

class BSTimerModifier {
public:
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    BSTimerModifier(hkFinishLoadedObjectFlag flag) throw();
    char pad[0x80];
};

// src: PC_PDB_2019 0x141df2bd0
const void* getVtableBSTimerModifier() {
    union {
        void* ptr;
        char buf[sizeof(BSTimerModifier)];
    } u;
    new (u.buf) BSTimerModifier(hkFinishLoadedObjectFlag());
    return u.ptr;
}
}   // namespace ns_getVtableBSTimerModifier

// @f4 0x142b08e60  Havok/behavior/custom/classes/reflections/BSTimerModifierReflection.cpp:119
extern unsigned char BSTimerModifierClass_Members[];
extern unsigned char BSTimerModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSTimerModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_BSTimerModifierClass()
{
    hkClass_ctor(BSTimerModifierClass, "BSTimerModifier", hkbModifierClass, 120, 0, 0, 0, 0, BSTimerModifierClass_Members, 4, BSTimerModifier_Default, 0, 0, 0);
}

// @f4 0x142b08ed0  Havok/behavior/custom/classes/reflections/BSTimerModifierReflection.cpp:161
extern const void* BSTimerModifierTypeInfo;
extern const void* BSTimerModifierTypeInfo_m_scopedName;
extern void (*BSTimerModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSTimerModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSTimerModifierTypeInfo_m_vtable;
extern unsigned __int64 BSTimerModifierTypeInfo_m_size;
extern char str_BSTimerModifier[];
extern char str_BSTimerModifier_2[];
void* getVtableBSTimerModifier();
void finishLoadedObjectBSTimerModifier();
void cleanupLoadedObjectBSTimerModifier();

void init_BSTimerModifierTypeInfo()
{
	void* pResult = getVtableBSTimerModifier();
	BSTimerModifierTypeInfo = str_BSTimerModifier;
	BSTimerModifierTypeInfo_m_scopedName = str_BSTimerModifier_2;
	BSTimerModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSTimerModifier;
	BSTimerModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSTimerModifier;
	BSTimerModifierTypeInfo_m_vtable = pResult;
	BSTimerModifierTypeInfo_m_size = 0x78;
}
