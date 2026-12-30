// Functions of Havok/behavior/behavior/classes/reflections/hkbSequenceReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1418e1e30  Havok/behavior/behavior/classes/reflections/hkbSequenceReflection.cpp:181
extern unsigned char hkbSequenceClass[];

void* hkbSequence_staticClass()
{
    return hkbSequenceClass;
}

// @f4 0x1418e1e40  Havok/behavior/behavior/classes/reflections/hkbSequenceReflection.cpp:188
void hkbSequence_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbSequence(void* object)
{
    if (object != 0)
        hkbSequence_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x1418e1e60  Havok/behavior/behavior/classes/reflections/hkbSequenceReflection.cpp:194
namespace ns_cleanupLoadedObjecthkbSequence {
struct hkbSequence;

struct hkbSequence
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbSequence(hkbSequence* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbSequence

// @f4 0x1418e1e70  Havok/behavior/behavior/classes/reflections/hkbSequenceReflection.cpp:198
namespace ns_getVtablehkbSequence {
void hkbSequence_ctor_hkFinishLoadedObjectFlag(void* pObject, int flag);

void* getVtablehkbSequence()
{
    char u[0x100];
    hkbSequence_ctor_hkFinishLoadedObjectFlag(u, 0);
    return *(void**)u;
}
}   // namespace ns_getVtablehkbSequence

// @f4 0x142ae2dd0  Havok/behavior/behavior/classes/reflections/hkbSequenceReflection.cpp:178
extern unsigned char hkbSequence_Members[];
extern unsigned char hkbSequence_Default[];
extern unsigned char hkbSequenceClass[];
extern unsigned char hkbModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbSequenceClass()
{
    hkClass_ctor(hkbSequenceClass, "hkbSequence", hkbModifierClass, 256, 0, 0, 0, 0, hkbSequence_Members, 15, hkbSequence_Default, 0, 0, 0);
}

// @f4 0x142ae2e40  Havok/behavior/behavior/classes/reflections/hkbSequenceReflection.cpp:220
namespace ns_init_hkbSequenceTypeInfo {
extern const char* hkbSequenceTypeInfo;
extern const char* hkbSequenceTypeInfo_m_scopedName;
extern void* hkbSequenceTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbSequenceTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbSequenceTypeInfo_m_vtable;
extern unsigned __int64 hkbSequenceTypeInfo_m_size;
void* getVtablehkbSequence();
void finishLoadedObjecthkbSequence(void* apObject);
void cleanupLoadedObjecthkbSequence(void* apObject);

void init_hkbSequenceTypeInfo()
{
	void* pType = getVtablehkbSequence();
	hkbSequenceTypeInfo = "hkbSequence";
	hkbSequenceTypeInfo_m_scopedName = "!hkbSequence";
	hkbSequenceTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbSequence;
	hkbSequenceTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbSequence;
	hkbSequenceTypeInfo_m_vtable = pType;
	hkbSequenceTypeInfo_m_size = 0x100;
}
}   // namespace ns_init_hkbSequenceTypeInfo
