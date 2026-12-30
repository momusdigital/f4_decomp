// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPlanesCollectionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de97a0  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPlanesCollectionReflection.cpp:94
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkcdPlanarGeometryPlanesCollection_ctor(void* apThis);

void finishLoadedObjecthkcdPlanarGeometryPlanesCollection(void* apThis)
{
	if (apThis)
		hkcdPlanarGeometryPlanesCollection_ctor(apThis);
}

// @f4 0x141de97c0  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPlanesCollectionReflection.cpp:100
namespace ns_cleanupLoadedObjecthkcdPlanarGeometryPlanesCollection {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkcdPlanarGeometryPlanesCollection;

struct hkcdPlanarGeometryPlanesCollection
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdPlanarGeometryPlanesCollection(hkcdPlanarGeometryPlanesCollection* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdPlanarGeometryPlanesCollection

// @f4 0x141de97d0  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPlanesCollectionReflection.cpp:104
namespace ns_getVtablehkcdPlanarGeometryPlanesCollection {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct LocalHkMemoryResourceContainer
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void hkcdPlanarGeometryPlanesCollection_ctor(LocalHkMemoryResourceContainer* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehkcdPlanarGeometryPlanesCollection()
{
    hkFinishLoadedObjectFlag flag = {0};
    LocalHkMemoryResourceContainer u;
    hkcdPlanarGeometryPlanesCollection_ctor(&u, flag);
    return u.vtable;
}
}   // namespace ns_getVtablehkcdPlanarGeometryPlanesCollection

// @f4 0x142b01760  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPlanesCollectionReflection.cpp:84
extern unsigned char hkcdPlanarGeometryPlanesCollectionEnums[];
extern unsigned char hkcdPlanarGeometryPlanesCollection_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkcdPlanarGeometryPlanesCollectionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarGeometryPlanesCollectionClass()
{
    hkClass_ctor(hkcdPlanarGeometryPlanesCollectionClass, "hkcdPlanarGeometryPlanesCollection", hkReferencedObjectClass_2, 64, 0, 0, hkcdPlanarGeometryPlanesCollectionEnums, 1, hkcdPlanarGeometryPlanesCollection_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b017d0  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPlanesCollectionReflection.cpp:126
extern const char* hkcdPlanarGeometryPlanesCollectionTypeInfo;
extern const char* hkcdPlanarGeometryPlanesCollectionTypeInfo_m_scopedName;
extern void* hkcdPlanarGeometryPlanesCollectionTypeInfo_m_finishLoadedObjectFunction;
extern void* hkcdPlanarGeometryPlanesCollectionTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkcdPlanarGeometryPlanesCollectionTypeInfo_m_vtable;
extern unsigned __int64 hkcdPlanarGeometryPlanesCollectionTypeInfo_m_size;
void* getVtablehkcdPlanarGeometryPlanesCollection();
void finishLoadedObjecthkcdPlanarGeometryPlanesCollection(void* apObject);
void cleanupLoadedObjecthkcdPlanarGeometryPlanesCollection(void* apObject);

void init_hkcdPlanarGeometryPlanesCollectionTypeInfo()
{
	void* pType = getVtablehkcdPlanarGeometryPlanesCollection();
	hkcdPlanarGeometryPlanesCollectionTypeInfo = "hkcdPlanarGeometryPlanesCollection";
	hkcdPlanarGeometryPlanesCollectionTypeInfo_m_scopedName = "!hkcdPlanarGeometryPlanesCollection";
	hkcdPlanarGeometryPlanesCollectionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdPlanarGeometryPlanesCollection;
	hkcdPlanarGeometryPlanesCollectionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdPlanarGeometryPlanesCollection;
	hkcdPlanarGeometryPlanesCollectionTypeInfo_m_vtable = pType;
	hkcdPlanarGeometryPlanesCollectionTypeInfo_m_size = 0x40;
}
