// Functions of Havok/behavior/behavior/classes/reflections/hkbNodeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1419cbe60  Havok/behavior/behavior/classes/reflections/hkbNodeReflection.cpp:252
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbNode_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbNode(void* apThis)
{
	if (apThis)
		hkbNode_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x1419cbe80  Havok/behavior/behavior/classes/reflections/hkbNodeReflection.cpp:258
namespace ns_cleanupLoadedObjecthkbNode {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbNode;

struct hkbNode
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbNode(hkbNode* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbNode

// @f4 0x1419cbe90  Havok/behavior/behavior/classes/reflections/hkbNodeReflection.cpp:262
namespace ns_getVtablehkbNode {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbNode
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;

    hkbNode(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x1419cbe90
void* getVtablehkbNode()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbNode u(flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkbNode

// @f4 0x142ae5fa0  Havok/behavior/behavior/classes/reflections/hkbNodeReflection.cpp:242
extern unsigned char hkbNodeEnums[];
extern unsigned char hkbNode_Members[];
extern unsigned char hkbNodeClass[];
extern unsigned char hkbBindableClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbNodeClass()
{
    hkClass_ctor(hkbNodeClass, "hkbNode", hkbBindableClass, 80, 0, 0, hkbNodeEnums, 3, hkbNode_Members, 6, 0, 0, 0, 1);
}

// @f4 0x142ae6010  Havok/behavior/behavior/classes/reflections/hkbNodeReflection.cpp:284
extern const char* hkbNodeTypeInfo;
extern const char* hkbNodeTypeInfo_m_scopedName;
extern void* hkbNodeTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbNodeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbNodeTypeInfo_m_vtable;
extern unsigned __int64 hkbNodeTypeInfo_m_size;
void* getVtablehkbNode();
void finishLoadedObjecthkbNode(void* apObject);
void cleanupLoadedObjecthkbNode(void* apObject);

void init_hkbNodeTypeInfo()
{
	void* pType = getVtablehkbNode();
	hkbNodeTypeInfo = "hkbNode";
	hkbNodeTypeInfo_m_scopedName = "!hkbNode";
	hkbNodeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbNode;
	hkbNodeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbNode;
	hkbNodeTypeInfo_m_vtable = pType;
	hkbNodeTypeInfo_m_size = 0x50;
}
