// Functions of Havok/common/geometryutilities/classes/reflections/hkMemoryMeshBodyReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141aab1e0  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshBodyReflection.cpp:69
extern unsigned char hkMemoryMeshBodyClass[];

void* hkMemoryMeshBody_staticClass()
{
    return hkMemoryMeshBodyClass;
}

// @f4 0x141aab1f0  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshBodyReflection.cpp:76
void hkMemoryMeshBody_ctor(void* object);

void finishLoadedObjecthkMemoryMeshBody(void* object)
{
    if (object != 0)
        hkMemoryMeshBody_ctor(object);
}

// @f4 0x141aab210  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshBodyReflection.cpp:82
namespace ns_cleanupLoadedObjecthkMemoryMeshBody {
struct hkMemoryMeshBody;

struct hkMemoryMeshBody
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkMemoryMeshBody(hkMemoryMeshBody* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkMemoryMeshBody

// @f4 0x141aab220  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshBodyReflection.cpp:86
namespace ns_getVtablehkMemoryMeshBody {
// src: REASONED 0x141aab220
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkMemoryMeshBody
{
public:
	hkMemoryMeshBody(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkMemoryMeshBody()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkMemoryMeshBody u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtablehkMemoryMeshBody

// @f4 0x142aea440  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshBodyReflection.cpp:66
extern unsigned char hkMemoryMeshBody_Members[];
extern unsigned char hkMemoryMeshBodyClass[];
extern unsigned char hkMeshBodyClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMemoryMeshBodyClass()
{
    hkClass_ctor(hkMemoryMeshBodyClass, "hkMemoryMeshBody", hkMeshBodyClass, 128, 0, 0, 0, 0, hkMemoryMeshBody_Members, 5, 0, 0, 0, 0);
}

// @f4 0x142aea4b0  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshBodyReflection.cpp:108
extern const char* hkMemoryMeshBodyTypeInfo;
extern const char* hkMemoryMeshBodyTypeInfo_m_scopedName;
extern void* hkMemoryMeshBodyTypeInfo_m_finishLoadedObjectFunction;
extern void* hkMemoryMeshBodyTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkMemoryMeshBodyTypeInfo_m_vtable;
extern unsigned __int64 hkMemoryMeshBodyTypeInfo_m_size;
void* getVtablehkMemoryMeshBody();
void finishLoadedObjecthkMemoryMeshBody(void* apObject);
void cleanupLoadedObjecthkMemoryMeshBody(void* apObject);

void init_hkMemoryMeshBodyTypeInfo()
{
	void* pType = getVtablehkMemoryMeshBody();
	hkMemoryMeshBodyTypeInfo = "hkMemoryMeshBody";
	hkMemoryMeshBodyTypeInfo_m_scopedName = "!hkMemoryMeshBody";
	hkMemoryMeshBodyTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkMemoryMeshBody;
	hkMemoryMeshBodyTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkMemoryMeshBody;
	hkMemoryMeshBodyTypeInfo_m_vtable = pType;
	hkMemoryMeshBodyTypeInfo_m_size = 0x80;
}
