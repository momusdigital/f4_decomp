// hkbTimerModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbModifier.h"

class hkbContext;

class hkClass;
class hkbTimerModifier : public hkbModifier
{
public:
    virtual ~hkbTimerModifier();
    virtual void update(const hkbContext &, float);

    float m_alarmTimeSeconds;   // 0x58
    hkbEventProperty m_alarmEvent;   // 0x60
    float m_secondsElapsed;   // 0x70

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x78
