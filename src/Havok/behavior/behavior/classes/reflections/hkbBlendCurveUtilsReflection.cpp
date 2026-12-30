// Functions of Havok/behavior/behavior/classes/reflections/hkbBlendCurveUtilsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a570  Havok/behavior/behavior/classes/reflections/hkbBlendCurveUtilsReflection.cpp:68
namespace ns_hkbBlendCurveUtils_staticClass {
extern unsigned char hkbBlendCurveUtilsClass[];

void* hkbBlendCurveUtils_staticClass()
{
    return hkbBlendCurveUtilsClass;
}
}   // namespace ns_hkbBlendCurveUtils_staticClass

// @f4 0x141a6a580  Havok/behavior/behavior/classes/reflections/hkbBlendCurveUtilsReflection.cpp:75
class hkBaseObject {
public:
    virtual void cleanupLoadedObjecthkbBlendCurveUtils();
};

// src: PC_PDB_2019 0x141a6a580
void hkBaseObject::cleanupLoadedObjecthkbBlendCurveUtils() {}

// @f4 0x142ae8310  Havok/behavior/behavior/classes/reflections/hkbBlendCurveUtilsReflection.cpp:65
extern char hkbBlendCurveUtilsEnums[];
extern char hkbBlendCurveUtilsClass[];
void hkClass_ctor(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkbBlendCurveUtils (hkClass_ctor).
void init_hkbBlendCurveUtilsClass()
{
    hkClass_ctor(hkbBlendCurveUtilsClass, "hkbBlendCurveUtils", 0, 1, 0, 0, hkbBlendCurveUtilsEnums, 1, 0, 0, 0, 0, 0, 0);
}
