// hkbClipTrigger: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbEventProperty.h"
#include "types/hkBool.h"

class hkbClipTrigger
{
public:
    float getTriggerTime(float) const;

    float m_localTime;   // 0x0
    hkbEventProperty m_event;   // 0x8
    hkBool m_relativeToEndOfClip;   // 0x18
    hkBool m_acyclic;   // 0x19
    hkBool m_isAnnotation;   // 0x1a
};   // 0x20
