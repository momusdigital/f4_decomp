// Functions of Havok/physics/physics/classes/reflections/hknpShapeInstanceReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include "shared/hkRefObj.h"

// @f4 0x141a5e740  Havok/physics/physics/classes/reflections/hknpShapeInstanceReflection.cpp:84
extern unsigned char hknpShapeInstanceClass[];

void* hknpShapeInstance_staticClass()
{
    return hknpShapeInstanceClass;
}

// @f4 0x141a5e750  Havok/physics/physics/classes/reflections/hknpShapeInstanceReflection.cpp:91
void finishLoadedObjecthknpShapeInstance()
{
}

// @f4 0x141a5e760  Havok/physics/physics/classes/reflections/hknpShapeInstanceReflection.cpp:97
// src: PC_PDB_2019 0x141a5e760

struct hkbClipTrigger {
    uint8_t unk00[0x50];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* p) {
    if (p->m_pntr) {
        p->m_pntr->removeReference();
    }
    p->m_pntr = nullptr;
}

// @f4 0x142ae7680  Havok/physics/physics/classes/reflections/hknpShapeInstanceReflection.cpp:81
extern unsigned char hknpShapeInstance_Members[];
extern unsigned char hknpShapeInstanceEnums[];
extern unsigned char hknpShapeInstanceClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpShapeInstanceClass()
{
    hkClass_ctor(hknpShapeInstanceClass, "hknpShapeInstance", 0, 128, 0, 0, hknpShapeInstanceEnums, 1, hknpShapeInstance_Members, 6, 0, 0, 0, 1);
}
