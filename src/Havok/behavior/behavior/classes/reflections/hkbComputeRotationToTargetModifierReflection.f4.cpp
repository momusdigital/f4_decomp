// Functions of Havok/behavior/behavior/classes/reflections/hkbComputeRotationToTargetModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141de1540  Havok/behavior/behavior/classes/reflections/hkbComputeRotationToTargetModifierReflection.cpp:189

class hkbComputeRotationToTargetModifier
{
public:
	hkbComputeRotationToTargetModifier(hkFinishLoadedObjectFlag flag);
	char pad[0xd0];
};

// src: PC_PDB_2019 0x141de1540
void* getVtablehkbComputeRotationToTargetModifier()
{
	union { void* ptr; char buf[sizeof(hkbComputeRotationToTargetModifier)]; } u;
	hkFinishLoadedObjectFlag f;
	new (u.buf) hkbComputeRotationToTargetModifier(f);
	return u.ptr;
}
