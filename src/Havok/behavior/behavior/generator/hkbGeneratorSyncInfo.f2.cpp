// Functions of Havok/behavior/behavior/generator/hkbGeneratorSyncInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418bbe20  Havok/behavior/behavior/generator/hkbGeneratorSyncInfo.cpp:157
class hkbGeneratorSyncInfo
{
public:
    void computeLocalTimeFromOther(const hkbGeneratorSyncInfo& other);

protected:
    struct SyncPoint
    {
        int m_id;
        float m_time;
    };

    struct ActiveInterval
    {
        SyncPoint m_start;
        SyncPoint m_end;
        float m_fraction;
    };

    float computeActiveIntervalFraction(float time, float end, float start) const;

    enum { CLIP_BOUNDARY = -2, INVALID_SYNC_POINT = -1 };
    SyncPoint m_syncPoints[16];
    float m_duration;
    float m_localTime;
    float m_playbackSpeed;
    char m_numSyncPoints;
    hkBool m_isCyclic;
    hkBool m_isMirrored;
    hkBool m_isAdditive;
    ActiveInterval m_activeInterval;
    float m_nativePlaybackSpeed;
};

// src: PC_PDB_2019 0x1418bbe20
void hkbGeneratorSyncInfo::computeLocalTimeFromOther(const hkbGeneratorSyncInfo& other)
{
    float startTime;
    float endTime;
    if (m_activeInterval.m_start.m_id == CLIP_BOUNDARY && m_activeInterval.m_end.m_id == CLIP_BOUNDARY) {
        const float fraction = other.m_localTime / other.m_duration;
        startTime = m_activeInterval.m_start.m_time;
        endTime = m_activeInterval.m_end.m_time;
        m_localTime = startTime + fraction * (endTime - startTime);
    } else {
        const float otherTime = other.m_localTime;
        const float otherEnd = other.m_activeInterval.m_end.m_time;
        float otherStart;
        if (!(otherTime > otherEnd) && otherTime >= (otherStart = other.m_activeInterval.m_start.m_time)) {
            if (other.m_activeInterval.m_end.m_id == CLIP_BOUNDARY) {
                const float localStart = m_activeInterval.m_start.m_time;
                endTime = m_activeInterval.m_end.m_time;
                m_localTime = (otherTime - otherStart) + localStart;
                if (m_localTime > endTime) {
                    if (m_isCyclic) {
                        while (m_localTime > m_duration) {
                            m_localTime -= m_duration;
                        }
                        if (localStart > m_localTime) {
                            m_activeInterval.m_start.m_time = localStart - m_duration;
                        }
                    } else {
                        m_localTime = endTime;
                    }
                }
                startTime = m_activeInterval.m_start.m_time;
                m_activeInterval.m_fraction = computeActiveIntervalFraction(m_localTime, endTime, startTime);
            } else if (other.m_activeInterval.m_start.m_id == CLIP_BOUNDARY) {
                const float localEnd = m_activeInterval.m_end.m_time;
                m_localTime = localEnd - (otherEnd - otherTime);
                if (m_localTime < 0.0f) {
                    if (m_isCyclic) {
                        do {
                            m_localTime += m_duration;
                        } while (m_localTime < 0.0f);
                        if (m_localTime > localEnd) {
                            m_activeInterval.m_end.m_time = m_duration + localEnd;
                        }
                    } else {
                        m_localTime = 0.0f;
                    }
                }
                startTime = m_activeInterval.m_start.m_time;
                endTime = m_activeInterval.m_end.m_time;
                m_activeInterval.m_fraction = computeActiveIntervalFraction(m_localTime, endTime, startTime);
            } else {
                float fraction;
                const float otherFraction = other.m_activeInterval.m_fraction;
                if (otherFraction != -1.0f) {
                    fraction = otherFraction;
                } else {
                    if (other.m_activeInterval.m_start.m_id == INVALID_SYNC_POINT ||
                        other.m_activeInterval.m_end.m_id == INVALID_SYNC_POINT) {
                        fraction = computeActiveIntervalFraction(otherTime, other.m_duration, 0.0f);
                    } else {
                        fraction = computeActiveIntervalFraction(otherTime, otherEnd, otherStart);
                    }
                }
                endTime = m_activeInterval.m_end.m_time;
                startTime = m_activeInterval.m_start.m_time;
                m_localTime = (endTime - startTime) * fraction + startTime;
            }
        } else {
            float otherStart;
            float otherEnd;
            int previous = -1;
            int next = 0;
            for (; next < other.m_numSyncPoints; ++next) {
                if (!(otherTime > other.m_syncPoints[next].m_time)) {
                    break;
                }
                previous = next;
            }

            if (previous == -1) {
                if (other.m_isCyclic && other.m_numSyncPoints > 0) {
                    otherStart = other.m_syncPoints[other.m_numSyncPoints - 1].m_time - other.m_duration;
                } else {
                    otherStart = 0.0f;
                }
            } else {
                otherStart = other.m_syncPoints[previous].m_time;
            }

            if (next == other.m_numSyncPoints) {
                if (other.m_isCyclic && other.m_numSyncPoints > 0) {
                    otherEnd = other.m_duration + other.m_syncPoints[0].m_time;
                } else {
                    otherEnd = other.m_duration;
                }
            } else {
                otherEnd = other.m_syncPoints[next].m_time;
            }

            endTime = m_activeInterval.m_end.m_time;
            startTime = m_activeInterval.m_start.m_time;
            const float fraction = computeActiveIntervalFraction(otherTime, otherEnd, otherStart);
            m_localTime = fraction * (endTime - startTime) + startTime;
        }
    }

    if (m_localTime < 0.0f) {
        m_localTime += m_duration;
        m_activeInterval.m_start.m_time = m_duration + startTime;
        m_activeInterval.m_end.m_time = m_duration + endTime;
    }
}

// @f4 0x1418bc230  Havok/behavior/behavior/generator/hkbGeneratorSyncInfo.cpp:256
float hkbGeneratorSyncInfo_computeActiveIntervalFraction(uint64_t self,float localTime,float endTime,float startTime)
{
  float value1;

  value1 = 0.0;
  if (0.0 < endTime - startTime) {
    value1 = (localTime - startTime) / (endTime - startTime);
  }
  return value1;
}
