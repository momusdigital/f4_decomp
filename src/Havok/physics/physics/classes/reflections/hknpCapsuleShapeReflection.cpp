// Functions of Havok/physics/physics/classes/reflections/hknpCapsuleShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "shared/hkTypeInfo.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141dea060  Havok/physics/physics/classes/reflections/hknpCapsuleShapeReflection.cpp:61
extern unsigned char hknpCapsuleShapeClass[];

void* hknpCapsuleShape_staticClass()
{
    return hknpCapsuleShapeClass;
}

// @f4 0x141dea070  Havok/physics/physics/classes/reflections/hknpCapsuleShapeReflection.cpp:68
void hknpCapsuleShape_ctor(void* object);

void finishLoadedObjecthknpCapsuleShape(void* object)
{
    if (object != 0)
        hknpCapsuleShape_ctor(object);
}

// @f4 0x141dea090  Havok/physics/physics/classes/reflections/hknpCapsuleShapeReflection.cpp:74
namespace ns_cleanupLoadedObjecthknpCapsuleShape {
struct hknpCapsuleShape;

struct hknpCapsuleShape
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpCapsuleShape(hknpCapsuleShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpCapsuleShape

// @f4 0x141dea0a0  Havok/physics/physics/classes/reflections/hknpCapsuleShapeReflection.cpp:78
namespace ns_getVtablehknpCapsuleShape {
// src: PC_PDB_2019 0x141dea0a0


class hknpCapsuleShape
{
public:
    hknpCapsuleShape(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x70];
};

void* getVtablehknpCapsuleShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hknpCapsuleShape u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehknpCapsuleShape

// @f4 0x142b01f00  Havok/physics/physics/classes/reflections/hknpCapsuleShapeReflection.cpp:58
extern unsigned char hknpCapsuleShapeClass_Members[];
extern unsigned char hknpConvexPolytopeShapeClass[];
extern unsigned char hknpCapsuleShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpCapsuleShapeClass()
{
    hkClass_ctor(hknpCapsuleShapeClass, "hknpCapsuleShape", hknpConvexPolytopeShapeClass, 112, 0, 0, 0, 0, hknpCapsuleShapeClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b01f70  Havok/physics/physics/classes/reflections/hknpCapsuleShapeReflection.cpp:100
extern hkTypeInfo hknpCapsuleShapeTypeInfo;
const void* getVtablehknpCapsuleShape();
void finishLoadedObjecthknpCapsuleShape(void* object, int finishing);
void cleanupLoadedObjecthknpCapsuleShape(void* object);

// src: string ("hknpCapsuleShape" type info registration)
void InitTypeInfo_hknpCapsuleShape()
{
    const void* vtable = getVtablehknpCapsuleShape();
    hknpCapsuleShapeTypeInfo.typeName = "hknpCapsuleShape";
    hknpCapsuleShapeTypeInfo.scopedName = "!hknpCapsuleShape";
    hknpCapsuleShapeTypeInfo.finishLoadedObject = finishLoadedObjecthknpCapsuleShape;
    hknpCapsuleShapeTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthknpCapsuleShape;
    hknpCapsuleShapeTypeInfo.vtable = vtable;
    hknpCapsuleShapeTypeInfo.size = 0x70;
}
