// hkbPinBonesGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbGenerator.h"

class hkbContext;
class hkbGeneratorOutput;

class hkbPinBonesGenerator : public hkbGenerator
{
public:
    virtual ~hkbPinBonesGenerator();
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void updateSync(const hkbContext &);

    __declspec(align(8)) uint8_t m_referenceFrameGenerator[0x8];   // hkRefPtr<hkbGenerator>, 0x88
    __declspec(align(8)) uint8_t m_pinnedGenerator[0x8];   // hkRefPtr<hkbGenerator>, 0x90
    __declspec(align(8)) uint8_t m_boneIndices[0x8];   // hkRefPtr<hkbBoneIndexArray>, 0x98
    float m_fraction;   // 0xa0
};   // 0xa8
