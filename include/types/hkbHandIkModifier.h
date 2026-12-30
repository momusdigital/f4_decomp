// hkbHandIkModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbModifier.h"

class hkQsTransformf;
class hkQuaternionf;
class hkStringPtr;
class hkVector4f;
class hkaPose;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;

class hkbHandIkModifier : public hkbModifier
{
public:
    virtual ~hkbHandIkModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    void doArmIKModelSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &, hkaPose &);
    void doArmIKWorldSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &, const hkQsTransformf &, hkaPose &);
    void orientHand(int, float, const hkVector4f &, const hkQsTransformf &, hkaPose &);

    __declspec(align(8)) uint8_t m_hands[0x10];   // hkArray<hkbHandIkModifier::Hand,hkContainerHeapAllocator>, 0x58
    uint8_t m_fadeInOutCurve[0x1];   // hkEnum<enum hkbBlendCurveUtils::BlendCurve,signed char>, 0x68
    __declspec(align(8)) uint8_t m_internalHandData[0x10];   // hkArray<hkbHandIkModifier::InternalHandData,hkContainerHeapAllocator>, 0x70
};   // 0x80
