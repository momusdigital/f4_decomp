// hkpConstraintData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkBool;
struct hkResult;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
struct hkpConstraintRuntime;
class hkpSolverResults;

class hkClass;
class hkpConstraintData : public hkReferencedObject
{
public:
    virtual ~hkpConstraintData();
    virtual int getType() const;
    virtual void getConstraintInfo();
    virtual hkBool isValid() const;
    virtual void setMaximumLinearImpulse(float);
    virtual void setMaximumAngularImpulse(float);
    virtual void setBreachImpulse(float);
    virtual float getMaximumLinearImpulse() const;
    virtual float getMaximumAngularImpulse() const;
    virtual float getBreachImpulse() const;
    virtual void setBodyToNotify(int);
    virtual unsigned char getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(int);
    virtual hkResult setInertiaStabilizationFactor(const float);
    virtual hkResult getInertiaStabilizationFactor(float &) const;
    virtual void getRuntimeInfo();
    virtual hkpSolverResults *getSolverResults(hkpConstraintRuntime *) const;
    virtual void addInstance(hkpConstraintRuntime *, int) const;
    virtual void buildJacobian(const hkpConstraintQueryIn &, hkpConstraintQueryOut &);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn &, const hkpConstraintQueryOut &);

    unsigned __int64 m_userData;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x18
