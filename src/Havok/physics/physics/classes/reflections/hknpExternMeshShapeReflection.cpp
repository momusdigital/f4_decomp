// Functions of Havok/physics/physics/classes/reflections/hknpExternMeshShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include "shared/hkTypeInfo.h"

// @f4 0x141e00ac0  Havok/physics/physics/classes/reflections/hknpExternMeshShapeReflection.cpp:85
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpExternMeshShape_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpExternMeshShape(void* apThis)
{
	if (apThis)
		hknpExternMeshShape_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141e00ae0  Havok/physics/physics/classes/reflections/hknpExternMeshShapeReflection.cpp:91
namespace ns_cleanupLoadedObjecthknpExternMeshShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpExternMeshShape;

struct hknpExternMeshShape
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpExternMeshShape(hknpExternMeshShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpExternMeshShape

// @f4 0x141e00af0  Havok/physics/physics/classes/reflections/hknpExternMeshShapeReflection.cpp:95
namespace ns_getVtablehknpExternMeshShape {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x68];
};

void hknpExternMeshShape_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpExternMeshShape()
{
    Result u;
    hknpExternMeshShape_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtablehknpExternMeshShape

// @f4 0x142b0e0d0  Havok/physics/physics/classes/reflections/hknpExternMeshShapeReflection.cpp:75
extern unsigned char hknpExternMeshShape_Members[];
extern unsigned char hknpExternMeshShapeEnums[];
extern unsigned char hknpCompositeShapeClass[];
extern unsigned char hknpExternMeshShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpExternMeshShapeClass()
{
    hkClass_ctor(hknpExternMeshShapeClass, "hknpExternMeshShape", hknpCompositeShapeClass, 112, 0, 0, hknpExternMeshShapeEnums, 1, hknpExternMeshShape_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b0e140  Havok/physics/physics/classes/reflections/hknpExternMeshShapeReflection.cpp:139
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpExternMeshShapeGeometryClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpExternMeshShapeGeometryClass()
{
    hkClass_ctor(hknpExternMeshShapeGeometryClass, "hknpExternMeshShapeGeometry", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// @f4 0x142b0e1a0  Havok/physics/physics/classes/reflections/hknpExternMeshShapeReflection.cpp:117
extern hkTypeInfo hknpExternMeshShapeTypeInfo;
const void* getVtablehknpExternMeshShape();
void finishLoadedObjecthknpExternMeshShape(void* object, int finishing);
void cleanupLoadedObjecthknpExternMeshShape(void* object);

// src: string ("hknpExternMeshShape" type info registration)
void InitTypeInfo_hknpExternMeshShape()
{
    const void* vtable = getVtablehknpExternMeshShape();
    hknpExternMeshShapeTypeInfo.typeName = "hknpExternMeshShape";
    hknpExternMeshShapeTypeInfo.scopedName = "!hknpExternMeshShape";
    hknpExternMeshShapeTypeInfo.finishLoadedObject = finishLoadedObjecthknpExternMeshShape;
    hknpExternMeshShapeTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthknpExternMeshShape;
    hknpExternMeshShapeTypeInfo.vtable = vtable;
    hknpExternMeshShapeTypeInfo.size = 0x70;
}
