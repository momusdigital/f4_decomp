// Functions of Havok/physics/constraint/classes/reflections/hkpBridgeConstraintAtomReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141df4320  Havok/physics/constraint/classes/reflections/hkpBridgeConstraintAtomReflection.cpp:69
void hkpBridgeConstraintAtom_init(void* atom, void* data);

// When there is an atom and the count is non-zero, hands the atom and its data (+0x10) to hkpBridgeConstraintAtom_init.
void finishLoadedObjecthkpBridgeAtoms(char* p, int finishing)
{
    if (p && finishing) {
        hkpBridgeConstraintAtom_init(p, *reinterpret_cast<void**>(p + 0x10));
    }
}

// @f4 0x141df4340  Havok/physics/constraint/classes/reflections/hkpBridgeConstraintAtomReflection.cpp:75
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpBridgeAtoms()
{
}

// @f4 0x141df4350  Havok/physics/constraint/classes/reflections/hkpBridgeConstraintAtomReflection.cpp:124
void hkpBridgeConstraintAtom_init(void* atom, void* data);

// When there is an atom and the count is not zero, passes the atom and its data pointer (+0x10) to hkpBridgeConstraintAtom_init.
void finishLoadedObjecthkpBridgeConstraintAtom(char* p, int finishing)
{
    if (p && finishing) {
        hkpBridgeConstraintAtom_init(p, *reinterpret_cast<void**>(p + 0x10));
    }
}

// @f4 0x141df4370  Havok/physics/constraint/classes/reflections/hkpBridgeConstraintAtomReflection.cpp:130
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpBridgeConstraintAtom()
{
}

// @f4 0x141df4380  Havok/physics/constraint/atom/bridge/hkpBridgeConstraintAtom.h:72
void* hkpBridgeAtoms_operator_new(const void* context, void* p)
{
    return p;
}

// @f4 0x141df4390  Havok/physics/constraint/atom/bridge/hkpBridgeConstraintAtom.h:28
void* hkpBridgeConstraintAtom_operator_new(const void* context, void* p)
{
    return p;
}

// @f4 0x142b0ab20  Havok/physics/constraint/classes/reflections/hkpBridgeConstraintAtomReflection.cpp:59
extern unsigned char hkpBridgeAtomsClass_Members[];
extern unsigned char hkpBridgeAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpBridgeAtomsClass()
{
    hkClass_ctor(hkpBridgeAtomsClass, "hkpBridgeAtoms", 0, 32, 0, 0, 0, 0, hkpBridgeAtomsClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b0ab80  Havok/physics/constraint/classes/reflections/hkpBridgeConstraintAtomReflection.cpp:114
extern unsigned char hkpBridgeConstraintAtomClass_Members[];
extern unsigned char hkpConstraintAtomClass[];
extern unsigned char hkpBridgeConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpBridgeConstraintAtomClass()
{
    hkClass_ctor(hkpBridgeConstraintAtomClass, "hkpBridgeConstraintAtom", hkpConstraintAtomClass, 32, 0, 0, 0, 0, hkpBridgeConstraintAtomClass_Members, 3, 0, 0, 0, 0);
}
