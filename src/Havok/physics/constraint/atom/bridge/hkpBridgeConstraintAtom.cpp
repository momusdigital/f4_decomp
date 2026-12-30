// Functions of Havok/physics/constraint/atom/bridge/hkpBridgeConstraintAtom in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "types/hkpConstraintData.h"

// @f4 0x1419e7d40  Havok/physics/constraint/atom/bridge/hkpBridgeConstraintAtom.cpp:20
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class hkpBridgeConstraintAtom
{
public:
    uint8_t unknown000[8];
    void* callData;
    hkpConstraintData* constraintData;
public:
    void init(hkpConstraintData* constraintData);
};

void hkBridgeConstraintAtom_callData(class hkpConstraintData*, class hkpConstraintQueryIn const&, class hkpConstraintQueryOut&);

void hkpBridgeConstraintAtom::init(hkpConstraintData* constraintData)
{
    callData = &hkBridgeConstraintAtom_callData;
    this->constraintData = constraintData;
}

// @f4 0x1419e7d60  Havok/physics/constraint/atom/bridge/hkpBridgeConstraintAtom.cpp:15
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void getConstraintInfo();
    virtual void isValid();
    virtual void setMaximumLinearImpulse();
    virtual void setMaximumAngularImpulse();
    virtual void setBreachImpulse();
    virtual void getMaximumLinearImpulse();
    virtual void getMaximumAngularImpulse();
    virtual void getBreachImpulse();
    virtual void setBodyToNotify();
    virtual void getNotifiedBodyIndex();
    virtual void setSolvingMethod();
    virtual void setInertiaStabilizationFactor();
    virtual void getInertiaStabilizationFactor();
    virtual void getRuntimeInfo();
    virtual void getSolverResults();
    virtual void addInstance();
    virtual void buildJacobian();
};


void hkBridgeConstraintAtom_callData_hkpConstraintData_hkpConstraintQueryIn(Object* m_constraintData)
{
    m_constraintData->buildJacobian();
}
