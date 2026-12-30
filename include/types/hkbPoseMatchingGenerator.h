// hkbPoseMatchingGenerator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkQuaternionf.h"
#include "types/hkbBlenderGenerator.h"

class hkClass;
class hkaPoseMatchingUtility;
class hkbContext;

class hkbPoseMatchingGenerator : public hkbBlenderGenerator
{
public:
    virtual ~hkbPoseMatchingGenerator();
    static const hkClass &staticClass();
    virtual void activate(const hkbContext &);
    virtual void updateSync(const hkbContext &);
    void updateInternal(const hkbContext &, float);

    hkQuaternionf m_worldFromModelRotation;   // 0xe0
    float m_blendSpeed;   // 0xf0
    float m_minSpeedToSwitch;   // 0xf4
    float m_minSwitchTimeNoError;   // 0xf8
    float m_minSwitchTimeFullError;   // 0xfc
    int m_startPlayingEventId;   // 0x100
    int m_startMatchingEventId;   // 0x104
    short m_rootBoneIndex;   // 0x108
    short m_otherBoneIndex;   // 0x10a
    short m_anotherBoneIndex;   // 0x10c
    short m_pelvisIndex;   // 0x10e
    uint8_t m_mode[0x1];   // hkEnum<enum hkbPoseMatchingGenerator::Mode,signed char>, 0x110
    int m_currentMatch;   // 0x114
    int m_bestMatch;   // 0x118
    float m_timeSinceBetterMatch;   // 0x11c
    float m_error;   // 0x120
    hkBool m_resetCurrentMatchLocalTime;   // 0x124
    hkaPoseMatchingUtility *m_poseMatchingUtility;   // 0x128
};   // 0x130
