// Functions of Havok/physics/physics/classes/reflections/hknpBodyQualityReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e0a150  Havok/physics/physics/classes/reflections/hknpBodyQualityReflection.cpp:100
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpBodyQuality() {
}

// @f4 0x142b12f80  Havok/physics/physics/classes/reflections/hknpBodyQualityReflection.cpp:90
extern unsigned char hknpBodyQualityEnums[];
extern unsigned char hknpBodyQualityClass_Members[];
extern unsigned char hknpBodyQualityClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpBodyQualityClass()
{
    hkClass_ctor(hknpBodyQualityClass, "hknpBodyQuality", 0, 16, 0, 0, hknpBodyQualityEnums, 1, hknpBodyQualityClass_Members, 4, 0, 0, 0, 1);
}

// @f4 0x142b12ff0  Havok/physics/physics/classes/reflections/hknpBodyQualityReflection.cpp:71
extern "C" uint64_t hknpBodyQualityFlagsEnumEnum;
extern "C" uint64_t hknpBodyQualityClass_Members_1_m_enum;
extern "C" uint64_t hknpBodyQualityClass_Members_2_m_enum;

extern "C" void init_hknpBodyQualityClass_Members()
{
    uint64_t value = hknpBodyQualityFlagsEnumEnum;
    hknpBodyQualityClass_Members_1_m_enum = value;
    hknpBodyQualityClass_Members_2_m_enum = value;
}
