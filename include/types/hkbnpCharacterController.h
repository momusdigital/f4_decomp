// hkbnpCharacterController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbCharacterController.h"
#include "types/hknpCharacterSurfaceInfo.h"

struct hkBinaryReal;
class hkVector4f;
class hkbContext;
class hkbGeneratorOutput;
struct hknpBodyId;
class hknpWorld;

class hkbnpCharacterController : public hkbCharacterController
{
public:
    virtual ~hkbnpCharacterController();
    virtual hknpWorld *getWorld() const;
    virtual hknpBodyId getBodyId() const;
    virtual void applyVelocityModifiers(const hkbContext &, const hkbGeneratorOutput &, const hkVector4f &, hkBinaryReal, float, hkVector4f &);
    bool isInWorld() const;

    __declspec(align(8)) uint8_t m_physicsInterface[0x8];   // const hkbnpPhysicsInterface &, 0x10
    hknpCharacterSurfaceInfo m_groundInfo;   // 0x20
};   // 0x50
