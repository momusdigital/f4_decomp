// hkbFootIkDriver: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"

class hkBool;
class hkQsTransformf;
class hkQuaternionf;
class hkVector4f;
class hkaPose;
class hkaSkeleton;
class hkbContext;
struct hkbFootIkGains;
class hkbGeneratorOutput;

class hkbFootIkDriver : public hkReferencedObject
{
public:
    virtual ~hkbFootIkDriver();
    void doFootIk(const hkbContext &, float, float, hkbGeneratorOutput &);
    void getAlignWithGroundRotation(hkQuaternionf &) const;
    hkBool getHitSomething() const;
    float getWorldFromModelFeedback() const;
    void reset();
    void setDisabled(hkBool);
    void setup(const hkbContext &, const hkaSkeleton &);
    void adjustHipOrientation(const hkbContext &, hkbGeneratorOutput &, hkaPose &, const hkVector4f &, hkbFootIkGains &);
    void alignWorldFromModelUpWithGroundNormal(const hkbContext &, const hkVector4f &, hkbGeneratorOutput &, hkbFootIkGains &);
    void computeGroundNormal(const hkbContext &, const hkQsTransformf &, const hkVector4f &, hkVector4f &);
    void computeGroundNormalForNarrowQuadrupeds(hkVector4f *, const int, const hkbContext &, const hkQsTransformf &, const hkVector4f &, hkVector4f &);
    void adjustGroundNormalUsingAlignFractions(const hkbContext &, const hkQsTransformf &, hkVector4f &);
    bool computePlaneNormal(const hkVector4f *, const int, const hkVector4f &, hkVector4f &);
    bool computePlaneForward(const hkVector4f *, const int, const hkVector4f &, const hkVector4f &, hkVector4f &);
    void calcCentroid(const hkVector4f *, const int, hkVector4f &);
    float computeError(float);
    static void computeAxis(const float, const hkVector4f &, hkVector4f &);

    __declspec(align(8)) uint8_t m_internalLegData[0x10];   // hkArray<hkbFootIkDriver::InternalLegData,hkContainerHeapAllocator>, 0x10
    hkVector4f m_errorOutTranslation;   // 0x20
    hkQuaternionf m_alignWithGroundRotation;   // 0x30
    __declspec(align(8)) uint8_t m_prevAnkleRotLSA[0x10];   // hkArray<hkQuaternionf,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_prevSetup[0x18];   // hkBitField, 0x50
    float m_worldFromModelFeedback;   // 0x68
    float m_prevIsFootIkEnabled;   // 0x6c
    hkBool m_isSetUp;   // 0x70
    hkBool m_isGroundPositionValid;   // 0x71
    hkBool m_isDisabled;   // 0x72
    float m_timeStep;   // 0x74
    float m_worldFromModelFeedbackGainGain;   // 0x78

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setTimestep(float);
    float getTimestep();
    void disableFootIk();
};   // 0x80
