// Functions of Havok/common/geometryutilities/classes/reflections/hkIndexedTransformSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141a99110  Havok/common/geometryutilities/classes/reflections/hkIndexedTransformSetReflection.cpp:77
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkIndexedTransformSet_ctor(void* apThis);

void finishLoadedObjecthkIndexedTransformSet(void* apThis)
{
	if (apThis)
		hkIndexedTransformSet_ctor(apThis);
}

// @f4 0x141a99130  Havok/common/geometryutilities/classes/reflections/hkIndexedTransformSetReflection.cpp:83
namespace ns_cleanupLoadedObjecthkIndexedTransformSet {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkIndexedTransformSet;

struct hkIndexedTransformSet
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkIndexedTransformSet(hkIndexedTransformSet* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkIndexedTransformSet

// @f4 0x141a99140  Havok/common/geometryutilities/classes/reflections/hkIndexedTransformSetReflection.cpp:87
namespace ns_getVtablehkIndexedTransformSet {
// src: PC_PDB_2019 0x141a99140

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkIndexedTransformSet
{
public:
    hkIndexedTransformSet(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x70];
};

void* getVtablehkIndexedTransformSet()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkIndexedTransformSet u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehkIndexedTransformSet

// @f4 0x141a99170  Havok/common/geometryutilities/classes/reflections/hkIndexedTransformSetReflection.cpp:143
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkMeshBoneIndexMapping() {
}

// @f4 0x141a99180  Havok/common/geometryutilities/classes/reflections/hkIndexedTransformSetReflection.cpp:149
namespace ns_cleanupLoadedObjecthkMeshBoneIndexMapping {
// src: PC_PDB_2019 0x141a99180
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class Unnamed;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141a99180
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141a99180
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_cleanupLoadedObjecthkMeshBoneIndexMapping

// @f4 0x142aea040  Havok/common/geometryutilities/classes/reflections/hkIndexedTransformSetReflection.cpp:67
extern unsigned char hkIndexedTransformSetClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkIndexedTransformSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkIndexedTransformSetClass()
{
    hkClass_ctor(hkIndexedTransformSetClass, "hkIndexedTransformSet", hkReferencedObjectClass_2, 104, 0, 0, 0, 0, hkIndexedTransformSetClass_Members, 6, 0, 0, 0, 2);
}

// @f4 0x142aea0b0  Havok/common/geometryutilities/classes/reflections/hkIndexedTransformSetReflection.cpp:109
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkIndexedTransformSet();
void finishLoadedObjecthkIndexedTransformSet();
void cleanupLoadedObjecthkIndexedTransformSet();

extern const char* hkIndexedTransformSetTypeInfo;
extern const char* hkIndexedTransformSetTypeInfo_m_scopedName;
extern void (*hkIndexedTransformSetTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkIndexedTransformSetTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkIndexedTransformSetTypeInfo_m_vtable;
extern uint64_t hkIndexedTransformSetTypeInfo_m_size;

void init_hkIndexedTransformSetTypeInfo()
{
    void* parent = getVtablehkIndexedTransformSet();
    hkIndexedTransformSetTypeInfo_m_size = 0x68;
    hkIndexedTransformSetTypeInfo = "hkIndexedTransformSet";
    hkIndexedTransformSetTypeInfo_m_scopedName = "!hkIndexedTransformSet";
    hkIndexedTransformSetTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkIndexedTransformSet;
    hkIndexedTransformSetTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkIndexedTransformSet;
    hkIndexedTransformSetTypeInfo_m_vtable = parent;
}

// @f4 0x142aea110  Havok/common/geometryutilities/classes/reflections/hkIndexedTransformSetReflection.cpp:133
extern unsigned char hkMeshBoneIndexMappingClass_Members[];
extern unsigned char hkMeshBoneIndexMappingClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMeshBoneIndexMappingClass()
{
    hkClass_ctor(hkMeshBoneIndexMappingClass, "hkMeshBoneIndexMapping", 0, 16, 0, 0, 0, 0, hkMeshBoneIndexMappingClass_Members, 1, 0, 0, 0, 0);
}
