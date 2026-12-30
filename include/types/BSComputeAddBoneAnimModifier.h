// BSComputeAddBoneAnimModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkStringPtr;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;

class BSComputeAddBoneAnimModifier : public hkbModifier
{
public:
    virtual ~BSComputeAddBoneAnimModifier();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);

    short m_boneIndex;   // 0x58
    hkVector4f m_translationLSOut;   // 0x60
    hkQuaternionf m_rotationLSOut;   // 0x70
    hkVector4f m_scaleLSOut;   // 0x80
    char *m_pSkeletonMemory;   // 0x90
};   // 0xa0
