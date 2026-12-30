// Functions of Havok/physics/physics/classes/reflections/hknpCompressedMeshShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141e04070  Havok/physics/physics/classes/reflections/hknpCompressedMeshShapeReflection.cpp:75
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpCompressedMeshShape_ctor(void* apThis);

void finishLoadedObjecthknpCompressedMeshShape(void* apThis)
{
	if (apThis)
		hknpCompressedMeshShape_ctor(apThis);
}

// @f4 0x141e04090  Havok/physics/physics/classes/reflections/hknpCompressedMeshShapeReflection.cpp:81
namespace ns_cleanupLoadedObjecthknpCompressedMeshShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpCompressedMeshShape;

struct hknpCompressedMeshShape
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpCompressedMeshShape(hknpCompressedMeshShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpCompressedMeshShape

// @f4 0x141e040a0  Havok/physics/physics/classes/reflections/hknpCompressedMeshShapeReflection.cpp:85
namespace ns_getVtablehknpCompressedMeshShape {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x98];
};

void hknpCompressedMeshShape_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpCompressedMeshShape()
{
    Result u;
    hknpCompressedMeshShape_ctor(&u, 0);
    return u.value;
}
}   // namespace ns_getVtablehknpCompressedMeshShape

// @f4 0x142b0fb10  Havok/physics/physics/classes/reflections/hknpCompressedMeshShapeReflection.cpp:65
extern unsigned char hknpCompressedMeshShape_Members[];
extern unsigned char hknpCompositeShapeClass[];
extern unsigned char hknpCompressedMeshShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpCompressedMeshShapeClass()
{
    hkClass_ctor(hknpCompressedMeshShapeClass, "hknpCompressedMeshShape", hknpCompositeShapeClass, 160, 0, 0, 0, 0, hknpCompressedMeshShape_Members, 5, 0, 0, 0, 5);
}

// @f4 0x142b0fb80  Havok/physics/physics/classes/reflections/hknpCompressedMeshShapeReflection.cpp:107
namespace ns_init_hknpCompressedMeshShapeTypeInfo {
void finishLoadedObjecthknpCompressedMeshShape(void* object);
void cleanupLoadedObjecthknpCompressedMeshShape(void* object);
void* getVtablehknpCompressedMeshShape();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hknpCompressedMeshShapeTypeInfo;

// Registers the Havok type info for hknpCompressedMeshShape (src: STRING "hknpCompressedMeshShape").
void init_hknpCompressedMeshShapeTypeInfo()
{
    void* classInfo = getVtablehknpCompressedMeshShape();
    hknpCompressedMeshShapeTypeInfo.name = "hknpCompressedMeshShape";
    hknpCompressedMeshShapeTypeInfo.scopedName = "!hknpCompressedMeshShape";
    hknpCompressedMeshShapeTypeInfo.finishLoaded = finishLoadedObjecthknpCompressedMeshShape;
    hknpCompressedMeshShapeTypeInfo.cleanupLoaded = cleanupLoadedObjecthknpCompressedMeshShape;
    hknpCompressedMeshShapeTypeInfo.classInfo = classInfo;
    hknpCompressedMeshShapeTypeInfo.size = 0xa0;
}
}   // namespace ns_init_hknpCompressedMeshShapeTypeInfo
