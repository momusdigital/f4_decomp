// hkbnpRagdollPoweredConstraintController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbRagdollController.h"

struct hkbPoweredRagdollControlData;
struct hkbRagdollControllerData;
class hknpRagdollMotorController;
class hkpConstraintMotor;

class hkbnpRagdollPoweredConstraintController : public hkbRagdollController
{
public:
    virtual ~hkbnpRagdollPoweredConstraintController();
    virtual void driveToPose(const hkbRagdollControllerData &, float);
    void updateJointMotors(const hkbPoweredRagdollControlData *, const int *, const float *);
    void setMotor(hkpConstraintMotor *, const hkbPoweredRagdollControlData &, float) const;

    hknpRagdollMotorController *m_controller;   // 0x10
};   // 0x18
