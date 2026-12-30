// Functions of Havok/physics/physics/classes/reflections/hknpMotionCinfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a710  Havok/physics/physics/classes/reflections/hknpMotionCinfoReflection.cpp:107
void finishLoadedObjecthknpMotionCinfo()
{
}

// @f4 0x141a6a720  Havok/physics/physics/classes/reflections/hknpMotionCinfoReflection.cpp:113
void cleanupLoadedObjecthknpMotionCinfo()
{
}

// @f4 0x141a6a730  Havok/physics/physics/dynamics/motion/hknpMotionCinfo.h:31
// src: PC_PDB_2019 0x141a6a730
struct hknpMotionCinfo_ctor_hkFinishLoadedObjectFlag
{
    hknpMotionCinfo_ctor_hkFinishLoadedObjectFlag();
};

hknpMotionCinfo_ctor_hkFinishLoadedObjectFlag::hknpMotionCinfo_ctor_hkFinishLoadedObjectFlag()
{
}

// @f4 0x141a6a740  Havok/physics/physics/dynamics/motion/hknpMotionCinfo.h:24
// src: PC_PDB_2019 0x141a6a740  static void* hknpMotionCinfo::operator new(unsigned __int64, void* p)
void* hknpMotionCinfo_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x142ae8500  Havok/physics/physics/classes/reflections/hknpMotionCinfoReflection.cpp:97
extern unsigned char hknpMotionCinfoClass_Members[];
extern unsigned char hknpMotionCinfo_Default[];
extern unsigned char hknpMotionCinfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hknpMotionCinfoClass()
{
    hkClass_ctor(hknpMotionCinfoClass, "hknpMotionCinfo", 0, 112, 0, 0, 0, 0, hknpMotionCinfoClass_Members, 11, hknpMotionCinfo_Default, 0, 0, 1);
}
