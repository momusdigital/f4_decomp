// Functions of Havok/behavior/behavior/classes/reflections/hkbCharacterDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418ba9d0  Havok/behavior/behavior/classes/reflections/hkbCharacterDataReflection.cpp:113
namespace ns_finishLoadedObjecthkbCharacterData {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCharacterData_ctor(void* apThis);

void finishLoadedObjecthkbCharacterData(void* p)
{
	if (p)
		hkbCharacterData_ctor(p);
}
}   // namespace ns_finishLoadedObjecthkbCharacterData

// @f4 0x1418ba9f0  Havok/behavior/behavior/classes/reflections/hkbCharacterDataReflection.cpp:119
namespace ns_cleanupLoadedObjecthkbCharacterData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbCharacterData;

struct hkbCharacterData
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCharacterData(hkbCharacterData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacterData

// @f4 0x1418baa00  Havok/behavior/behavior/classes/reflections/hkbCharacterDataReflection.cpp:123
namespace ns_getVtablehkbCharacterData {
void hkbCharacterData_ctor(void* buffer, uint32_t flags);

void* getVtablehkbCharacterData()
{
    uint8_t u[0xF0];
    hkbCharacterData_ctor(u, 0);
    return *(void**)u;
}
}   // namespace ns_getVtablehkbCharacterData

// @f4 0x142ae25d0  Havok/behavior/behavior/classes/reflections/hkbCharacterDataReflection.cpp:103
extern unsigned char hkbCharacterData_Default[];
extern unsigned char hkbCharacterDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCharacterDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbCharacterDataClass()
{
    hkClass_ctor(hkbCharacterDataClass, "hkbCharacterData", hkReferencedObjectClass_2, 240, 0, 0, 0, 0, hkbCharacterDataClass_Members, 17, hkbCharacterData_Default, 0, 0, 10);
}

// @f4 0x142ae2640  Havok/behavior/behavior/classes/reflections/hkbCharacterDataReflection.cpp:145
namespace ns_init_hkbCharacterDataTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbCharacterData();

extern unsigned char finishLoadedObjecthkbCharacterData[];
extern unsigned char cleanupLoadedObjecthkbCharacterData[];
extern const char* hkbCharacterDataTypeInfo;
extern const char* hkbCharacterDataTypeInfo_m_scopedName;
extern void* hkbCharacterDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbCharacterDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbCharacterDataTypeInfo_m_vtable;
extern uint64_t hkbCharacterDataTypeInfo_m_size;

void init_hkbCharacterDataTypeInfo()
{
    void* parent = getVtablehkbCharacterData();
    hkbCharacterDataTypeInfo_m_size = 0xf0;
    hkbCharacterDataTypeInfo = "hkbCharacterData";
    hkbCharacterDataTypeInfo_m_scopedName = "!hkbCharacterData";
    hkbCharacterDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCharacterData;
    hkbCharacterDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCharacterData;
    hkbCharacterDataTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbCharacterDataTypeInfo
