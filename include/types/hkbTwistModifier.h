// hkbTwistModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkStringPtr;
class hkbCharacter;
class hkbContext;

class hkbTwistModifier : public hkbModifier
{
public:
    virtual ~hkbTwistModifier();
    virtual void activate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    void getBonesForChain(short &, short &) const;

    hkVector4f m_axisOfRotation;   // 0x60
    float m_twistAngle;   // 0x70
    short m_startBoneIndex;   // 0x74
    short m_endBoneIndex;   // 0x76
    uint8_t m_setAngleMethod[0x1];   // hkEnum<enum hkbTwistModifier::SetAngleMethod,signed char>, 0x78
    uint8_t m_rotationAxisCoordinates[0x1];   // hkEnum<enum hkbTwistModifier::RotationAxisCoordinates,signed char>, 0x79
    hkBool m_isAdditive;   // 0x7a
    __declspec(align(8)) uint8_t m_boneChainIndices[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x80
    __declspec(align(8)) uint8_t m_parentBoneIndices[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x90
};   // 0xa0
