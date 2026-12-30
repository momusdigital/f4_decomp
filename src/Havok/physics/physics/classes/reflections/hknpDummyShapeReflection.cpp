// Functions of Havok/physics/physics/classes/reflections/hknpDummyShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141e06030  Havok/physics/physics/classes/reflections/hknpDummyShapeReflection.cpp:72
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpDummyShape_ctor(void* apThis);

void finishLoadedObjecthknpDummyShape(void* apThis)
{
	if (apThis)
		hknpDummyShape_ctor(apThis);
}

// @f4 0x141e06050  Havok/physics/physics/classes/reflections/hknpDummyShapeReflection.cpp:78
namespace ns_cleanupLoadedObjecthknpDummyShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpDummyShape;

struct hknpDummyShape
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpDummyShape(hknpDummyShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpDummyShape

// @f4 0x141e06060  Havok/physics/physics/classes/reflections/hknpDummyShapeReflection.cpp:82
void hknpDummyShape_ctor(void* pObject, int flag);

void* getVtablehknpDummyShape()
{
    char object[0x60];
    hknpDummyShape_ctor(object, 0);
    return *(void**)object;
}

// @f4 0x142b10760  Havok/physics/physics/classes/reflections/hknpDummyShapeReflection.cpp:62
extern unsigned char hknpDummyShape_Members[];
extern unsigned char hknpShapeClass[];
extern unsigned char hknpDummyShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpDummyShapeClass()
{
    hkClass_ctor(hknpDummyShapeClass, "hknpDummyShape", hknpShapeClass, 96, 0, 0, 0, 0, hknpDummyShape_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b107d0  Havok/physics/physics/classes/reflections/hknpDummyShapeReflection.cpp:104
namespace ns_init_hknpDummyShapeTypeInfo {
// The class information registered for the dummy shape.  src: reasoned name
struct ClassInfo {
    const char* name;      // 0x00
    const char* typeName;  // 0x08
    void* destroy;         // 0x10
    void* create;          // 0x18
    void* type;            // 0x20
    size_t size;           // 0x28
};

extern "C" ClassInfo hknpDummyShapeTypeInfo;
extern "C" char str_hknpDummyShape[];  // "hknpDummyShape"
extern "C" char str_hknpDummyShape_2[];  // "!hknpDummyShape"
extern "C" void* finishLoadedObjecthknpDummyShape;
extern "C" void* cleanupLoadedObjecthknpDummyShape;
extern "C" void* getVtablehknpDummyShape();

// Fills in the dummy shape's class information.  src: reasoned name
void RegisterDummyShape()
{
    void* type = getVtablehknpDummyShape();
    hknpDummyShapeTypeInfo.size = 0x60;
    hknpDummyShapeTypeInfo.name = str_hknpDummyShape;
    hknpDummyShapeTypeInfo.typeName = str_hknpDummyShape_2;
    hknpDummyShapeTypeInfo.destroy = &finishLoadedObjecthknpDummyShape;
    hknpDummyShapeTypeInfo.create = &cleanupLoadedObjecthknpDummyShape;
    hknpDummyShapeTypeInfo.type = type;
}
}   // namespace ns_init_hknpDummyShapeTypeInfo
