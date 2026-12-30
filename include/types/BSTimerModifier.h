// BSTimerModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbEventProperty.h"
#include "types/hkBool.h"
#include "types/hkbModifier.h"

class hkbContext;

class BSTimerModifier : public hkbModifier
{
public:
    virtual ~BSTimerModifier();
    virtual void update(const hkbContext &, float);

    float m_alarmTimeSeconds;   // 0x58
    hkbEventProperty m_alarmEvent;   // 0x60
    hkBool m_resetAlarm;   // 0x70
    float m_secondsElapsed;   // 0x74
};   // 0x78
