// Functions of Havok/common/base/classes/reflections/hkGeometryReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/Geometry.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141de5d70  Havok/common/base/classes/reflections/hkGeometryReflection.cpp:84
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkGeometryTriangle() {
}

// @f4 0x141de5d80  Havok/common/base/classes/reflections/hkGeometryReflection.cpp:133
void hkGeometry_ctor(void* object);

void finishLoadedObjecthkGeometry(void* object)
{
    if (object != 0)
        hkGeometry_ctor(object);
}

// @f4 0x141de5da0  Havok/common/base/classes/reflections/hkGeometryReflection.cpp:139
namespace ns_cleanupLoadedObjecthkGeometry {
struct hkGeometry;

struct hkGeometry
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkGeometry(hkGeometry* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkGeometry

// @f4 0x141de5db0  Havok/common/base/classes/reflections/hkGeometryReflection.cpp:143
namespace ns_getVtablehkGeometry {
// addr: 0x141de5db0
// src: reasoned from disassembly of hkGeometry construction


extern "C" {
void hkGeometry_ctor(Geometry* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehkGeometry()
{
    hkFinishLoadedObjectFlag flag = {0};
    Geometry u;
    hkGeometry_ctor(&u, flag);
    return u.vtable;
}
}   // namespace ns_getVtablehkGeometry

// @f4 0x142afe580  Havok/common/base/classes/reflections/hkGeometryReflection.cpp:123
extern const char hkGeometryClass_Members[];
extern unsigned char hkGeometryEnums[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkGeometryClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkGeometryClass()
{
    hkClass_ctor(hkGeometryClass, "hkGeometry", hkReferencedObjectClass_2, 48, 0, 0, hkGeometryEnums, 1, hkGeometryClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142afe5f0  Havok/common/base/classes/reflections/hkGeometryReflection.cpp:74
extern unsigned char hkGeometry_TriangleClass_Members[];
extern unsigned char hkGeometryTriangleClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkGeometryTriangleClass()
{
    hkClass_ctor(hkGeometryTriangleClass, "hkGeometryTriangle", 0, 16, 0, 0, 0, 0, hkGeometry_TriangleClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142afe650  Havok/common/base/classes/reflections/hkGeometryReflection.cpp:165
namespace ns_init_hkGeometryTypeInfo {
struct TypeInfo
{
    const char* name;           // 0x00
    const char* nameInverted;   // 0x08
    void* construct;            // 0x10
    void* destruct;             // 0x18
    void* parent;               // 0x20
    size_t size;                // 0x28
};

extern TypeInfo hkGeometryTypeInfo;

void* getVtablehkGeometry();
void finishLoadedObjecthkGeometry();
void cleanupLoadedObjecthkGeometry();

void init_hkGeometryTypeInfo()
{
    void* parent = getVtablehkGeometry();
    hkGeometryTypeInfo.name = "hkGeometry";
    hkGeometryTypeInfo.nameInverted = "!hkGeometry";
    hkGeometryTypeInfo.construct = finishLoadedObjecthkGeometry;
    hkGeometryTypeInfo.destruct = cleanupLoadedObjecthkGeometry;
    hkGeometryTypeInfo.parent = parent;
    hkGeometryTypeInfo.size = 0x30;
}
}   // namespace ns_init_hkGeometryTypeInfo
