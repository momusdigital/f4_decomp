// Functions of Havok/physics/physics/classes/reflections/hknpTriangleShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141dee2b0  Havok/physics/physics/classes/reflections/hknpTriangleShapeReflection.cpp:63
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpTriangleShape_ctor(void* apThis);

void finishLoadedObjecthknpTriangleShape(void* apThis)
{
	if (apThis)
		hknpTriangleShape_ctor(apThis);
}

// @f4 0x141dee2d0  Havok/physics/physics/classes/reflections/hknpTriangleShapeReflection.cpp:69
namespace ns_cleanupLoadedObjecthknpTriangleShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpTriangleShape;

struct hknpTriangleShape
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpTriangleShape(hknpTriangleShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpTriangleShape

// @f4 0x141dee2e0  Havok/physics/physics/classes/reflections/hknpTriangleShapeReflection.cpp:73
namespace ns_getVtablehknpTriangleShape {
// src: PC_PDB_2019 0x141dee2e0
// getVtablehknpTriangleShape
// Returns the vtable pointer a freshly constructed triangle shape carries in its
// first word.


class hknpTriangleShape
{
public:
    hknpTriangleShape(hkFinishLoadedObjectFlag flag);

    void* m_vtable;                  // 0x00, set by the constructor
    unsigned char m_data[0x48];      // 0x08
};

void* getVtablehknpTriangleShape()
{
    hknpTriangleShape u((hkFinishLoadedObjectFlag()));
    return u.m_vtable;
}
}   // namespace ns_getVtablehknpTriangleShape

// @f4 0x142b04620  Havok/physics/physics/classes/reflections/hknpTriangleShapeReflection.cpp:53
extern unsigned char hknpConvexPolytopeShapeClass[];
extern unsigned char hknpTriangleShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void init_hknpTriangleShapeClass()
{
    hkClass_ctor(hknpTriangleShapeClass, "hknpTriangleShape", hknpConvexPolytopeShapeClass, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
}

// @f4 0x142b04680  Havok/physics/physics/classes/reflections/hknpTriangleShapeReflection.cpp:95
extern const void* hknpTriangleShapeTypeInfo;
extern const void* hknpTriangleShapeTypeInfo_m_scopedName;
extern void (*hknpTriangleShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpTriangleShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpTriangleShapeTypeInfo_m_vtable;
extern unsigned __int64 hknpTriangleShapeTypeInfo_m_size;
extern char str_hknpTriangleShape[];
extern char str_hknpTriangleShape_2[];
void* getVtablehknpTriangleShape();
void finishLoadedObjecthknpTriangleShape();
void cleanupLoadedObjecthknpTriangleShape();

void init_hknpTriangleShapeTypeInfo()
{
	void* pResult = getVtablehknpTriangleShape();
	hknpTriangleShapeTypeInfo = str_hknpTriangleShape;
	hknpTriangleShapeTypeInfo_m_scopedName = str_hknpTriangleShape_2;
	hknpTriangleShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpTriangleShape;
	hknpTriangleShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpTriangleShape;
	hknpTriangleShapeTypeInfo_m_vtable = pResult;
	hknpTriangleShapeTypeInfo_m_size = 0x50;
}
