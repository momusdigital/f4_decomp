// hkbComputeRotationToTargetModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkReferencedObject;

class hkbComputeRotationToTargetModifier : public hkbModifier
{
public:
    virtual ~hkbComputeRotationToTargetModifier();
    virtual void setInternalState(const hkReferencedObject &);

    hkQuaternionf m_rotationOut;   // 0x60
    hkVector4f m_targetPosition;   // 0x70
    hkVector4f m_currentPosition;   // 0x80
    hkQuaternionf m_currentRotation;   // 0x90
    hkVector4f m_localAxisOfRotation;   // 0xa0
    hkVector4f m_localFacingDirection;   // 0xb0
    hkBool m_resultIsDelta;   // 0xc0
};   // 0xd0
