// BSPassByTargetTriggerModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbEventProperty.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkbContext;
class hkbGeneratorOutput;

class BSPassByTargetTriggerModifier : public hkbModifier
{
public:
    virtual ~BSPassByTargetTriggerModifier();
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);

    hkVector4f m_targetPosition;   // 0x60
    float m_radius;   // 0x70
    hkVector4f m_movementDirection;   // 0x80
    hkbEventProperty m_triggerEvent;   // 0x90
    bool m_targetPassed;   // 0xa0
};   // 0xb0
