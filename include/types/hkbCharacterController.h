// hkbCharacterController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hkBinaryReal;
class hkVector4f;
class hkbContext;
class hkbGeneratorOutput;

class hkbCharacterController : public hkReferencedObject
{
public:
    virtual ~hkbCharacterController();
    virtual void applyVelocityModifiers(const hkbContext &, const hkbGeneratorOutput &, const hkVector4f &, hkBinaryReal, float, hkVector4f &);
    virtual void integrate(const hkVector4f &, float);
    virtual bool isIntegratedWithPhysics() const;
    virtual void getPosition(hkVector4f &) const;
    virtual void setPosition(const hkVector4f &);
    virtual void getLinearVelocity(hkVector4f &) const;
    virtual bool checkSupport(const hkVector4f &, float, hkVector4f &);
    virtual void setCollisionFilterInfo(unsigned int);
};   // 0x10
