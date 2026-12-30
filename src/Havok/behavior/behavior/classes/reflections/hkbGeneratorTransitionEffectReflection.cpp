// Functions of Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141de40d0  Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectReflection.cpp:196
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbGeneratorTransitionEffect_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbGeneratorTransitionEffect(void* apThis)
{
	if (apThis)
		hkbGeneratorTransitionEffect_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de40f0  Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectReflection.cpp:202
namespace ns_cleanupLoadedObjecthkbGeneratorTransitionEffect {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbGeneratorTransitionEffect;

struct hkbGeneratorTransitionEffect
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGeneratorTransitionEffect(hkbGeneratorTransitionEffect* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbGeneratorTransitionEffect

// @f4 0x141de4100  Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectReflection.cpp:206
namespace ns_getVtablehkbGeneratorTransitionEffect {
// src: REASONED - constructs an hkbGeneratorTransitionEffect on the stack (zeroed finish flag) and
// returns the pointer-sized field at its start.


class hkbGeneratorTransitionEffect
{
public:
    hkbGeneratorTransitionEffect(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0x1a];   // 0x08
};

void *getVtablehkbGeneratorTransitionEffect()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbGeneratorTransitionEffect u(flag);
    return u.m_first;
}
}   // namespace ns_getVtablehkbGeneratorTransitionEffect

// @f4 0x142afc820  Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectReflection.cpp:186
extern unsigned char hkbGeneratorTransitionEffect_Members[];
extern unsigned char hkbGeneratorTransitionEffectEnums[];
extern unsigned char hkbGeneratorTransitionEffect_Default[];
extern unsigned char hkbTransitionEffectClass[];
extern unsigned char hkbGeneratorTransitionEffectClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbGeneratorTransitionEffectClass()
{
    hkClass_ctor(hkbGeneratorTransitionEffectClass, "hkbGeneratorTransitionEffect", hkbTransitionEffectClass, 216, 0, 0, hkbGeneratorTransitionEffectEnums, 3, hkbGeneratorTransitionEffect_Members, 15, hkbGeneratorTransitionEffect_Default, 0, 0, 3);
}

// @f4 0x142afc8a0  Havok/behavior/behavior/classes/reflections/hkbGeneratorTransitionEffectReflection.cpp:228
extern const char* hkbGeneratorTransitionEffectTypeInfo;
extern const char* hkbGeneratorTransitionEffectTypeInfo_m_scopedName;
extern void* hkbGeneratorTransitionEffectTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbGeneratorTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbGeneratorTransitionEffectTypeInfo_m_vtable;
extern unsigned __int64 hkbGeneratorTransitionEffectTypeInfo_m_size;
void* getVtablehkbGeneratorTransitionEffect();
void finishLoadedObjecthkbGeneratorTransitionEffect(void* apObject);
void cleanupLoadedObjecthkbGeneratorTransitionEffect(void* apObject);

void init_hkbGeneratorTransitionEffectTypeInfo()
{
	void* pType = getVtablehkbGeneratorTransitionEffect();
	hkbGeneratorTransitionEffectTypeInfo = "hkbGeneratorTransitionEffect";
	hkbGeneratorTransitionEffectTypeInfo_m_scopedName = "!hkbGeneratorTransitionEffect";
	hkbGeneratorTransitionEffectTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbGeneratorTransitionEffect;
	hkbGeneratorTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbGeneratorTransitionEffect;
	hkbGeneratorTransitionEffectTypeInfo_m_vtable = pType;
	hkbGeneratorTransitionEffectTypeInfo_m_size = 0xd8;
}
