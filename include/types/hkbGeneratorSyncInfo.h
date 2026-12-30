// hkbGeneratorSyncInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

class hkbContext;

class hkbGeneratorSyncInfo
{
public:
    void setUnsyncable();
    void mirrorSyncInfo(const hkbContext &);
    bool computeActiveIntervalFromCommonPoints(int *, int);
    bool computeActiveIntervalFromOther(const hkbGeneratorSyncInfo &, bool);
    void computeLocalTimeFromOther(const hkbGeneratorSyncInfo &);
    float computeActiveIntervalFraction(float, float, float) const;

    __declspec(align(8)) uint8_t m_syncPoints[0x80];   // hkbGeneratorSyncInfo::SyncPoint[128], 0x0
    float m_duration;   // 0x80
    float m_localTime;   // 0x84
    float m_playbackSpeed;   // 0x88
    signed char m_numSyncPoints;   // 0x8c
    hkBool m_isCyclic;   // 0x8d
    hkBool m_isMirrored;   // 0x8e
    hkBool m_isAdditive;   // 0x8f
    __declspec(align(8)) uint8_t m_activeInterval[0x14];   // hkbGeneratorSyncInfo::ActiveInterval, 0x90
    float m_nativePlaybackSpeed;   // 0xa4
};   // 0xa8
