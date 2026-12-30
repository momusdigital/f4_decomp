// bhkCharacterRigidBody: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class NiPoint3;
class NiRTTI;
struct bhkCharacterRigidBodyCinfo;
class hkVector4f;
class hknpBody;

class bhkCharacterRigidBody : public NiObject
{
public:
    virtual ~bhkCharacterRigidBody();
    virtual const NiRTTI *GetRTTI() const;
    void Init(const bhkCharacterRigidBodyCinfo &);
    void SetPosition(const NiPoint3 &);
    void SetPosition(const hkVector4f &);
    void SetLinearVelocity(const NiPoint3 &, float);
    void SetLinearVelocity(const hkVector4f &, float);
    const hknpBody *GetSimulatedBody() const;

    __declspec(align(8)) uint8_t spCharRigidObject[0x8];   // hkRefPtr<hkReferencedObject>, 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const hkVector4f &GethkLinearVelocity() const;
};   // 0x18
