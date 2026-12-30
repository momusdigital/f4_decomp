// hknpRagdollMotorController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpRagdollController.h"

class hknpRagdollMotorController : public hknpRagdollController
{
public:
    virtual ~hknpRagdollMotorController();
    virtual void driveToPose();
    int updateMotors();

    bool m_motorsEnabled;   // 0x40
};   // 0x48
