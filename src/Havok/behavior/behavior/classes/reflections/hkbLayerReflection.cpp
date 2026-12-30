// Functions of Havok/behavior/behavior/classes/reflections/hkbLayerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141de4cd0  Havok/behavior/behavior/classes/reflections/hkbLayerReflection.cpp:214
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbLayer_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbLayer(void* apThis)
{
	if (apThis)
		hkbLayer_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de4cf0  Havok/behavior/behavior/classes/reflections/hkbLayerReflection.cpp:220
namespace ns_cleanupLoadedObjecthkbLayer {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbLayer;

struct hkbLayer
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbLayer(hkbLayer* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbLayer

// @f4 0x141de4d00  Havok/behavior/behavior/classes/reflections/hkbLayerReflection.cpp:224
namespace ns_getVtablehkbLayer {
// src: REASONED - constructs an hkbLayer on the stack (zeroed finish flag) and returns the
// pointer-sized field at its start.


class hkbLayer
{
public:
    hkbLayer(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0xa];    // 0x08
};

void *getVtablehkbLayer()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbLayer u(flag);
    return u.m_first;
}
}   // namespace ns_getVtablehkbLayer

// @f4 0x142afd540  Havok/behavior/behavior/classes/reflections/hkbLayerReflection.cpp:204
extern unsigned char hkbLayer_Default[];
extern unsigned char hkbLayerClass_Members[];
extern unsigned char hkbBindableClass[];
extern unsigned char hkbLayerClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbLayerClass()
{
    hkClass_ctor(hkbLayerClass, "hkbLayer", hkbBindableClass, 96, 0, 0, 0, 0, hkbLayerClass_Members, 10, hkbLayer_Default, 0, 0, 1);
}

// @f4 0x142afd5b0  Havok/behavior/behavior/classes/reflections/hkbLayerReflection.cpp:246
extern const char* hkbLayerTypeInfo;
extern const char* hkbLayerTypeInfo_m_scopedName;
extern void* hkbLayerTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbLayerTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbLayerTypeInfo_m_vtable;
extern unsigned __int64 hkbLayerTypeInfo_m_size;
void* getVtablehkbLayer();
void finishLoadedObjecthkbLayer(void* apObject);
void cleanupLoadedObjecthkbLayer(void* apObject);

void init_hkbLayerTypeInfo()
{
	void* pType = getVtablehkbLayer();
	hkbLayerTypeInfo = "hkbLayer";
	hkbLayerTypeInfo_m_scopedName = "!hkbLayer";
	hkbLayerTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbLayer;
	hkbLayerTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbLayer;
	hkbLayerTypeInfo_m_vtable = pType;
	hkbLayerTypeInfo_m_size = 0x60;
}
