// Functions of Havok/physics/physics/classes/reflections/hknpDestructionShapePropertiesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x141e05e80  Havok/physics/physics/classes/reflections/hknpDestructionShapePropertiesReflection.cpp:62
extern unsigned char hknpDestructionShapePropertiesClass[];

void* hknpDestructionShapeProperties_staticClass()
{
    return hknpDestructionShapePropertiesClass;
}

// @f4 0x141e05e90  Havok/physics/physics/classes/reflections/hknpDestructionShapePropertiesReflection.cpp:69
void hknpDestructionShapeProperties_ctor(void* object);

void finishLoadedObjecthknpDestructionShapeProperties(void* object)
{
    if (object != 0)
        hknpDestructionShapeProperties_ctor(object);
}

// @f4 0x141e05eb0  Havok/physics/physics/classes/reflections/hknpDestructionShapePropertiesReflection.cpp:75
namespace ns_cleanupLoadedObjecthknpDestructionShapeProperties {
struct hknpDestructionShapeProperties;

struct hknpDestructionShapeProperties
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpDestructionShapeProperties(hknpDestructionShapeProperties* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpDestructionShapeProperties

// @f4 0x141e05ec0  Havok/physics/physics/classes/reflections/hknpDestructionShapePropertiesReflection.cpp:79
namespace ns_getVtablehknpDestructionShapeProperties {
void hknpDestructionShapeProperties_ctor(void* pObject, int flag);

void* getVtablehknpDestructionShapeProperties()
{
    char u[0x60];
    hknpDestructionShapeProperties_ctor(u, 0);
    return *(void**)u;
}
}   // namespace ns_getVtablehknpDestructionShapeProperties

// @f4 0x142b105d0  Havok/physics/physics/classes/reflections/hknpDestructionShapePropertiesReflection.cpp:59
extern unsigned char hknpDestructionShapePropertiesClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpDestructionShapePropertiesClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpDestructionShapePropertiesClass()
{
    hkClass_ctor(hknpDestructionShapePropertiesClass, "hknpDestructionShapeProperties", hkReferencedObjectClass_2, 96, 0, 0, 0, 0, hknpDestructionShapePropertiesClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b10640  Havok/physics/physics/classes/reflections/hknpDestructionShapePropertiesReflection.cpp:101
namespace ns_init_hknpDestructionShapePropertiesTypeInfo {
extern const char* hknpDestructionShapePropertiesTypeInfo;
extern const char* hknpDestructionShapePropertiesTypeInfo_m_scopedName;
extern void* hknpDestructionShapePropertiesTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpDestructionShapePropertiesTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpDestructionShapePropertiesTypeInfo_m_vtable;
extern unsigned __int64 hknpDestructionShapePropertiesTypeInfo_m_size;
void* getVtablehknpDestructionShapeProperties();
void finishLoadedObjecthknpDestructionShapeProperties(void* apObject);
void cleanupLoadedObjecthknpDestructionShapeProperties(void* apObject);

void init_hknpDestructionShapePropertiesTypeInfo()
{
	void* pType = getVtablehknpDestructionShapeProperties();
	hknpDestructionShapePropertiesTypeInfo = "hknpDestructionShapeProperties";
	hknpDestructionShapePropertiesTypeInfo_m_scopedName = "!hknpDestructionShapeProperties";
	hknpDestructionShapePropertiesTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpDestructionShapeProperties;
	hknpDestructionShapePropertiesTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpDestructionShapeProperties;
	hknpDestructionShapePropertiesTypeInfo_m_vtable = pType;
	hknpDestructionShapePropertiesTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hknpDestructionShapePropertiesTypeInfo
