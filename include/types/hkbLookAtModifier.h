// hkbLookAtModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkbContext;

class hkbLookAtModifier : public hkbModifier
{
public:
    virtual ~hkbLookAtModifier();
    virtual void activate(const hkbContext &);

    hkVector4f m_targetWS;   // 0x60
    hkVector4f m_headForwardLS;   // 0x70
    hkVector4f m_neckForwardLS;   // 0x80
    hkVector4f m_neckRightLS;   // 0x90
    hkVector4f m_eyePositionHS;   // 0xa0
    float m_newTargetGain;   // 0xb0
    float m_onGain;   // 0xb4
    float m_offGain;   // 0xb8
    float m_limitAngleDegrees;   // 0xbc
    float m_limitAngleLeft;   // 0xc0
    float m_limitAngleRight;   // 0xc4
    float m_limitAngleUp;   // 0xc8
    float m_limitAngleDown;   // 0xcc
    short m_headIndex;   // 0xd0
    short m_neckIndex;   // 0xd2
    hkBool m_isOn;   // 0xd4
    hkBool m_individualLimitsOn;   // 0xd5
    hkBool m_isTargetInsideLimitCone;   // 0xd6
    hkVector4f m_lookAtLastTargetWS;   // 0xe0
    float m_lookAtWeight;   // 0xf0
};   // 0x100
