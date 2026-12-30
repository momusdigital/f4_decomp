// Functions of Havok/physics/physics/classes/reflections/hknpLodShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e06420  Havok/physics/physics/classes/reflections/hknpLodShapeReflection.cpp:65
extern unsigned char hknpLodShapeLevelOfDetailInfoClass[];

void* hknpLodShape_LevelOfDetailInfo_staticClass()
{
    return hknpLodShapeLevelOfDetailInfoClass;
}

// @f4 0x141e06430  Havok/physics/physics/classes/reflections/hknpLodShapeReflection.cpp:119
extern unsigned char hknpLodShapeClass[];

void* hknpLodShape_staticClass()
{
    return hknpLodShapeClass;
}

// @f4 0x141e06440  Havok/physics/physics/classes/reflections/hknpLodShapeReflection.cpp:72
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpLodShapeLevelOfDetailInfo() {
}

// @f4 0x141e06450  Havok/physics/physics/classes/reflections/hknpLodShapeReflection.cpp:126
namespace ns_finishLoadedObjecthknpLodShape {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hknpLodShape
{
public:
    hknpLodShape(hkFinishLoadedObjectFlag finishing) throw();
};

// src: PC_PDB_2019 0x141e06450
void finishLoadedObjecthknpLodShape(hknpLodShape* p, int finishing)
{
    if (p)
    {
        hkFinishLoadedObjectFlag flag;
        flag.m_finishing = finishing;
        new (p) hknpLodShape(flag);
    }
}
}   // namespace ns_finishLoadedObjecthknpLodShape

// @f4 0x141e06470  Havok/physics/physics/classes/reflections/hknpLodShapeReflection.cpp:132
namespace ns_cleanupLoadedObjecthknpLodShape {
struct hknpLodShape;

struct hknpLodShape
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpLodShape(hknpLodShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpLodShape

// @f4 0x141e06480  Havok/physics/physics/classes/reflections/hknpLodShapeReflection.cpp:136
namespace ns_getVtablehknpLodShape {
// src: PC_PDB_2019 0x141e06480


class hkRefCountedProperties;
class hknpShape;
class hknpLodShape
{
public:
    hknpLodShape(hkFinishLoadedObjectFlag flag);

    void* m_unknown00;
    void* m_unknown08;
    void* m_unknown10;
    void* m_unknown18;
    hkRefCountedProperties* m_unknown20;
    void* m_unknown28;
    void* m_unknown30;
    void* m_unknown38;
    void* m_unknown40;
    void* m_unknown48;
    void* m_unknown50;
    void* m_unknown58;
    void* m_unknown60;
    void* m_unknown68;
    void* m_unknown70;
    void* m_unknown78;
    void* m_unknown80;
    void* m_unknown88;
    void* m_unknown90;
    void* m_unknown98;
    void* m_unknowna0;
    void* m_unknowna8;
    void* m_unknownb0;
    void* m_unknownb8;
    void* m_unknownc0;
    void* m_unknownc8;
    void* m_unknownd0;
    void* m_unknownd8;
    void* m_unknowne0;
    void* m_unknowne8;
    void* m_unknownf0;
    void* m_unknownf8;
    void* m_unknown100;
    void* m_unknown108;
    hknpShape* m_unknown110;
    void* m_unknown118;
    void* m_unknown120;
    void* m_unknown128;
    void* m_unknown130;
    void* m_unknown138;
};

void* getVtablehknpLodShape()
{
    const hkFinishLoadedObjectFlag flag = hkFinishLoadedObjectFlag();
    hknpLodShape u(flag);
    return u.m_unknown00;
}
}   // namespace ns_getVtablehknpLodShape

// @f4 0x142b10fc0  Havok/physics/physics/classes/reflections/hknpLodShapeReflection.cpp:116
extern unsigned char hknpLodShapeClass_Members[];
extern unsigned char hknpCompositeShapeClass[];
extern unsigned char hknpLodShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpLodShapeClass()
{
    hkClass_ctor(hknpLodShapeClass, "hknpLodShape", hknpCompositeShapeClass, 320, 0, 0, 0, 0, hknpLodShapeClass_Members, 7, 0, 0, 0, 1);
}

// @f4 0x142b11030  Havok/physics/physics/classes/reflections/hknpLodShapeReflection.cpp:62
extern const char hknpLodShape_LevelOfDetailInfoClass_Members[];
extern unsigned char hknpLodShapeLevelOfDetailInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hknpLodShapeLevelOfDetailInfoClass()
{
    hkClass_ctor(hknpLodShapeLevelOfDetailInfoClass, "hknpLodShapeLevelOfDetailInfo", 0, 8, 0, 0, 0, 0, hknpLodShape_LevelOfDetailInfoClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b11090  Havok/physics/physics/classes/reflections/hknpLodShapeReflection.cpp:158
extern const void* hknpLodShapeTypeInfo;
extern const void* hknpLodShapeTypeInfo_m_scopedName;
extern void (*hknpLodShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpLodShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpLodShapeTypeInfo_m_vtable;
extern unsigned __int64 hknpLodShapeTypeInfo_m_size;
extern char str_hknpLodShape[];
extern char str_hknpLodShape_2[];
void* getVtablehknpLodShape();
void finishLoadedObjecthknpLodShape();
void cleanupLoadedObjecthknpLodShape();

void init_hknpLodShapeTypeInfo()
{
	void* pResult = getVtablehknpLodShape();
	hknpLodShapeTypeInfo = str_hknpLodShape;
	hknpLodShapeTypeInfo_m_scopedName = str_hknpLodShape_2;
	hknpLodShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpLodShape;
	hknpLodShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpLodShape;
	hknpLodShapeTypeInfo_m_vtable = pResult;
	hknpLodShapeTypeInfo_m_size = 0x140;
}
