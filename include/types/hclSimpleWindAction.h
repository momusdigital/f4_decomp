// hclSimpleWindAction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclAction.h"
#include "types/hkVector4f.h"

class hclSimClothInstance;
class hkVector4f;

class hclSimpleWindAction : public hclAction
{
public:
    virtual ~hclSimpleWindAction();
    virtual void step(float);
    virtual void apply(hclSimClothInstance *, float, hkVector4f *) const;
    void _updateAirVelocity();

    hkVector4f m_windDirection;   // 0x10
    float m_windMinSpeed;   // 0x20
    float m_windMaxSpeed;   // 0x24
    float m_windFrequency;   // 0x28
    float m_maximumDrag;   // 0x2c
    hkVector4f m_airVelocity;   // 0x30
    float m_currentTime;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const hkVector4f &getCurrentAirVelocity();
};   // 0x50
