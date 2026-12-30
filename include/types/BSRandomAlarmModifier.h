// BSRandomAlarmModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbEventProperty.h"
#include "types/hkBool.h"
#include "types/hkbModifier.h"

class hkbContext;

class BSRandomAlarmModifier : public hkbModifier
{
public:
    virtual ~BSRandomAlarmModifier();
    virtual void update(const hkbContext &, float);
    float ChooseNewRandomNumber(const hkbContext &);

    float m_alarmTimeSecondsMin;   // 0x58
    float m_alarmTimeSecondsMax;   // 0x5c
    hkbEventProperty m_alarmEvent;   // 0x60
    hkBool m_resetAlarm;   // 0x70
    float m_secondsRemaining;   // 0x74
};   // 0x78
