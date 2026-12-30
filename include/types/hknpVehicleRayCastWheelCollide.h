// hknpVehicleRayCastWheelCollide: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpVehicleWheelCollide.h"

class hkAabb;
class hknpVehicleInstance;
class hknpWorld;

class hkClass;
class hknpVehicleRayCastWheelCollide : public hknpVehicleWheelCollide
{
public:
    virtual ~hknpVehicleRayCastWheelCollide();
    virtual void calcWheelsAABB(const hknpVehicleInstance *, hkAabb &) const;
    virtual void castSingleWheel();
    virtual void getCollisionOutputFromCastResult();
    virtual void getCollisionOutputWithoutHit();
    virtual void init(const hknpVehicleInstance *);
    virtual void updateBeforeCollisionDetection(const hknpVehicleInstance *);
    virtual void addToWorld(hknpWorld *);
    virtual void removeFromWorld();
    virtual void setCollisionFilterInfo(unsigned int);
    virtual void collideWheels(const float, const hknpVehicleInstance *, void *, hknpWorld *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x18
