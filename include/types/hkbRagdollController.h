// hkbRagdollController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hkbRagdollControllerData;

class hkbRagdollController : public hkReferencedObject
{
public:
    virtual ~hkbRagdollController();
    virtual void driveToPose(const hkbRagdollControllerData &, float);
};   // 0x10
