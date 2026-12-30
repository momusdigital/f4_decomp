// Functions of Havok/physics/physics/classes/reflections/hknpCompositeShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1417c2630  Havok/physics/physics/classes/reflections/hknpCompositeShapeReflection.cpp:70
namespace ns_finishLoadedObjecthknpCompositeShape {
extern void* hknpCompositeShape_vftable;

struct CompositeShape
{
    void* vtable;
    uint64_t unk08;
    uint16_t flags;
};

void hknpShape_ctor(CompositeShape* shape);

void finishLoadedObjecthknpCompositeShape(CompositeShape* p, int finishing)
{
    if (p == 0)
        return;
    hknpShape_ctor(p);
    p->vtable = &hknpCompositeShape_vftable;
    if (finishing != 0)
        p->flags |= 4;
}
}   // namespace ns_finishLoadedObjecthknpCompositeShape

// @f4 0x1417c2670  Havok/physics/physics/classes/reflections/hknpCompositeShapeReflection.cpp:76
namespace ns_cleanupLoadedObjecthknpCompositeShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpCompositeShape;

struct hknpCompositeShape
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpCompositeShape(hknpCompositeShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpCompositeShape

// @f4 0x1417c2680  Havok/physics/physics/classes/reflections/hknpCompositeShapeReflection.cpp:80
namespace ns_getVtablehknpCompositeShape {

struct hknpShape {
    virtual void getType();
    hknpShape(hkFinishLoadedObjectFlag);

    uint64_t shapeInfo;
    uint64_t boundsInfo;
    uint64_t massInfo;
    uint64_t materialInfo;
    uint64_t collisionInfo;
    uint64_t surfaceInfo;
    uint64_t transformInfo;
    uint64_t indexInfo;
    uint64_t buildInfo;
    uint64_t debugInfo;
};

struct hknpCompositeShape : hknpShape {
    hknpCompositeShape(hkFinishLoadedObjectFlag flag) : hknpShape(flag) {}
    void getType() override;
};

const void* getVtablehknpCompositeShape()  // src: PC_PDB_2019 0x1417c2680
{
    hknpCompositeShape u((hkFinishLoadedObjectFlag()));
    return *(const void* const*)&u;
}
}   // namespace ns_getVtablehknpCompositeShape

// @f4 0x142ae1d40  Havok/physics/physics/classes/reflections/hknpCompositeShapeReflection.cpp:60
extern unsigned char hknpCompositeShape_Members[];
extern unsigned char hknpShapeClass[];
extern unsigned char hknpCompositeShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpCompositeShapeClass()
{
    hkClass_ctor(hknpCompositeShapeClass, "hknpCompositeShape", hknpShapeClass, 96, 0, 0, 0, 0, hknpCompositeShape_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142ae1db0  Havok/physics/physics/classes/reflections/hknpCompositeShapeReflection.cpp:102
namespace ns_init_hknpCompositeShapeTypeInfo {
typedef void (*Callback)();

extern const char* hknpCompositeShapeTypeInfo;
extern const char* hknpCompositeShapeTypeInfo_m_scopedName;
extern Callback hknpCompositeShapeTypeInfo_m_finishLoadedObjectFunction;
extern char* hknpCompositeShapeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpCompositeShapeTypeInfo_m_vtable;
extern uint64_t hknpCompositeShapeTypeInfo_m_size;

extern char cleanupLoadedObjecthknpCompositeShape;
void* getVtablehknpCompositeShape();
void finishLoadedObjecthknpCompositeShape();

// Registers a type descriptor: names, callback, data pointer, parent and size.
void init_hknpCompositeShapeTypeInfo() {
    void* parent = getVtablehknpCompositeShape();
    hknpCompositeShapeTypeInfo = "hknpCompositeShape";
    hknpCompositeShapeTypeInfo_m_scopedName = "!hknpCompositeShape";
    hknpCompositeShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpCompositeShape;
    hknpCompositeShapeTypeInfo_m_cleanupLoadedObjectFunction = &cleanupLoadedObjecthknpCompositeShape;
    hknpCompositeShapeTypeInfo_m_vtable = parent;
    hknpCompositeShapeTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hknpCompositeShapeTypeInfo
