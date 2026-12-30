// hkbEvaluateHandleModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"
#include "types/hkbHandle.h"
#include "types/hkbModifier.h"

class hkbContext;
class hkbGeneratorOutput;

class hkbEvaluateHandleModifier : public hkbModifier
{
public:
    virtual ~hkbEvaluateHandleModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);

    __declspec(align(8)) uint8_t m_handle[0x8];   // hkRefPtr<hkbHandle>, 0x58
    hkVector4f m_handlePositionOut;   // 0x60
    hkQuaternionf m_handleRotationOut;   // 0x70
    hkBool m_isValidOut;   // 0x80
    float m_extrapolationTimeStep;   // 0x84
    float m_handleChangeSpeed;   // 0x88
    uint8_t m_handleChangeMode[0x1];   // hkEnum<enum hkbEvaluateHandleModifier::HandleChangeMode,signed char>, 0x8c
    hkbHandle m_oldHandle;   // 0x90
    hkVector4f m_oldHandlePosition;   // 0xc0
    hkQuaternionf m_oldHandleRotation;   // 0xd0
    float m_timeSinceLastModify;   // 0xe0
    hkBool m_smoothlyChangingHandles;   // 0xe4
};   // 0xf0
