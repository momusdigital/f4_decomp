// Functions of Havok/physics/physics/classes/reflections/hknpConvexShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df15e0  Havok/physics/physics/classes/reflections/hknpConvexShapeReflection.cpp:71
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpConvexShape_ctor(void* apThis);

void finishLoadedObjecthknpConvexShape(void* apThis)
{
	if (apThis)
		hknpConvexShape_ctor(apThis);
}

// @f4 0x141df1600  Havok/physics/physics/classes/reflections/hknpConvexShapeReflection.cpp:77
namespace ns_cleanupLoadedObjecthknpConvexShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpConvexShape;

struct hknpConvexShape
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpConvexShape(hknpConvexShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpConvexShape

// @f4 0x141df1610  Havok/physics/physics/classes/reflections/hknpConvexShapeReflection.cpp:81
namespace ns_getVtablehknpConvexShape {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void hknpConvexShape_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpConvexShape()
{
    Result u;
    hknpConvexShape_ctor(&u, 0);
    return u.value;
}
}   // namespace ns_getVtablehknpConvexShape

// @f4 0x142b074b0  Havok/physics/physics/classes/reflections/hknpConvexShapeReflection.cpp:61
extern unsigned char hknpConvexShape_Members[];
extern unsigned char hknpShapeClass[];
extern unsigned char hknpConvexShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpConvexShapeClass()
{
    hkClass_ctor(hknpConvexShapeClass, "hknpConvexShape", hknpShapeClass, 64, 0, 0, 0, 0, hknpConvexShape_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b07520  Havok/physics/physics/classes/reflections/hknpConvexShapeReflection.cpp:103
extern const char* hknpConvexShapeTypeInfo;
extern const char* hknpConvexShapeTypeInfo_m_scopedName;
extern void* hknpConvexShapeTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpConvexShapeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpConvexShapeTypeInfo_m_vtable;
extern unsigned __int64 hknpConvexShapeTypeInfo_m_size;
void* getVtablehknpConvexShape();
void finishLoadedObjecthknpConvexShape(void* apObject);
void cleanupLoadedObjecthknpConvexShape(void* apObject);

void init_hknpConvexShapeTypeInfo()
{
	void* pType = getVtablehknpConvexShape();
	hknpConvexShapeTypeInfo = "hknpConvexShape";
	hknpConvexShapeTypeInfo_m_scopedName = "!hknpConvexShape";
	hknpConvexShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpConvexShape;
	hknpConvexShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpConvexShape;
	hknpConvexShapeTypeInfo_m_vtable = pType;
	hknpConvexShapeTypeInfo_m_size = 0x40;
}
