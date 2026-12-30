// Functions of Havok/geometry/collide/classes/reflections/hkcdShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de9f80  Havok/geometry/collide/classes/reflections/hkcdShapeReflection.cpp:75
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkcdShape_ctor(void* apThis);

void finishLoadedObjecthkcdShape(void* apThis)
{
	if (apThis)
		hkcdShape_ctor(apThis);
}

// @f4 0x141de9fa0  Havok/geometry/collide/classes/reflections/hkcdShapeReflection.cpp:81
namespace ns_cleanupLoadedObjecthkcdShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkcdShape;

struct hkcdShape
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdShape(hkcdShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdShape

// @f4 0x141de9fb0  Havok/geometry/collide/classes/reflections/hkcdShapeReflection.cpp:85
namespace ns_getVtablehkcdShape {
// src: PC_PDB_2019 0x141de9fb0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkcdShape
{
public:
    hkcdShape(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x20];
};

void* getVtablehkcdShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkcdShape u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehkcdShape

// @f4 0x141de9fd0  Havok/geometry/collide/classes/reflections/hkcdShapeReflection.cpp:155
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdShapeDispatchType() {
}

// @f4 0x141de9fe0  Havok/geometry/collide/classes/reflections/hkcdShapeReflection.cpp:211
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdShapeInfoCodecType() {
}

// @f4 0x141de9ff0  Havok/geometry/collide/classes/reflections/hkcdShapeReflection.cpp:303
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdShapeType() {
}

// @f4 0x141dea000  Havok/geometry/collide/shapes/hkcdShape.h:113
namespace ns_hkcdShape_operator_new {
class hkcdShape {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkcdShape::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkcdShape_operator_new

// @f4 0x142b01c90  Havok/geometry/collide/classes/reflections/hkcdShapeReflection.cpp:65
extern unsigned char hkcdShapeClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkcdShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdShapeClass()
{
    hkClass_ctor(hkcdShapeClass, "hkcdShape", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkcdShapeClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b01d00  Havok/geometry/collide/classes/reflections/hkcdShapeReflection.cpp:46
extern uint64_t hkcdShapeDispatchTypeShapeDispatchTypeEnumEnum;
extern uint64_t hkcdShapeClass_Members_1_m_enum;
extern uint64_t hkcdShapeInfoCodecTypeShapeInfoCodecTypeEnumEnum;
extern uint64_t hkcdShapeClass_Members_3_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkcdShapeClass_Members() {
    hkcdShapeClass_Members_1_m_enum = hkcdShapeDispatchTypeShapeDispatchTypeEnumEnum;
    hkcdShapeClass_Members_3_m_enum = hkcdShapeInfoCodecTypeShapeInfoCodecTypeEnumEnum;
}

// @f4 0x142b01d20  Havok/geometry/collide/classes/reflections/hkcdShapeReflection.cpp:145
extern char hkcdShapeDispatchTypeEnums[];
extern char hkcdShapeDispatchTypeClass[];
void hkClass_ctor(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkcdShapeDispatchType (hkClass_ctor).
void init_hkcdShapeDispatchTypeClass()
{
    hkClass_ctor(hkcdShapeDispatchTypeClass, "hkcdShapeDispatchType", 0, 1, 0, 0, hkcdShapeDispatchTypeEnums, 1, 0, 0, 0, 0, 0, 0);
}

// @f4 0x142b01d80  Havok/geometry/collide/classes/reflections/hkcdShapeReflection.cpp:201
extern char hkcdShapeInfoCodecTypeEnums[];
extern char hkcdShapeInfoCodecTypeClass[];
void hkClass_ctor(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkcdShapeInfoCodecType (hkClass_ctor).
void init_hkcdShapeInfoCodecTypeClass()
{
    hkClass_ctor(hkcdShapeInfoCodecTypeClass, "hkcdShapeInfoCodecType", 0, 1, 0, 0, hkcdShapeInfoCodecTypeEnums, 1, 0, 0, 0, 0, 0, 0);
}

// @f4 0x142b01de0  Havok/geometry/collide/classes/reflections/hkcdShapeReflection.cpp:293
extern char hkcdShapeTypeEnums[];
extern char hkcdShapeTypeClass[];
void hkClass_ctor(void* klass, const char* name, void* parent, int size, void* interfaces, int numInterfaces, void* enums, int numEnums, void* members, int numMembers, void* defaults, void* attributes, uint32_t flags, uint32_t version);

// Registers the reflection class hkcdShapeType (hkClass_ctor).
void init_hkcdShapeTypeClass()
{
    hkClass_ctor(hkcdShapeTypeClass, "hkcdShapeType", 0, 1, 0, 0, hkcdShapeTypeEnums, 1, 0, 0, 0, 0, 0, 0);
}

// @f4 0x142b01e40  Havok/geometry/collide/classes/reflections/hkcdShapeReflection.cpp:107
extern const char* hkcdShapeTypeInfo;
extern const char* hkcdShapeTypeInfo_m_scopedName;
extern void* hkcdShapeTypeInfo_m_finishLoadedObjectFunction;
extern void* hkcdShapeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkcdShapeTypeInfo_m_vtable;
extern unsigned __int64 hkcdShapeTypeInfo_m_size;
void* getVtablehkcdShape();
void finishLoadedObjecthkcdShape(void* apObject);
void cleanupLoadedObjecthkcdShape(void* apObject);

void init_hkcdShapeTypeInfo()
{
	void* pType = getVtablehkcdShape();
	hkcdShapeTypeInfo = "hkcdShape";
	hkcdShapeTypeInfo_m_scopedName = "!hkcdShape";
	hkcdShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdShape;
	hkcdShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdShape;
	hkcdShapeTypeInfo_m_vtable = pType;
	hkcdShapeTypeInfo_m_size = 0x18;
}
