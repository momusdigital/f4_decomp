// Functions of Havok/physics/physics/classes/reflections/hknpPhysicsSystemReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x1419b5f30  Havok/physics/physics/classes/reflections/hknpPhysicsSystemReflection.cpp:75
extern unsigned char hknpPhysicsSystemDataClass[];

void* hknpPhysicsSystemData_staticClass()
{
    return hknpPhysicsSystemDataClass;
}

// @f4 0x1419b5f40  Havok/physics/physics/classes/reflections/hknpPhysicsSystemReflection.cpp:82
void hknpPhysicsSystemData_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthknpPhysicsSystemData(void* object)
{
    if (object != 0)
        hknpPhysicsSystemData_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x1419b5f60  Havok/physics/physics/classes/reflections/hknpPhysicsSystemReflection.cpp:88
namespace ns_cleanupLoadedObjecthknpPhysicsSystemData {
struct hknpPhysicsSystemData;

struct hknpPhysicsSystemData
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpPhysicsSystemData(hknpPhysicsSystemData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpPhysicsSystemData

// @f4 0x1419b5f70  Havok/physics/physics/classes/reflections/hknpPhysicsSystemReflection.cpp:92
namespace ns_getVtablehknpPhysicsSystemData {
// src: REASONED 0x1419b5f70
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hknpPhysicsSystemData
{
public:
	hknpPhysicsSystemData(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehknpPhysicsSystemData()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hknpPhysicsSystemData u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtablehknpPhysicsSystemData

// @f4 0x142ae5840  Havok/physics/physics/classes/reflections/hknpPhysicsSystemReflection.cpp:72
extern unsigned char hknpPhysicsSystemDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpPhysicsSystemDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpPhysicsSystemDataClass()
{
    hkClass_ctor(hknpPhysicsSystemDataClass, "hknpPhysicsSystemData", hkReferencedObjectClass_2, 120, 0, 0, 0, 0, hknpPhysicsSystemDataClass_Members, 7, 0, 0, 0, 0);
}

// @f4 0x142ae58b0  Havok/physics/physics/classes/reflections/hknpPhysicsSystemReflection.cpp:114
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehknpPhysicsSystemData();
void finishLoadedObjecthknpPhysicsSystemData();
void cleanupLoadedObjecthknpPhysicsSystemData();

extern const char* hknpPhysicsSystemDataTypeInfo;
extern const char* hknpPhysicsSystemDataTypeInfo_m_scopedName;
extern void (*hknpPhysicsSystemDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpPhysicsSystemDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpPhysicsSystemDataTypeInfo_m_vtable;
extern uint64_t hknpPhysicsSystemDataTypeInfo_m_size;

void init_hknpPhysicsSystemDataTypeInfo()
{
    void* parent = getVtablehknpPhysicsSystemData();
    hknpPhysicsSystemDataTypeInfo_m_size = 0x78;
    hknpPhysicsSystemDataTypeInfo = "hknpPhysicsSystemData";
    hknpPhysicsSystemDataTypeInfo_m_scopedName = "!hknpPhysicsSystemData";
    hknpPhysicsSystemDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpPhysicsSystemData;
    hknpPhysicsSystemDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpPhysicsSystemData;
    hknpPhysicsSystemDataTypeInfo_m_vtable = parent;
}
