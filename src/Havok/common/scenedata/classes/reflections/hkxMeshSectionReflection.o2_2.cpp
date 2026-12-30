// Functions of Havok/common/scenedata/classes/reflections/hkxMeshSectionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae8f90  Havok/common/scenedata/classes/reflections/hkxMeshSectionReflection.cpp:70
extern unsigned char hkxMeshSectionClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxMeshSectionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxMeshSectionClass()
{
    hkClass_ctor(hkxMeshSectionClass, "hkxMeshSection", hkReferencedObjectClass_2, 112, 0, 0, 0, 0, hkxMeshSectionClass_Members, 7, 0, 0, 0, 5);
}

// @f4 0x142ae9000  Havok/common/scenedata/classes/reflections/hkxMeshSectionReflection.cpp:112
extern const char* hkxMeshSectionTypeInfo;
extern const char* hkxMeshSectionTypeInfo_m_scopedName;
extern void* hkxMeshSectionTypeInfo_m_finishLoadedObjectFunction;
extern void* hkxMeshSectionTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkxMeshSectionTypeInfo_m_vtable;
extern unsigned __int64 hkxMeshSectionTypeInfo_m_size;
void* getVtablehkxMeshSection();
void finishLoadedObjecthkxMeshSection(void* apObject);
void cleanupLoadedObjecthkxMeshSection(void* apObject);

void init_hkxMeshSectionTypeInfo()
{
	void* pType = getVtablehkxMeshSection();
	hkxMeshSectionTypeInfo = "hkxMeshSection";
	hkxMeshSectionTypeInfo_m_scopedName = "!hkxMeshSection";
	hkxMeshSectionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxMeshSection;
	hkxMeshSectionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxMeshSection;
	hkxMeshSectionTypeInfo_m_vtable = pType;
	hkxMeshSectionTypeInfo_m_size = 0x70;
}
