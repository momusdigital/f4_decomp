// hkbNullPhysicsInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbPhysicsInterface.h"

class hkReferencedObject;
class hkVector4f;

class hkbNullPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual ~hkbNullPhysicsInterface();
    virtual void getGravity(hkVector4f &) const;
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject *, hkVector4f &) const;
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject *, hkVector4f &) const;
};   // 0x18
