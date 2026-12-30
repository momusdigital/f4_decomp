// hknpVehicleSuspension: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpVehicleInstance;

class hknpVehicleSuspension : public hkReferencedObject
{
public:
    virtual ~hknpVehicleSuspension();
    virtual void calcSuspension(const float, const hknpVehicleInstance *, void *, float *);

    __declspec(align(8)) uint8_t m_wheelParams[0x10];   // hkArray<hknpVehicleSuspension::SuspensionWheelParameters,hkContainerHeapAllocator>, 0x10
};   // 0x20
