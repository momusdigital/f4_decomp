// Functions of Havok/behavior/behavior/classes/reflections/hkbHandIkControlsModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4570  Havok/behavior/behavior/classes/reflections/hkbHandIkControlsModifierReflection.cpp:124
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbHandIkControlsModifierHand() {
}

// @f4 0x141de4580  Havok/behavior/behavior/classes/reflections/hkbHandIkControlsModifierReflection.cpp:130
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbHandIkControlsModifierHand() {
}

// @f4 0x141de4590  Havok/behavior/behavior/classes/reflections/hkbHandIkControlsModifierReflection.cpp:189
void hkbHandIkControlsModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbHandIkControlsModifier(void* object)
{
    if (object != 0)
        hkbHandIkControlsModifier_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141de45b0  Havok/behavior/behavior/classes/reflections/hkbHandIkControlsModifierReflection.cpp:195
namespace ns_cleanupLoadedObjecthkbHandIkControlsModifier {
struct hkbHandIkControlsModifier;

struct hkbHandIkControlsModifier
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbHandIkControlsModifier(hkbHandIkControlsModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbHandIkControlsModifier

// @f4 0x141de45c0  Havok/behavior/behavior/classes/reflections/hkbHandIkControlsModifierReflection.cpp:199
namespace ns_getVtablehkbHandIkControlsModifier {
// The flag a Havok object constructor is given for a plain construction.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;   // 0x00
};

// A behavior graph modifier: the first member is its table pointer.
class hkbHandIkControlsModifier
{
public:
    hkbHandIkControlsModifier(hkFinishLoadedObjectFlag finishLoadedObjectFlag);

    void* m_first;            // 0x00
    uint8_t m_rest[0x60];     // 0x08
};

// src: PC_PDB_2019 0x141de45c0
void* getVtablehkbHandIkControlsModifier()
{
    hkbHandIkControlsModifier u((hkFinishLoadedObjectFlag()));
    return u.m_first;
}
}   // namespace ns_getVtablehkbHandIkControlsModifier

// @f4 0x142afce10  Havok/behavior/behavior/classes/reflections/hkbHandIkControlsModifierReflection.cpp:179
extern unsigned char hkbHandIkControlsModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbHandIkControlsModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbHandIkControlsModifierClass()
{
    hkClass_ctor(hkbHandIkControlsModifierClass, "hkbHandIkControlsModifier", hkbModifierClass, 104, 0, 0, 0, 0, hkbHandIkControlsModifierClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142afce80  Havok/behavior/behavior/classes/reflections/hkbHandIkControlsModifierReflection.cpp:114
extern unsigned char hkbHandIkControlsModifier_HandClass_Members[];
extern unsigned char hkbHandIkControlsModifierHand_Default[];
extern unsigned char hkbHandIkControlsModifierHandClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbHandIkControlsModifierHandClass()
{
    hkClass_ctor(hkbHandIkControlsModifierHandClass, "hkbHandIkControlsModifierHand", 0, 112, 0, 0, 0, 0, hkbHandIkControlsModifier_HandClass_Members, 3, hkbHandIkControlsModifierHand_Default, 0, 0, 0);
}

// @f4 0x142afcef0  Havok/behavior/behavior/classes/reflections/hkbHandIkControlsModifierReflection.cpp:221
extern const void* hkbHandIkControlsModifierTypeInfo;
extern const void* hkbHandIkControlsModifierTypeInfo_m_scopedName;
extern void (*hkbHandIkControlsModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbHandIkControlsModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbHandIkControlsModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbHandIkControlsModifierTypeInfo_m_size;
extern char str_hkbHandIkControlsModifier[];
extern char str_hkbHandIkControlsModifier_2[];
void* getVtablehkbHandIkControlsModifier();
void finishLoadedObjecthkbHandIkControlsModifier();
void cleanupLoadedObjecthkbHandIkControlsModifier();

void init_hkbHandIkControlsModifierTypeInfo()
{
	void* pResult = getVtablehkbHandIkControlsModifier();
	hkbHandIkControlsModifierTypeInfo = str_hkbHandIkControlsModifier;
	hkbHandIkControlsModifierTypeInfo_m_scopedName = str_hkbHandIkControlsModifier_2;
	hkbHandIkControlsModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbHandIkControlsModifier;
	hkbHandIkControlsModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbHandIkControlsModifier;
	hkbHandIkControlsModifierTypeInfo_m_vtable = pResult;
	hkbHandIkControlsModifierTypeInfo_m_size = 0x68;
}
