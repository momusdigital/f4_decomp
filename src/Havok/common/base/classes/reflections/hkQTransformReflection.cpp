// Functions of Havok/common/base/classes/reflections/hkQTransformReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de8b90  Havok/common/base/classes/reflections/hkQTransformReflection.cpp:56
namespace ns_hkQTransform_staticClass {
extern unsigned char hkQTransformClass[];

void* hkQTransform_staticClass()
{
    return hkQTransformClass;
}
}   // namespace ns_hkQTransform_staticClass

// @f4 0x141de8ba0  Havok/common/base/classes/reflections/hkQTransformReflection.cpp:63
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkQTransform() {
}

// @f4 0x141de8bb0  Havok/common/base/classes/reflections/hkQTransformReflection.cpp:69
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkQTransform() {
}

// @f4 0x141de8bc0  Havok/common/base/math/qtransform/hkQTransform.inl:30
namespace ns_hkQTransform_ctor {
class hkQTransform {
public:
    hkQTransform(class hkFinishLoadedObjectFlag);
};

hkQTransform::hkQTransform(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hkQTransform_ctor

// @f4 0x141de8bd0  Havok/common/base/math/qtransform/hkQTransformf.inl:31
struct Obj
{
    void* hkQTransformf_ctor();
};

void* Obj::hkQTransformf_ctor()
{
    return this;
}

// @f4 0x141de8be0  Havok/common/base/math/qtransform/hkQTransform.h:25
namespace ns_hkQTransform_operator_new {
// src: PC_PDB_2019 0x141de8be0
class hkQTransform {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkQTransform::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkQTransform_operator_new

// @f4 0x142b00970  Havok/common/base/classes/reflections/hkQTransformReflection.cpp:53
void hkClass_ctor(void* record, const char* name, void* parent, uint32_t size, void* first, int firstCount, void* second, int secondCount, void* third, int thirdCount, void* fourth, void* fifth, int sixthCount, int flags);

extern char hkQTransformClass;
extern char hkQTransformfClass;

// Static initializer: registers the hkQTransform class description.
void init_hkQTransformClass()
{
    hkClass_ctor(&hkQTransformClass, "hkQTransform", &hkQTransformfClass, 0x20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);
}
