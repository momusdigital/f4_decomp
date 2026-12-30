// Functions of Havok/behavior/utilities/classes/reflections/hkbGravityModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141dee590  Havok/behavior/utilities/classes/reflections/hkbGravityModifierReflection.cpp:115
namespace ns_finishLoadedObjecthkbGravityModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbGravityModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbGravityModifier(void* p)
{
	if (p)
		hkbGravityModifier_ctor_hkFinishLoadedObjectFlag(p);
}
}   // namespace ns_finishLoadedObjecthkbGravityModifier

// @f4 0x141dee5b0  Havok/behavior/utilities/classes/reflections/hkbGravityModifierReflection.cpp:121
namespace ns_cleanupLoadedObjecthkbGravityModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbGravityModifier;

struct hkbGravityModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGravityModifier(hkbGravityModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbGravityModifier

// @f4 0x141dee5c0  Havok/behavior/utilities/classes/reflections/hkbGravityModifierReflection.cpp:125
namespace ns_getVtablehkbGravityModifier {
// src: PC_PDB_2019 0x141dee5c0


class hkbGravityModifier
{
public:
	hkbGravityModifier(hkFinishLoadedObjectFlag flag);

private:
	unsigned char m_state[0xA0];
};

void* getVtablehkbGravityModifier()
{
	hkFinishLoadedObjectFlag flag = { 0 };
	hkbGravityModifier u(flag);
	return *(void**)&u;
}
}   // namespace ns_getVtablehkbGravityModifier

// @f4 0x142b04a80  Havok/behavior/utilities/classes/reflections/hkbGravityModifierReflection.cpp:105
// hkClass constructor used by the Havok reflection registration.
extern void* hkClass_ctor(void* self, const char* className, const void* parentClass, int objectSize,
                           const void* arg5, int arg6, const void* arg7, int arg8,
                           const void* arg9, int arg10, const void* arg11, const void* arg12, int arg13,
                           int arg14);

extern const unsigned char hkbGravityModifier_Members[];
extern const unsigned char hkbGravityModifier_Default[];
extern const char str_hkbGravityModifier[];  // "hkbGravityModifier"
extern unsigned char hkbModifierClass[];
extern unsigned char hkbGravityModifierClass[];

// Dynamic initializer for 'hkbGravityModifierClass'  // src: PDB 1.10.155
// Constructs the hkClass reflection descriptor for the hkbGravityModifier
// behavior node: class name, base class (hkbModifierClass), object size (160),
// member table with 4 members, and the default instance.
void init_hkbGravityModifierClass()
{
	hkClass_ctor(hkbGravityModifierClass, str_hkbGravityModifier, hkbModifierClass, 160, nullptr, 0, nullptr, 0, hkbGravityModifier_Members, 4,
	              hkbGravityModifier_Default, nullptr, 0, 0);
}

// @f4 0x142b04af0  Havok/behavior/utilities/classes/reflections/hkbGravityModifierReflection.cpp:147
namespace ns_init_hkbGravityModifierTypeInfo {
extern const void* hkbGravityModifierTypeInfo;
extern const void* hkbGravityModifierTypeInfo_m_scopedName;
extern void (*hkbGravityModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbGravityModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbGravityModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbGravityModifierTypeInfo_m_size;
extern char str_hkbGravityModifier[];
extern char str_hkbGravityModifier_2[];
void* getVtablehkbGravityModifier();
void finishLoadedObjecthkbGravityModifier();
void cleanupLoadedObjecthkbGravityModifier();

void init_hkbGravityModifierTypeInfo()
{
	void* pResult = getVtablehkbGravityModifier();
	hkbGravityModifierTypeInfo = str_hkbGravityModifier;
	hkbGravityModifierTypeInfo_m_scopedName = str_hkbGravityModifier_2;
	hkbGravityModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbGravityModifier;
	hkbGravityModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbGravityModifier;
	hkbGravityModifierTypeInfo_m_vtable = pResult;
	hkbGravityModifierTypeInfo_m_size = 0xa0;
}
}   // namespace ns_init_hkbGravityModifierTypeInfo
