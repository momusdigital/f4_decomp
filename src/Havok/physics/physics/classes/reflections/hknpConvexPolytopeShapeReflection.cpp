// Functions of Havok/physics/physics/classes/reflections/hknpConvexPolytopeShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3dd0  Havok/physics/physics/classes/reflections/hknpConvexPolytopeShapeReflection.cpp:70
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpConvexPolytopeShapeFace() {
}

// @f4 0x141de3de0  Havok/physics/physics/classes/reflections/hknpConvexPolytopeShapeReflection.cpp:120
void hknpConvexPolytopeShape_ctor(void* object);

void finishLoadedObjecthknpConvexPolytopeShape(void* object)
{
    if (object != 0)
        hknpConvexPolytopeShape_ctor(object);
}

// @f4 0x141de3e00  Havok/physics/physics/classes/reflections/hknpConvexPolytopeShapeReflection.cpp:126
namespace ns_cleanupLoadedObjecthknpConvexPolytopeShape {
struct hknpConvexPolytopeShape;

struct hknpConvexPolytopeShape
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpConvexPolytopeShape(hknpConvexPolytopeShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpConvexPolytopeShape

// @f4 0x141de3e10  Havok/physics/physics/classes/reflections/hknpConvexPolytopeShapeReflection.cpp:130
namespace ns_getVtablehknpConvexPolytopeShape {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hknpConvexPolytopeShape
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;

    hknpConvexPolytopeShape(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de3e10
void* getVtablehknpConvexPolytopeShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hknpConvexPolytopeShape u(flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehknpConvexPolytopeShape

// @f4 0x142afc520  Havok/physics/physics/classes/reflections/hknpConvexPolytopeShapeReflection.cpp:110
extern unsigned char hknpConvexPolytopeShape_Members[];
extern unsigned char hknpConvexPolytopeShapeClass[];
extern unsigned char hknpConvexShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpConvexPolytopeShapeClass()
{
    hkClass_ctor(hknpConvexPolytopeShapeClass, "hknpConvexPolytopeShape", hknpConvexShapeClass, 80, 0, 0, 0, 0, hknpConvexPolytopeShape_Members, 3, 0, 0, 0, 1);
}

// @f4 0x142afc590  Havok/physics/physics/classes/reflections/hknpConvexPolytopeShapeReflection.cpp:60
extern unsigned char hknpConvexPolytopeShape_FaceClass_Members[];
extern unsigned char hknpConvexPolytopeShapeFaceClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpConvexPolytopeShapeFaceClass()
{
    hkClass_ctor(hknpConvexPolytopeShapeFaceClass, "hknpConvexPolytopeShapeFace", 0, 4, 0, 0, 0, 0, hknpConvexPolytopeShape_FaceClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142afc5f0  Havok/physics/physics/classes/reflections/hknpConvexPolytopeShapeReflection.cpp:152
extern const void* hknpConvexPolytopeShapeTypeInfo;
extern const void* hknpConvexPolytopeShapeTypeInfo_m_scopedName;
extern void (*hknpConvexPolytopeShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpConvexPolytopeShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpConvexPolytopeShapeTypeInfo_m_vtable;
extern unsigned __int64 hknpConvexPolytopeShapeTypeInfo_m_size;
extern char str_hknpConvexPolytopeShape[];
extern char str_hknpConvexPolytopeShape_2[];
void* getVtablehknpConvexPolytopeShape();
void finishLoadedObjecthknpConvexPolytopeShape();
void cleanupLoadedObjecthknpConvexPolytopeShape();

void init_hknpConvexPolytopeShapeTypeInfo()
{
	void* pResult = getVtablehknpConvexPolytopeShape();
	hknpConvexPolytopeShapeTypeInfo = str_hknpConvexPolytopeShape;
	hknpConvexPolytopeShapeTypeInfo_m_scopedName = str_hknpConvexPolytopeShape_2;
	hknpConvexPolytopeShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpConvexPolytopeShape;
	hknpConvexPolytopeShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpConvexPolytopeShape;
	hknpConvexPolytopeShapeTypeInfo_m_vtable = pResult;
	hknpConvexPolytopeShapeTypeInfo_m_size = 0x50;
}
