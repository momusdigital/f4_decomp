// Functions of Havok/behavior/behavior/classes/reflections/hkbComputeDirectionModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de10b0  Havok/behavior/behavior/classes/reflections/hkbComputeDirectionModifierReflection.cpp:185
extern unsigned char hkbComputeDirectionModifierClass[];

void* hkbComputeDirectionModifier_staticClass()
{
    return hkbComputeDirectionModifierClass;
}

// @f4 0x141de10c0  Havok/behavior/behavior/classes/reflections/hkbComputeDirectionModifierReflection.cpp:192
void hkbComputeDirectionModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbComputeDirectionModifier(void* object)
{
    if (object != 0)
        hkbComputeDirectionModifier_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141de10e0  Havok/behavior/behavior/classes/reflections/hkbComputeDirectionModifierReflection.cpp:198
namespace ns_cleanupLoadedObjecthkbComputeDirectionModifier {
struct hkbComputeDirectionModifier;

struct hkbComputeDirectionModifier
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbComputeDirectionModifier(hkbComputeDirectionModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbComputeDirectionModifier

// @f4 0x141de10f0  Havok/behavior/behavior/classes/reflections/hkbComputeDirectionModifierReflection.cpp:202
// src: REASONED 0x141de10f0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbComputeDirectionModifier
{
public:
    hkbComputeDirectionModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[152];
};

void* getDefaulthkbComputeDirectionModifierName()
{
    hkbComputeDirectionModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}

// @f4 0x142afa9c0  Havok/behavior/behavior/classes/reflections/hkbComputeDirectionModifierReflection.cpp:182
extern unsigned char hkbComputeDirectionModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbComputeDirectionModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbComputeDirectionModifierClass()
{
    hkClass_ctor(hkbComputeDirectionModifierClass, "hkbComputeDirectionModifier", hkbModifierClass, 160, 0, 0, 0, 0, hkbComputeDirectionModifier_Members, 11, 0, 0, 0, 0);
}

// @f4 0x142afaa30  Havok/behavior/behavior/classes/reflections/hkbComputeDirectionModifierReflection.cpp:224
extern const void* hkbComputeDirectionModifierTypeInfo;
extern const void* hkbComputeDirectionModifierTypeInfo_m_scopedName;
extern void (*hkbComputeDirectionModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbComputeDirectionModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbComputeDirectionModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbComputeDirectionModifierTypeInfo_m_size;
extern char str_hkbComputeDirectionModifier[];
extern char str_hkbComputeDirectionModifier_2[];
void* getVtablehkbComputeDirectionModifier();
void finishLoadedObjecthkbComputeDirectionModifier();
void cleanupLoadedObjecthkbComputeDirectionModifier();

void init_hkbComputeDirectionModifierTypeInfo()
{
	void* pResult = getVtablehkbComputeDirectionModifier();
	hkbComputeDirectionModifierTypeInfo = str_hkbComputeDirectionModifier;
	hkbComputeDirectionModifierTypeInfo_m_scopedName = str_hkbComputeDirectionModifier_2;
	hkbComputeDirectionModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbComputeDirectionModifier;
	hkbComputeDirectionModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbComputeDirectionModifier;
	hkbComputeDirectionModifierTypeInfo_m_vtable = pResult;
	hkbComputeDirectionModifierTypeInfo_m_size = 0xa0;
}
