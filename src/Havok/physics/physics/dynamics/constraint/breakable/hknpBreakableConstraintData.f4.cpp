// Functions of Havok/physics/physics/dynamics/constraint/breakable/hknpBreakableConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkpConstraintQueryOut.h"
#include "shared/hkpSolverResults.h"

// @f4 0x1418de760  Havok/physics/physics/dynamics/constraint/breakable/hknpBreakableConstraintData.cpp:42
class hkBool;
class hkpConstraintQueryIn;
struct hkpConstraintRuntime;

class hkpConstraintData : public hkReferencedObject
{
public:
    struct ConstraintInfo;
    struct RuntimeInfo;

    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo& info) const = 0;
    virtual hkBool isValid() const = 0;
    virtual void setBreachImpulse(float impulse);
    virtual void setMaximumAngularImpulse(float impulse);
    virtual void setBodyToNotify(int bodyIndex);
    virtual float getMaximumLinearImpulse() const;
    virtual float getMaximumAngularImpulse() const;
    virtual float getBreachImpulse() const;
    virtual float getInertiaStabilizationFactor() const;
    virtual unsigned char getNotifiedBodyIndex() const;
    virtual void setInertiaStabilizationFactor(float factor);
    virtual void setSolvingMethod(int method);
    virtual int getSolvingMethod() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& info) const = 0;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime* runtime) const;
    virtual void addInstance(hkpConstraintRuntime* runtime, int size) const;
    virtual void removeInstance(hkpConstraintRuntime* runtime, int size) const;
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn& in, const hkpConstraintQueryOut& out);
};

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual hkpConstraintData* getWrappedConstraintData();
    virtual const hkpConstraintData* getWrappedConstraintData() const;
    virtual hkpWrappedConstraintData* deepClone() const = 0;

private:
    hkUlong m_wrapperState;
    hkpConstraintData* m_wrappedData;
};

class hknpBreakableConstraintData : public hkpWrappedConstraintData
{
public:
    explicit hknpBreakableConstraintData(hkpConstraintData* constraintData);
    void setBreakingThreshold(float threshold);
    virtual hkpWrappedConstraintData* deepClone() const;
    virtual int getType() const;
    virtual void getConstraintInfo(ConstraintInfo& info) const;
    virtual hkBool isValid() const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& info) const;

private:
    float m_breakingThreshold;
};

namespace hkpConstraintDataUtils
{
hkpConstraintData* deepClone(const hkpConstraintData* data);
}

float hknpBreakableConstraintData_getBreakingThreshold(const hknpBreakableConstraintData* data); // Gets the breaking threshold.

// src: PC_PDB_2019 0x1418de760
hkpWrappedConstraintData* hknpBreakableConstraintData::deepClone() const
{
    hkpConstraintData* data = hkpConstraintDataUtils::deepClone(getWrappedConstraintData());
    hknpBreakableConstraintData* clone = new hknpBreakableConstraintData(data);
    data->removeReference();
    clone->setBreakingThreshold(hknpBreakableConstraintData_getBreakingThreshold(this));
    return clone;
}
