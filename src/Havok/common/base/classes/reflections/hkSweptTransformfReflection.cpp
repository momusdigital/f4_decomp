// Functions of Havok/common/base/classes/reflections/hkSweptTransformfReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8d40  Havok/common/base/classes/reflections/hkSweptTransformfReflection.cpp:62
namespace ns_hkSweptTransformf_staticClass {
extern unsigned char hkSweptTransformfClass[];

void* hkSweptTransformf_staticClass()
{
    return hkSweptTransformfClass;
}
}   // namespace ns_hkSweptTransformf_staticClass

// @f4 0x141de8d50  Havok/common/base/classes/reflections/hkSweptTransformfReflection.cpp:69
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkSweptTransformf() {
}

// @f4 0x142b00c40  Havok/common/base/classes/reflections/hkSweptTransformfReflection.cpp:59
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkSweptTransformfClass;
extern const hkClassMember hkSweptTransformfClass_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
                      const hkClassInterface* interfaces, int32_t interfaceCount,
                      const hkClassEnum* enums, int32_t enumCount,
                      const hkClassMember* members, int32_t memberCount,
                      const void* defaults, const hkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hkSweptTransformfClass()
{
    hkClass_ctor(&hkSweptTransformfClass, "hkSweptTransformf", nullptr, 0x50,
                  nullptr, 0, nullptr, 0, hkSweptTransformfClass_Members, 5, nullptr, nullptr, 0, 0);
}
