// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include "shared/Geometry.h"

// @f4 0x141de9720  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryReflection.cpp:67
extern unsigned char hkcdPlanarGeometryClass[];

void* hkcdPlanarGeometry_staticClass()
{
    return hkcdPlanarGeometryClass;
}

// @f4 0x141de9730  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryReflection.cpp:74
void hkcdPlanarGeometry_ctor_hkFinishLoadedObjectFlag(void* p);

// Null-checked forward to the release/destroy helper at 0x141f06780
void finishLoadedObjecthkcdPlanarGeometry(void* p) {
    if (p)
        hkcdPlanarGeometry_ctor_hkFinishLoadedObjectFlag(p);
}

// @f4 0x141de9750  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryReflection.cpp:80
namespace ns_cleanupLoadedObjecthkcdPlanarGeometry {
struct hkcdPlanarGeometry;

struct hkcdPlanarGeometry
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkcdPlanarGeometry(hkcdPlanarGeometry* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdPlanarGeometry

// @f4 0x141de9760  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryReflection.cpp:84
namespace ns_getVtablehkcdPlanarGeometry {
// addr: 0x141de5db0
// src: reasoned from disassembly of hkGeometry construction

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

extern "C" {
void hkcdPlanarGeometry_ctor_hkFinishLoadedObjectFlag(Geometry* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehkcdPlanarGeometry()
{
    hkFinishLoadedObjectFlag flag = {0};
    Geometry u;
    hkcdPlanarGeometry_ctor_hkFinishLoadedObjectFlag(&u, flag);
    return u.vtable;
}
}   // namespace ns_getVtablehkcdPlanarGeometry

// @f4 0x142b01690  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryReflection.cpp:64
extern unsigned char hkcdPlanarGeometry_Members[];
extern unsigned char hkcdPlanarEntityClass[];
extern unsigned char hkcdPlanarGeometryClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarGeometryClass()
{
    hkClass_ctor(hkcdPlanarGeometryClass, "hkcdPlanarGeometry", hkcdPlanarEntityClass, 48, 0, 0, 0, 0, hkcdPlanarGeometry_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b01700  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryReflection.cpp:106
extern const char* hkcdPlanarGeometryTypeInfo;
extern const char* hkcdPlanarGeometryTypeInfo_m_scopedName;
extern void* hkcdPlanarGeometryTypeInfo_m_finishLoadedObjectFunction;
extern void* hkcdPlanarGeometryTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkcdPlanarGeometryTypeInfo_m_vtable;
extern unsigned __int64 hkcdPlanarGeometryTypeInfo_m_size;
void* getVtablehkcdPlanarGeometry();
void finishLoadedObjecthkcdPlanarGeometry(void* apObject);
void cleanupLoadedObjecthkcdPlanarGeometry(void* apObject);

void init_hkcdPlanarGeometryTypeInfo()
{
	void* pType = getVtablehkcdPlanarGeometry();
	hkcdPlanarGeometryTypeInfo = "hkcdPlanarGeometry";
	hkcdPlanarGeometryTypeInfo_m_scopedName = "!hkcdPlanarGeometry";
	hkcdPlanarGeometryTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdPlanarGeometry;
	hkcdPlanarGeometryTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdPlanarGeometry;
	hkcdPlanarGeometryTypeInfo_m_vtable = pType;
	hkcdPlanarGeometryTypeInfo_m_size = 0x30;
}
