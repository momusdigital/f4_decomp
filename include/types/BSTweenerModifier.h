// BSTweenerModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkQsTransformf.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkQuaternionf;
class hkbContext;
class hkbGeneratorOutput;

class BSTweenerModifier : public hkbModifier
{
public:
    virtual ~BSTweenerModifier();
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    void InterpolateRotation(const hkQuaternionf &, const hkQuaternionf &, float, hkQuaternionf &);

    hkBool m_tweenPosition;   // 0x58
    hkBool m_tweenRotation;   // 0x59
    hkBool m_useTweenDuration;   // 0x5a
    float m_tweenDuration;   // 0x5c
    hkVector4f m_targetPosition;   // 0x60
    hkQuaternionf m_targetRotation;   // 0x70
    float m_duration;   // 0x80
    hkQsTransformf m_startTransform;   // 0x90
    float m_time;   // 0xc0
};   // 0xd0
