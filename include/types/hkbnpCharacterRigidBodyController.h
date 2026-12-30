// hkbnpCharacterRigidBodyController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbnpCharacterController.h"

class hkVector4f;

class hkbnpCharacterRigidBodyController : public hkbnpCharacterController
{
public:
    virtual ~hkbnpCharacterRigidBodyController();
    virtual void integrate(const hkVector4f &, float);
    virtual bool isIntegratedWithPhysics() const;
    virtual void getPosition(hkVector4f &) const;

    __declspec(align(8)) uint8_t m_characterRigidBody[0x8];   // hkRefPtr<hknpCharacterRigidBody>, 0x50
};   // 0x60
