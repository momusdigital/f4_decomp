// Functions of Havok/behavior/behavior/classes/reflections/hkbManualSelectorTransitionEffectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5530  Havok/behavior/behavior/classes/reflections/hkbManualSelectorTransitionEffectReflection.cpp:137
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbManualSelectorTransitionEffect_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbManualSelectorTransitionEffect(void* apThis)
{
	if (apThis)
		hkbManualSelectorTransitionEffect_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de5550  Havok/behavior/behavior/classes/reflections/hkbManualSelectorTransitionEffectReflection.cpp:143
namespace ns_cleanupLoadedObjecthkbManualSelectorTransitionEffect {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbManualSelectorTransitionEffect;

struct hkbManualSelectorTransitionEffect
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbManualSelectorTransitionEffect(hkbManualSelectorTransitionEffect* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbManualSelectorTransitionEffect

// @f4 0x141de5560  Havok/behavior/behavior/classes/reflections/hkbManualSelectorTransitionEffectReflection.cpp:147
void hkbManualSelectorTransitionEffect_ctor_hkFinishLoadedObjectFlag(void* buffer, uint32_t flags);

void* getVtablehkbManualSelectorTransitionEffect()
{
    uint8_t buffer[0xF0];
    hkbManualSelectorTransitionEffect_ctor_hkFinishLoadedObjectFlag(buffer, 0);
    return *(void**)buffer;
}

// @f4 0x142afdb90  Havok/behavior/behavior/classes/reflections/hkbManualSelectorTransitionEffectReflection.cpp:127
extern unsigned char hkbManualSelectorTransitionEffect_Members[];
extern unsigned char hkbManualSelectorTransitionEffect_Attributes[];
extern unsigned char hkbManualSelectorTransitionEffect_Default[];
extern unsigned char hkbTransitionEffectClass[];
extern unsigned char hkbManualSelectorTransitionEffectClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, void*, int, int);

void init_hkbManualSelectorTransitionEffectClass()
{
    hkClass_ctor(hkbManualSelectorTransitionEffectClass, "hkbManualSelectorTransitionEffect", hkbTransitionEffectClass, 232, 0, 0, 0, 0, hkbManualSelectorTransitionEffect_Members, 7, hkbManualSelectorTransitionEffect_Default, hkbManualSelectorTransitionEffect_Attributes, 0, 0);
}

// @f4 0x142afdc10  Havok/behavior/behavior/classes/reflections/hkbManualSelectorTransitionEffectReflection.cpp:169
namespace ns_init_hkbManualSelectorTransitionEffectTypeInfo {
void finishLoadedObjecthkbManualSelectorTransitionEffect(void* object);
void cleanupLoadedObjecthkbManualSelectorTransitionEffect(void* object);
void* getVtablehkbManualSelectorTransitionEffect();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hkbManualSelectorTransitionEffectTypeInfo;

// Registers the Havok type info for hkbManualSelectorTransitionEffect (src: STRING "hkbManualSelectorTransitionEffect").
void init_hkbManualSelectorTransitionEffectTypeInfo()
{
    void* classInfo = getVtablehkbManualSelectorTransitionEffect();
    hkbManualSelectorTransitionEffectTypeInfo.name = "hkbManualSelectorTransitionEffect";
    hkbManualSelectorTransitionEffectTypeInfo.scopedName = "!hkbManualSelectorTransitionEffect";
    hkbManualSelectorTransitionEffectTypeInfo.finishLoaded = finishLoadedObjecthkbManualSelectorTransitionEffect;
    hkbManualSelectorTransitionEffectTypeInfo.cleanupLoaded = cleanupLoadedObjecthkbManualSelectorTransitionEffect;
    hkbManualSelectorTransitionEffectTypeInfo.classInfo = classInfo;
    hkbManualSelectorTransitionEffectTypeInfo.size = 0xe8;
}
}   // namespace ns_init_hkbManualSelectorTransitionEffectTypeInfo
