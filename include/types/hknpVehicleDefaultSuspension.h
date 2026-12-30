// hknpVehicleDefaultSuspension: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpVehicleSuspension.h"

class hknpVehicleInstance;

class hknpVehicleDefaultSuspension : public hknpVehicleSuspension
{
public:
    virtual ~hknpVehicleDefaultSuspension();
    virtual void calcSuspension(const float, const hknpVehicleInstance *, void *, float *);

    __declspec(align(8)) uint8_t m_wheelSpringParams[0x10];   // hkArray<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters,hkContainerHeapAlloc, 0x20
};   // 0x30
