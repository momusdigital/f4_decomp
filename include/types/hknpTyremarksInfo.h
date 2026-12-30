// hknpTyremarksInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkVector4f;
class hknpVehicleInstance;

class hkClass;
class hknpTyremarksInfo : public hkReferencedObject
{
public:
    virtual ~hknpTyremarksInfo();
    virtual void updateTyremarksInfo(float, const hknpVehicleInstance *);
    virtual void getWheelTyremarksStrips(const hknpVehicleInstance *, int, hkVector4f *) const;

    float m_minTyremarkEnergy;   // 0x10
    float m_maxTyremarkEnergy;   // 0x14
    __declspec(align(8)) uint8_t m_tyremarksWheel[0x10];   // hkArray<hknpTyremarksWheel *,hkContainerHeapAllocator>, 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x28
