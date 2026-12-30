// hknpVehicleData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkRotationf.h"
#include "types/hkVector4f.h"
#include "types/hkpVehicleFrictionDescription.h"

class hknpVehicleData : public hkReferencedObject
{
public:
    virtual ~hknpVehicleData();
    virtual void init();

    hkVector4f m_gravity;   // 0x10
    signed char m_numWheels;   // 0x20
    hkRotationf m_chassisOrientation;   // 0x30
    float m_torqueRollFactor;   // 0x60
    float m_torquePitchFactor;   // 0x64
    float m_torqueYawFactor;   // 0x68
    float m_extraTorqueFactor;   // 0x6c
    float m_maxVelocityForPositionalFriction;   // 0x70
    float m_chassisUnitInertiaYaw;   // 0x74
    float m_chassisUnitInertiaRoll;   // 0x78
    float m_chassisUnitInertiaPitch;   // 0x7c
    float m_frictionEqualizer;   // 0x80
    float m_normalClippingAngleCos;   // 0x84
    float m_maxFrictionSolverMassRatio;   // 0x88
    __declspec(align(8)) uint8_t m_wheelParams[0x10];   // hkArray<hknpVehicleData::WheelComponentParams,hkContainerHeapAllocator>, 0x90
    __declspec(align(8)) uint8_t m_numWheelsPerAxle[0x10];   // hkArray<signed char,hkContainerHeapAllocator>, 0xa0
    hkpVehicleFrictionDescription m_frictionDescription;   // 0xb0
    hkVector4f m_chassisFrictionInertiaInvDiag;   // 0x190
    hkBool m_alreadyInitialised;   // 0x1a0
};   // 0x1b0
