// Functions of Havok/behavior/behavior/classes/reflections/hkbTransformVectorModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de86e0  Havok/behavior/behavior/classes/reflections/hkbTransformVectorModifierReflection.cpp:185
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbTransformVectorModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbTransformVectorModifier(void* apThis)
{
	if (apThis)
		hkbTransformVectorModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de8700  Havok/behavior/behavior/classes/reflections/hkbTransformVectorModifierReflection.cpp:191
namespace ns_cleanupLoadedObjecthkbTransformVectorModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbTransformVectorModifier;

struct hkbTransformVectorModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbTransformVectorModifier(hkbTransformVectorModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbTransformVectorModifier

// @f4 0x141de8710  Havok/behavior/behavior/classes/reflections/hkbTransformVectorModifierReflection.cpp:195
namespace ns_getVtablehkbTransformVectorModifier {
// src: PC_PDB_2019 0x141de8710
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// The flag Havok's finish-loaded constructors take.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int flag) : m_flag(flag) {}

    int m_flag; // 0x00
};

class hkbTransformVectorModifier
{
public:
    hkbTransformVectorModifier(hkFinishLoadedObjectFlag flag);

    void* m_pFirst;               // 0x00
    unsigned char m_rest[0xa0];   // 0x08
};

// Builds the modifier and yields its first word.
void* getVtablehkbTransformVectorModifier()
{
    hkbTransformVectorModifier u(hkFinishLoadedObjectFlag(0));
    return u.m_pFirst;
}
}   // namespace ns_getVtablehkbTransformVectorModifier

// @f4 0x142b002b0  Havok/behavior/behavior/classes/reflections/hkbTransformVectorModifierReflection.cpp:175
extern const char hkbTransformVectorModifier_Default[];
extern unsigned char hkbTransformVectorModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbTransformVectorModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void init_hkbTransformVectorModifierClass()
{
    hkClass_ctor(hkbTransformVectorModifierClass, "hkbTransformVectorModifier", hkbModifierClass, 176, 0, 0, 0, 0, hkbTransformVectorModifierClass_Members, 8, hkbTransformVectorModifier_Default, 0, 0, 0);
}

// @f4 0x142b00320  Havok/behavior/behavior/classes/reflections/hkbTransformVectorModifierReflection.cpp:217
extern const void* hkbTransformVectorModifierTypeInfo;
extern const void* hkbTransformVectorModifierTypeInfo_m_scopedName;
extern void (*hkbTransformVectorModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbTransformVectorModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbTransformVectorModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbTransformVectorModifierTypeInfo_m_size;
extern char str_hkbTransformVectorModifier[];
extern char str_hkbTransformVectorModifier_2[];
void* getVtablehkbTransformVectorModifier();
void finishLoadedObjecthkbTransformVectorModifier();
void cleanupLoadedObjecthkbTransformVectorModifier();

void init_hkbTransformVectorModifierTypeInfo()
{
	void* pResult = getVtablehkbTransformVectorModifier();
	hkbTransformVectorModifierTypeInfo = str_hkbTransformVectorModifier;
	hkbTransformVectorModifierTypeInfo_m_scopedName = str_hkbTransformVectorModifier_2;
	hkbTransformVectorModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbTransformVectorModifier;
	hkbTransformVectorModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbTransformVectorModifier;
	hkbTransformVectorModifierTypeInfo_m_vtable = pResult;
	hkbTransformVectorModifierTypeInfo_m_size = 0xb0;
}
