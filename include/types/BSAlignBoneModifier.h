// BSAlignBoneModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkQsTransformf.h"
#include "types/hkQuaternionf.h"
#include "types/hkStringPtr.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkbContext;
class hkbGeneratorOutput;

class BSAlignBoneModifier : public hkbModifier
{
public:
    virtual ~BSAlignBoneModifier();
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);

    uint8_t m_context[0x1];   // hkEnum<enum BSAlignBoneModifier::CONTEXT,signed char>, 0x58
    short m_boneIndex;   // 0x5a
    hkStringPtr m_targetName;   // 0x60
    hkBool m_rotation;   // 0x68
    hkBool m_translation;   // 0x69
    hkBool m_mirrored;   // 0x6a
    short m_weaponBoneIndex;   // 0x6c
    short m_weaponMirroredBoneIndex;   // 0x6e
    hkBool m_debugVisuals;   // 0x70
    hkBool m_debugMode;   // 0x71
    hkVector4f m_debugTargetLocation;   // 0x80
    hkQuaternionf m_debugTargetRotation;   // 0x90
    hkBool m_hasTarget;   // 0xa0
    hkQsTransformf m_targetMS;   // 0xb0
};   // 0xe0
