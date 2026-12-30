// hkbComputeRotationFromAxisAngleModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkReferencedObject;

class hkbComputeRotationFromAxisAngleModifier : public hkbModifier
{
public:
    virtual ~hkbComputeRotationFromAxisAngleModifier();
    virtual hkReferencedObject *createInternalState();

    hkQuaternionf m_rotationOut;   // 0x60
    hkVector4f m_axis;   // 0x70
    float m_angleDegrees;   // 0x80
};   // 0x90
