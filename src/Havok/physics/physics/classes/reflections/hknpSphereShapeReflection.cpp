// Functions of Havok/physics/physics/classes/reflections/hknpSphereShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9270  Havok/physics/physics/classes/reflections/hknpSphereShapeReflection.cpp:56
extern unsigned char hknpSphereShapeClass[];

void* hknpSphereShape_staticClass()
{
    return hknpSphereShapeClass;
}

// @f4 0x141de9280  Havok/physics/physics/classes/reflections/hknpSphereShapeReflection.cpp:63
void hknpSphereShape_ctor(void* object);

void finishLoadedObjecthknpSphereShape(void* object)
{
    if (object != 0)
        hknpSphereShape_ctor(object);
}

// @f4 0x141de92a0  Havok/physics/physics/classes/reflections/hknpSphereShapeReflection.cpp:69
namespace ns_cleanupLoadedObjecthknpSphereShape {
struct hknpSphereShape;

struct hknpSphereShape
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpSphereShape(hknpSphereShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpSphereShape

// @f4 0x141de92b0  Havok/physics/physics/classes/reflections/hknpSphereShapeReflection.cpp:73
namespace ns_getVtablehknpSphereShape {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct LocalHkMemoryResourceContainer
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void hknpSphereShape_ctor(LocalHkMemoryResourceContainer* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehknpSphereShape()
{
    hkFinishLoadedObjectFlag flag = {0};
    LocalHkMemoryResourceContainer u;
    hknpSphereShape_ctor(&u, flag);
    return u.vtable;
}
}   // namespace ns_getVtablehknpSphereShape

// @f4 0x142b012f0  Havok/physics/physics/classes/reflections/hknpSphereShapeReflection.cpp:53
extern unsigned char hknpSphereShapeClass[];
extern unsigned char hknpConvexShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpSphereShapeClass()
{
    hkClass_ctor(hknpSphereShapeClass, "hknpSphereShape", hknpConvexShapeClass, 64, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// @f4 0x142b01350  Havok/physics/physics/classes/reflections/hknpSphereShapeReflection.cpp:95
extern const char* hknpSphereShapeTypeInfo;
extern const char* hknpSphereShapeTypeInfo_m_scopedName;
extern void* hknpSphereShapeTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpSphereShapeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpSphereShapeTypeInfo_m_vtable;
extern unsigned __int64 hknpSphereShapeTypeInfo_m_size;
void* getVtablehknpSphereShape();
void finishLoadedObjecthknpSphereShape(void* apObject);
void cleanupLoadedObjecthknpSphereShape(void* apObject);

void init_hknpSphereShapeTypeInfo()
{
	void* pType = getVtablehknpSphereShape();
	hknpSphereShapeTypeInfo = "hknpSphereShape";
	hknpSphereShapeTypeInfo_m_scopedName = "!hknpSphereShape";
	hknpSphereShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpSphereShape;
	hknpSphereShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpSphereShape;
	hknpSphereShapeTypeInfo_m_vtable = pType;
	hknpSphereShapeTypeInfo_m_size = 0x40;
}
