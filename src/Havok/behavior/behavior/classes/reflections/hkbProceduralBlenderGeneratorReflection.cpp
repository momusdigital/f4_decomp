// Functions of Havok/behavior/behavior/classes/reflections/hkbProceduralBlenderGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142af9750  Havok/behavior/behavior/classes/reflections/hkbProceduralBlenderGeneratorReflection.cpp:59
extern unsigned char hkbProceduralBlenderGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbProceduralBlenderGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbProceduralBlenderGeneratorClass()
{
    hkClass_ctor(hkbProceduralBlenderGeneratorClass, "hkbProceduralBlenderGenerator", hkbGeneratorClass, 144, 0, 0, 0, 0, hkbProceduralBlenderGenerator_Members, 1, 0, 0, 0, 0);
}
