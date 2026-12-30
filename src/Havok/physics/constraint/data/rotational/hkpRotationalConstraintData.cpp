// Functions of Havok/physics/constraint/data/rotational/hkpRotationalConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f77670  Havok/physics/constraint/data/rotational/hkpRotationalConstraintData.cpp:23
void hkRotationf_set(void* member, void* value);

// Hands the first value to the member at +0x30 and the second to the member at +0x60 (hkRotationf_set each).
void hkpRotationalConstraintData_setInWorldSpace(char* object, void* first, void* second)
{
    hkRotationf_set(object + 0x30, first);
    hkRotationf_set(object + 0x60, second);
}

// @f4 0x141f776b0  Havok/physics/constraint/data/rotational/hkpRotationalConstraintData.cpp:59
// hkpRotationalConstraintData::getType - virtual function slot 4.
// Returns the constraint data type identifier.
int hkpRotationalConstraintData_getType()
{
    return 16;
}

// @f4 0x141f776c0  Havok/physics/constraint/data/rotational/hkpRotationalConstraintData.cpp:54
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x2f];
    unsigned char m60; // +0x60
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char hkRotationf_isOrthonormal(void*, float);

void* hkpRotationalConstraintData_isValid(Object* apArg1, Object2* apArg2)
{
    if ((hkRotationf_isOrthonormal(&apArg1->m30, 1e-05f)) != 0)
    {
        if ((hkRotationf_isOrthonormal(&apArg1->m60, 1e-05f)) != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}

// @f4 0x141f77730  Havok/physics/constraint/data/rotational/hkpRotationalConstraintData.cpp:35
namespace ns_hkpRotationalConstraintData_getConstraintInfo {
struct hkpRotationalConstraintData;

struct hkpRotationalConstraintData
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpRotationalConstraintData_getConstraintInfo(hkpRotationalConstraintData* apArg1, void* infoOut)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0x80, infoOut);
}
}   // namespace ns_hkpRotationalConstraintData_getConstraintInfo

// @f4 0x141f77750  Havok/physics/constraint/data/rotational/hkpRotationalConstraintData.cpp:40

class hkpConstraintData {
public:
    struct RuntimeInfo {
        int m_sizeOfExternalRuntime;
        int m_numSolverResults;
    };
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const = 0;
};

class hkpRotationalConstraintData : public hkpConstraintData {
public:
    enum { SOLVER_RESULT_MAX = 3 };
    struct Runtime {
        char m_solverResults[0x18];
    };
    virtual void getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut) const;
};

// Solver results and runtime size are only reported when the caller wants a runtime.
void hkpRotationalConstraintData::getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut) const
{
    if (wantRuntime) {
        infoOut.m_numSolverResults = SOLVER_RESULT_MAX;
        infoOut.m_sizeOfExternalRuntime = sizeof(Runtime);
    } else {
        infoOut.m_numSolverResults = 0;
        infoOut.m_sizeOfExternalRuntime = 0;
    }
}

// @f4 0x141f77770  Havok/physics/constraint/data/rotational/hkpRotationalConstraintData.h:43
struct Atoms;

struct Atoms
{
    unsigned short m_rotations_m_type; // +0x0
    uint8_t pad2[0x6e];
    unsigned short m_ang_m_type; // +0x70
};


Atoms* hkpRotationalConstraintData_Atoms_ctor(Atoms* apArg1)
{
    apArg1->m_rotations_m_type = 4;
    apArg1->m_ang_m_type = 0xd;
    return apArg1;
}

// @f4 0x141f77790  Havok/physics/constraint/data/rotational/hkpRotationalConstraintData.h:48
struct Obj
{
    void* hkpRotationalConstraintData_Atoms_getAtoms();
};

void* Obj::hkpRotationalConstraintData_Atoms_getAtoms()
{
    return this;
}

// @f4 0x141f777a0  Havok/physics/constraint/data/rotational/hkpRotationalConstraintData.h:51
// hkpRotationalConstraintData::Atoms occupies 128 bytes: a
// hkpSetLocalRotationsConstraintAtom (112 bytes) followed by a
// hkpAngConstraintAtom (16 bytes).  getSizeOfAllAtoms reports that total.

int hkpRotationalConstraintData_Atoms_getSizeOfAllAtoms()
{
    return 128;
}
