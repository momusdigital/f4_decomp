// hknpVehicleWheelCollide: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hknpVehicleInstance;
class hknpWorld;

class hknpVehicleWheelCollide : public hkReferencedObject
{
public:
    virtual ~hknpVehicleWheelCollide();
    virtual void init(const hknpVehicleInstance *);
    virtual void collideWheels(const float, const hknpVehicleInstance *, void *, hknpWorld *);
    virtual void updateBeforeCollisionDetection(const hknpVehicleInstance *);
    virtual void addToWorld(hknpWorld *);
    virtual void removeFromWorld();
    virtual void setCollisionFilterInfo(unsigned int);
    virtual void wheelCollideCallback();

    hkBool m_alreadyUsed;   // 0x10
    uint8_t m_type[0x1];   // hkEnum<enum hknpVehicleWheelCollide::WheelCollideType,unsigned char>, 0x11
    unsigned int m_wheelCollisionFilterInfo;   // 0x14
};   // 0x18
