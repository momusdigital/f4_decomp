// hkbCharacterControllerDriver: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"

class hkQsTransformf;
class hkVector4f;
class hkbContext;
class hkbGeneratorOutput;
class hkbPhysicsInterface;

class hkbCharacterControllerDriver : public hkReferencedObject
{
public:
    virtual ~hkbCharacterControllerDriver();
    void drive(float, hkbContext &, const hkbGeneratorOutput &);
    void postPhysics(float, hkbContext &, hkbGeneratorOutput &);
    const hkVector4f &getLinearVelocity() const;
    const hkVector4f &getSupportingNormal() const;
    void reset();
    void createController(hkbPhysicsInterface *, const hkbContext &, const hkQsTransformf &);

    __declspec(align(8)) uint8_t m_controller[0x8];   // hkRefPtr<hkbCharacterController>, 0x10
    hkVector4f m_expectedPosition;   // 0x20
    hkVector4f m_horizontalDisplacement;   // 0x30
    float m_verticalDisplacement;   // 0x40
    hkBool m_isSupported;   // 0x44
    hkVector4f m_supportingNormal;   // 0x50
    hkVector4f m_storedPosition;   // 0x60
    hkVector4f m_storedLinearVelocity;   // 0x70
    hkBool m_isEnabled;   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool isIntegratedWithPhysics() const;
    bool isSupported() const;
};   // 0x90
