// Functions of Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141de0550  Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectReflection.cpp:212
extern unsigned char hkbBlendingTransitionEffectClass[];

void* hkbBlendingTransitionEffect_staticClass()
{
    return hkbBlendingTransitionEffectClass;
}

// @f4 0x141de0560  Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectReflection.cpp:219
void hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbBlendingTransitionEffect(void* object)
{
    if (object != 0)
        hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141de0580  Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectReflection.cpp:225
namespace ns_cleanupLoadedObjecthkbBlendingTransitionEffect {
struct hkbBlendingTransitionEffect;

struct hkbBlendingTransitionEffect
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbBlendingTransitionEffect(hkbBlendingTransitionEffect* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBlendingTransitionEffect

// @f4 0x141de0590  Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectReflection.cpp:229
namespace ns_getVtablehkbBlendingTransitionEffect {
void hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag(void* pObject, int flag);

void* getVtablehkbBlendingTransitionEffect()
{
    char u[0x140];
    hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag(u, 0);
    return *(void**)u;
}
}   // namespace ns_getVtablehkbBlendingTransitionEffect

// @f4 0x142af9e60  Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectReflection.cpp:152
extern void* hkbBlendCurveUtilsBlendCurveEnum;
extern void* hkbBlendingTransitionEffectEndModeEnum;
extern void* hkbBlendingTransitionEffectFlagBitsEnum;
extern void* hkbBlendingTransitionEffect_Members_2_m_enum;
extern void* hkbBlendingTransitionEffect_Members_3_m_enum;
extern void* hkbBlendingTransitionEffect_Members_4_m_enum;

void* init_hkbBlendingTransitionEffect_Members()
{
    hkbBlendingTransitionEffect_Members_2_m_enum = hkbBlendingTransitionEffectFlagBitsEnum;
    hkbBlendingTransitionEffect_Members_3_m_enum = hkbBlendingTransitionEffectEndModeEnum;
    hkbBlendingTransitionEffect_Members_4_m_enum = hkbBlendCurveUtilsBlendCurveEnum;
    return hkbBlendCurveUtilsBlendCurveEnum;
}

// @f4 0x142af9e90  Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectReflection.cpp:209
extern unsigned char hkbBlendingTransitionEffectEnums[];
extern unsigned char hkbBlendingTransitionEffect_Default[];
extern unsigned char hkbBlendingTransitionEffect_Members[];
extern unsigned char hkbTransitionEffectClass[];
extern unsigned char hkbBlendingTransitionEffectClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbBlendingTransitionEffectClass()
{
    hkClass_ctor(hkbBlendingTransitionEffectClass, "hkbBlendingTransitionEffect", hkbTransitionEffectClass, 320, 0, 0, hkbBlendingTransitionEffectEnums, 2, hkbBlendingTransitionEffect_Members, 19, hkbBlendingTransitionEffect_Default, 0, 0, 2);
}

// @f4 0x142af9f10  Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectReflection.cpp:251
namespace ns_init_hkbBlendingTransitionEffectTypeInfo {
extern const char* hkbBlendingTransitionEffectTypeInfo;
extern const char* hkbBlendingTransitionEffectTypeInfo_m_scopedName;
extern void* hkbBlendingTransitionEffectTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbBlendingTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbBlendingTransitionEffectTypeInfo_m_vtable;
extern unsigned __int64 hkbBlendingTransitionEffectTypeInfo_m_size;
void* getVtablehkbBlendingTransitionEffect();
void finishLoadedObjecthkbBlendingTransitionEffect(void* apObject);
void cleanupLoadedObjecthkbBlendingTransitionEffect(void* apObject);

void init_hkbBlendingTransitionEffectTypeInfo()
{
	void* pType = getVtablehkbBlendingTransitionEffect();
	hkbBlendingTransitionEffectTypeInfo = "hkbBlendingTransitionEffect";
	hkbBlendingTransitionEffectTypeInfo_m_scopedName = "!hkbBlendingTransitionEffect";
	hkbBlendingTransitionEffectTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBlendingTransitionEffect;
	hkbBlendingTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBlendingTransitionEffect;
	hkbBlendingTransitionEffectTypeInfo_m_vtable = pType;
	hkbBlendingTransitionEffectTypeInfo_m_size = 0x140;
}
}   // namespace ns_init_hkbBlendingTransitionEffectTypeInfo
