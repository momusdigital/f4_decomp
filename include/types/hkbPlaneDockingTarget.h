// hkbPlaneDockingTarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"
#include "types/hkbDockingTarget.h"

class hkQsTransformf;

class hkbPlaneDockingTarget : public hkbDockingTarget
{
public:
    virtual ~hkbPlaneDockingTarget();
    virtual void getDockedTransform(const hkQsTransformf &, float, float, hkQsTransformf &);

    hkBool m_active;   // 0x10
    hkVector4f m_plane;   // 0x20
};   // 0x30
