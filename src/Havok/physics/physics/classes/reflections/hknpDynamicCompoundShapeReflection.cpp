// Functions of Havok/physics/physics/classes/reflections/hknpDynamicCompoundShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x1418916b0  Havok/physics/physics/classes/reflections/hknpDynamicCompoundShapeReflection.cpp:77
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpDynamicCompoundShape_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpDynamicCompoundShape(void* apThis)
{
	if (apThis)
		hknpDynamicCompoundShape_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x1418916d0  Havok/physics/physics/classes/reflections/hknpDynamicCompoundShapeReflection.cpp:83
namespace ns_cleanupLoadedObjecthknpDynamicCompoundShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpDynamicCompoundShape;

struct hknpDynamicCompoundShape
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpDynamicCompoundShape(hknpDynamicCompoundShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpDynamicCompoundShape

// @f4 0x1418916e0  Havok/physics/physics/classes/reflections/hknpDynamicCompoundShapeReflection.cpp:87
namespace ns_getVtablehknpDynamicCompoundShape {
// src: PC_PDB_2019 0x1418916e0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hknpDynamicCompoundShape
{
public:
    hknpDynamicCompoundShape(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xd0];
};

void* getVtablehknpDynamicCompoundShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hknpDynamicCompoundShape u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehknpDynamicCompoundShape

// @f4 0x142ae20c0  Havok/physics/physics/classes/reflections/hknpDynamicCompoundShapeReflection.cpp:67
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass hknpDynamicCompoundShapeClass;
extern HkClass hknpCompoundShapeClass;
extern const HkClassMember hknpDynamicCompoundShape_Members;
extern const HkCustomAttributes hknpDynamicCompoundShape_Attributes;

HkClass* hkClass_ctor(HkClass* descriptor, const char* name, const HkClass* parent, int32_t objectSize,
                      const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hknpDynamicCompoundShapeClass()
{
    hkClass_ctor(&hknpDynamicCompoundShapeClass, "hknpDynamicCompoundShape", &hknpCompoundShapeClass, 0xd0,
                  0, 0, 0, 0, &hknpDynamicCompoundShape_Members, 1, 0, &hknpDynamicCompoundShape_Attributes, 0, 1);
}

// @f4 0x142ae2130  Havok/physics/physics/classes/reflections/hknpDynamicCompoundShapeReflection.cpp:109
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehknpDynamicCompoundShape();
void finishLoadedObjecthknpDynamicCompoundShape();
void cleanupLoadedObjecthknpDynamicCompoundShape();

extern const char* hknpDynamicCompoundShapeTypeInfo;
extern const char* hknpDynamicCompoundShapeTypeInfo_m_scopedName;
extern void (*hknpDynamicCompoundShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpDynamicCompoundShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpDynamicCompoundShapeTypeInfo_m_vtable;
extern uint64_t hknpDynamicCompoundShapeTypeInfo_m_size;

void init_hknpDynamicCompoundShapeTypeInfo()
{
    void* parent = getVtablehknpDynamicCompoundShape();
    hknpDynamicCompoundShapeTypeInfo_m_size = 0xd0;
    hknpDynamicCompoundShapeTypeInfo = "hknpDynamicCompoundShape";
    hknpDynamicCompoundShapeTypeInfo_m_scopedName = "!hknpDynamicCompoundShape";
    hknpDynamicCompoundShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpDynamicCompoundShape;
    hknpDynamicCompoundShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpDynamicCompoundShape;
    hknpDynamicCompoundShapeTypeInfo_m_vtable = parent;
}
