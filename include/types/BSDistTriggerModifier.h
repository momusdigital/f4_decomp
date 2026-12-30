// BSDistTriggerModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbEventProperty.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkbContext;
class hkbGeneratorOutput;

class BSDistTriggerModifier : public hkbModifier
{
public:
    virtual ~BSDistTriggerModifier();
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);

    hkVector4f m_targetPosition;   // 0x60
    float m_distance;   // 0x70
    float m_distanceTrigger;   // 0x74
    hkbEventProperty m_triggerEvent;   // 0x78
};   // 0x90
