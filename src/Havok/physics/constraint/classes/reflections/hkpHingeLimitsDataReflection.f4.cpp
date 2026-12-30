// Functions of Havok/physics/constraint/classes/reflections/hkpHingeLimitsDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141df21d0  Havok/physics/constraint/classes/reflections/hkpHingeLimitsDataReflection.cpp:141

class hkpConstraintData
{
public:
	hkpConstraintData(hkFinishLoadedObjectFlag f);
	virtual void Unk00();
};

class hkpHingeLimitsData : public hkpConstraintData
{
public:
	hkpHingeLimitsData(hkFinishLoadedObjectFlag f) : hkpConstraintData(f) {}
	virtual void Unk00();
};

void finishLoadedObjecthkpHingeLimitsData(void* p, int finishing);

// src: PC_PDB_2019 0x141df21d0
void finishLoadedObjecthkpHingeLimitsData(void* p, int finishing)
{
	if (p) {
		hkFinishLoadedObjectFlag f;
		f.m_finishing = finishing;
		new (p) hkpHingeLimitsData(f);
	}
}
