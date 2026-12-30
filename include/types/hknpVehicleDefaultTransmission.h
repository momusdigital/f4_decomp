// hknpVehicleDefaultTransmission: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpVehicleTransmission.h"

class hknpVehicleDefaultTransmission : public hknpVehicleTransmission
{
public:
    virtual ~hknpVehicleDefaultTransmission();
    virtual void calcMainTransmittedTorque();
    virtual void calcTransmissionRPM();
    virtual void calcIsReversing();
    virtual void updateCurrentGear();
    virtual void getCurrentRatio();
    static float calculatePrimaryTransmissionRatio(const float, const float, const float, const float);
    static float calculatePrimaryTransmissionRatioKPH(const float, const float, const float, const float);

    float m_downshiftRPM;   // 0x10
    float m_upshiftRPM;   // 0x14
    float m_primaryTransmissionRatio;   // 0x18
    float m_clutchDelayTime;   // 0x1c
    float m_reverseGearRatio;   // 0x20
    __declspec(align(8)) uint8_t m_gearsRatio[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x28
    __declspec(align(8)) uint8_t m_wheelsTorqueRatio[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x38
};   // 0x48
