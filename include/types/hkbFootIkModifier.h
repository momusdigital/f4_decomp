// hkbFootIkModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbFootIkGains.h"
#include "types/hkbModifier.h"

class hkQsTransformf;
class hkStringPtr;
class hkVector4f;
class hkaPose;
class hkaSkeleton;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;

class hkbFootIkModifier : public hkbModifier
{
public:
    virtual ~hkbFootIkModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    void setup(const hkbContext &, const hkaSkeleton &);
    void adjustHipOrientation(const hkbContext &, hkbGeneratorOutput &, hkaPose &, const hkVector4f &, float);
    void alignWorldFromModelUpWithGroundNormal(const hkbContext &, const hkVector4f &, hkbGeneratorOutput &, float);
    void computeGroundNormal(const hkbContext &, const hkQsTransformf &, const hkVector4f &, hkVector4f &);
    bool computePlaneNormal(const hkVector4f *, const int, const hkVector4f &, hkVector4f &);
    bool computePlaneForward(const hkVector4f *, const int, const hkVector4f &, const hkVector4f &, hkVector4f &);

    hkbFootIkGains m_gains;   // 0x58
    __declspec(align(8)) uint8_t m_legs[0x10];   // hkArray<hkbFootIkModifier::Leg,hkContainerHeapAllocator>, 0x88
    float m_raycastDistanceUp;   // 0x98
    float m_raycastDistanceDown;   // 0x9c
    float m_originalGroundHeightMS;   // 0xa0
    float m_errorOut;   // 0xa4
    float m_verticalOffset;   // 0xa8
    unsigned int m_collisionFilterInfo;   // 0xac
    float m_forwardAlignFraction;   // 0xb0
    float m_sidewaysAlignFraction;   // 0xb4
    float m_sidewaysSampleWidth;   // 0xb8
    hkBool m_useTrackData;   // 0xbc
    hkBool m_lockFeetWhenPlanted;   // 0xbd
    hkBool m_useCharacterUpVector;   // 0xbe
    hkBool m_keepSourceFootEndAboveGround;   // 0xbf
    uint8_t m_alignMode[0x1];   // hkEnum<enum hkbFootIkModifier::AlignMode,signed char>, 0xc0
    __declspec(align(8)) uint8_t m_internalLegData[0x10];   // hkArray<hkbFootIkModifier::InternalLegData,hkContainerHeapAllocator>, 0xc8
    float m_prevIsFootIkEnabled;   // 0xd8
    hkBool m_isSetUp;   // 0xdc
    hkBool m_isGroundPositionValid;   // 0xdd
};   // 0xe0
