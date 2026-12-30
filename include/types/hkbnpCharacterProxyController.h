// hkbnpCharacterProxyController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbnpCharacterController.h"

struct hkBinaryReal;
class hkVector4f;
class hkbContext;
class hkbGeneratorOutput;

class hkbnpCharacterProxyController : public hkbnpCharacterController
{
public:
    virtual ~hkbnpCharacterProxyController();
    virtual void applyVelocityModifiers(const hkbContext &, const hkbGeneratorOutput &, const hkVector4f &, hkBinaryReal, float, hkVector4f &);
    virtual void integrate(const hkVector4f &, float);

    __declspec(align(8)) uint8_t m_characterProxy[0x8];   // hkRefPtr<hknpCharacterProxy>, 0x50
};   // 0x60
