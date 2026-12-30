// hkbBlendingTransitionEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"
#include "types/hkbTransitionEffect.h"

class hkReferencedObject;
class hkbBehaviorGraph;
class hkbContext;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;

class hkClass;
class hkbBlendingTransitionEffect : public hkbTransitionEffect
{
public:
    virtual ~hkbBlendingTransitionEffect();
    virtual bool isSyncable(hkbBehaviorGraph &);
    virtual bool hasToGeneratorBeenActivatedInThisFrame() const;
    virtual bool useFromGeneratorToSyncOnly() const;
    virtual const hkbGeneratorSyncInfo &getFromGeneratorSyncInfo(hkbBehaviorGraph &);
    virtual float getTransitionDuration() const;
    virtual void activate(const hkbContext &);
    void update(const hkbContext &, float, const hkbGenerator *);
    virtual void update(const hkbContext &, float);
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    void updateSync(const hkbContext &, const hkbGenerator *);
    virtual void updateSync(const hkbContext &);
    virtual bool isDone();
    void updateTimeRemaining(float, const hkbGeneratorSyncInfo &);
    virtual hkReferencedObject *createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);

    float m_duration;   // 0xa8
    float m_toGeneratorStartTimeFraction;   // 0xac
    uint8_t m_flags[0x2];   // hkFlags<enum hkbBlendingTransitionEffect::FlagBits,unsigned short>, 0xb0
    uint8_t m_endMode[0x1];   // hkEnum<enum hkbBlendingTransitionEffect::EndMode,signed char>, 0xb2
    uint8_t m_blendCurve[0x1];   // hkEnum<enum hkbBlendCurveUtils::BlendCurve,signed char>, 0xb3
    short m_alignmentBone;   // 0xb4
    hkVector4f m_fromPos;   // 0xc0
    hkQuaternionf m_fromRot;   // 0xd0
    hkVector4f m_toPos;   // 0xe0
    hkQuaternionf m_toRot;   // 0xf0
    hkVector4f m_lastPos;   // 0x100
    hkQuaternionf m_lastRot;   // 0x110
    __declspec(align(8)) uint8_t m_characterPoseAtBeginningOfTransition[0x10];   // hkArray<hkQsTransformf,hkContainerHeapAllocator>, 0x120
    float m_timeRemaining;   // 0x130
    float m_timeInTransition;   // 0x134
    uint8_t m_toGeneratorSelfTranstitionMode[0x1];   // hkEnum<enum hkbTransitionEffect::SelfTransitionMode,signed char>, 0x138
    hkBool m_initializeCharacterPose;   // 0x139
    hkBool m_alignThisFrame;   // 0x13a
    hkBool m_alignmentFinished;   // 0x13b

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x140
