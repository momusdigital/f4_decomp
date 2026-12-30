// Functions of Havok/behavior/behavior/classes/reflections/hkbGetHandleOnBoneModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141de41e0  Havok/behavior/behavior/classes/reflections/hkbGetHandleOnBoneModifierReflection.cpp:158

class hkbGetHandleOnBoneModifier
{
public:
	hkbGetHandleOnBoneModifier(hkFinishLoadedObjectFlag flag);
	uint8_t raw[0x70];
};

void* getVtablehkbGetHandleOnBoneModifier();

// src: PC_PDB_2019 0x141de41e0
void* getVtablehkbGetHandleOnBoneModifier()
{
	union
	{
		__declspec(align(16)) void* ptr;
		char buf[sizeof(hkbGetHandleOnBoneModifier)];
	} u;
	hkFinishLoadedObjectFlag f;
	new (u.buf) hkbGetHandleOnBoneModifier(f);
	return u.ptr;
}
