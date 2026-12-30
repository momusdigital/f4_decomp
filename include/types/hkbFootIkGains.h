// hkbFootIkGains: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
struct hkbFootIkGains
{
public:
    float m_onOffGain;   // 0x0
    float m_groundAscendingGain;   // 0x4
    float m_groundDescendingGain;   // 0x8
    float m_footPlantedGain;   // 0xc
    float m_footRaisedGain;   // 0x10
    float m_footLockingGain;   // 0x14
    float m_worldFromModelFeedbackGain;   // 0x18
    float m_errorUpDownBias;   // 0x1c
    float m_alignWorldFromModelGain;   // 0x20
    float m_hipOrientationGain;   // 0x24
    float m_maxKneeAngleDifference;   // 0x28
    float m_ankleOrientationGain;   // 0x2c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x30
