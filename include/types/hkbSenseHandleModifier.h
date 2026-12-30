// hkbSenseHandleModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkStringPtr.h"
#include "types/hkVector4f.h"
#include "types/hkbHandle.h"
#include "types/hkbModifier.h"

class hkReferencedObject;
class hkStringPtr;
class hkVector4f;
class hkbCharacter;
class hkbClosestLocalFrameCollector;
class hkbContext;
class hkbGeneratorOutput;
class hkbPhysicsInterface;

class hkbSenseHandleModifier : public hkbModifier
{
public:
    virtual ~hkbSenseHandleModifier();
    virtual void activate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    void computeMinAndMaxDistance(float &, float &) const;
    void senseInRigidBodies(const hkVector4f &, float, float, const hkbContext &);
    void senseInGroup(const hkVector4f &, float, float, const hkbContext &);
    void senseInRigidBody(hkbPhysicsInterface *, const hkVector4f &, float, hkReferencedObject *, hkbClosestLocalFrameCollector &);
    void senseInSkeleton(const hkVector4f &, float, hkbCharacter &, hkbClosestLocalFrameCollector &);
    void setOutputProperties();

    hkbHandle m_handle;   // 0x58
    hkVector4f m_sensorLocalOffset;   // 0x90
    __declspec(align(8)) uint8_t m_ranges[0x10];   // hkArray<hkbSenseHandleModifier::Range,hkContainerHeapAllocator>, 0xa0
    __declspec(align(8)) uint8_t m_handleOut[0x8];   // hkRefPtr<hkbHandle>, 0xb0
    __declspec(align(8)) uint8_t m_handleIn[0x8];   // hkRefPtr<hkbHandle>, 0xb8
    hkStringPtr m_localFrameName;   // 0xc0
    hkStringPtr m_sensorLocalFrameName;   // 0xc8
    float m_minDistance;   // 0xd0
    float m_maxDistance;   // 0xd4
    float m_distanceOut;   // 0xd8
    unsigned int m_collisionFilterInfo;   // 0xdc
    short m_sensorRagdollBoneIndex;   // 0xe0
    short m_sensorAnimationBoneIndex;   // 0xe2
    uint8_t m_sensingMode[0x1];   // hkEnum<enum hkbSenseHandleModifier::SensingMode,signed char>, 0xe4
    hkBool m_extrapolateSensorPosition;   // 0xe5
    hkBool m_keepFirstSensedHandle;   // 0xe6
    hkBool m_foundHandleOut;   // 0xe7
    float m_timeSinceLastModify;   // 0xe8
    int m_rangeIndexForEventToSendNextUpdate;   // 0xec

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void computeSensorPosWS(const hkbContext &, hkbGeneratorOutput &, hkVector4f &);
    void senseInSkeletons(const hkVector4f &, float, float, const hkbContext &);
};   // 0xf0
