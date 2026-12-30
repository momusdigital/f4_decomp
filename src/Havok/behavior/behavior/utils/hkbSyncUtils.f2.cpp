// Functions of Havok/behavior/behavior/utils/hkbSyncUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419bb570  Havok/behavior/behavior/utils/hkbSyncUtils.cpp:90
namespace ns_hkbSyncUtils_findAndInitializeSyncData {
template <class T> class hkLocalArray : public hkArray<T> {};
template <class T> class hkLocalBuffer {
public:
  T *m_data;
  T &operator[](int i) { return m_data[i]; }
};
class hkbGeneratorSyncInfo {
public:
  struct SyncPoint {
    int m_id;
    float m_time;
  };
  struct ActiveInterval {
    SyncPoint m_syncPoints[2];
    float m_fraction;
  };
  SyncPoint m_syncPoints[16];
  float m_duration, m_localTime, m_playbackSpeed;
  char m_numSyncPoints;
  hkBool m_isCyclic, m_isMirrored, m_isAdditive;
  ActiveInterval m_activeInterval;
  float m_nativePlaybackSpeed;
  bool computeActiveIntervalFromCommonPoints(int *, int);
  bool computeActiveIntervalFromOther(const hkbGeneratorSyncInfo &, bool);
};
class hkbSyncUtils {
public:
  static int computeCommonSyncPoints(hkbGeneratorSyncInfo **, int, int *const);
  static hkbGeneratorSyncInfo *
  findAndInitializeSyncData(hkbGeneratorSyncInfo *, int, hkLocalArray<float> &,
                            hkLocalArray<hkbGeneratorSyncInfo *> &,
                            hkLocalBuffer<float> &, hkLocalArray<int> &,
                            float &);
};

// src: PC_PDB_2019 0x1419bb570
hkbGeneratorSyncInfo *hkbSyncUtils::findAndInitializeSyncData(
    hkbGeneratorSyncInfo *parentSyncInfo, int numActiveSyncInfos,
    hkLocalArray<float> &allBlendWeights,
    hkLocalArray<hkbGeneratorSyncInfo *> &allSyncInfos,
    hkLocalBuffer<float> &durationsToNextSyncPoint,
    hkLocalArray<int> &commonSyncPointIds, float &outSumOfWeights) {
  outSumOfWeights = 0;
  for (int i = 0; i < allSyncInfos.getSize(); ++i)
    outSumOfWeights += allBlendWeights[i];
  if (outSumOfWeights <= 0) {
    parentSyncInfo->m_numSyncPoints = 0;
    parentSyncInfo->m_duration = parentSyncInfo->m_localTime = 0;
    parentSyncInfo->m_playbackSpeed = 1;
    parentSyncInfo->m_nativePlaybackSpeed = 1;
    parentSyncInfo->m_activeInterval.m_fraction = -1;
    return 0;
  }
  commonSyncPointIds.setSizeUnchecked(
      computeCommonSyncPoints(allSyncInfos.begin(), allSyncInfos.getSize(),
                              commonSyncPointIds.begin()));
  hkbGeneratorSyncInfo *master;
  if (!numActiveSyncInfos && parentSyncInfo->m_activeInterval.m_fraction != -1)
    master = parentSyncInfo;
  else {
    master = 0;
    hkbGeneratorSyncInfo *active = 0;
    float maxWeight = -1;

    for (int i = 0; i < allSyncInfos.getSize(); ++i) {
      if (allBlendWeights[i] > maxWeight) {
        master = allSyncInfos[i];
        maxWeight = allBlendWeights[i];
        if (master->m_activeInterval.m_fraction != -1)
          active = master;
      }
    }
    master = active ? active : master;
  }
  if (!master->computeActiveIntervalFromCommonPoints(
          commonSyncPointIds.begin(), commonSyncPointIds.getSize())) {
    master->m_duration = 0;
    parentSyncInfo->m_duration = parentSyncInfo->m_localTime = 0;
    parentSyncInfo->m_activeInterval.m_fraction = -1;
    parentSyncInfo->m_playbackSpeed = 1;
    return 0;
  }
  for (int i = allSyncInfos.getSize() - 1; i >= 0; --i) {
    if (allSyncInfos[i] && allSyncInfos[i] != master) {
      bool recompute = i > numActiveSyncInfos - 1;
      if (!allSyncInfos[i]->computeActiveIntervalFromOther(*master,
                                                           recompute)) {
        if (!recompute)
          --numActiveSyncInfos;
        allSyncInfos[i]->m_duration = 0;
        outSumOfWeights -= allBlendWeights[i];
        allSyncInfos.removeAtAndCopy(i);
        allBlendWeights.removeAtAndCopy(i);
      }
    }
  }
  for (int i = 0; i < allSyncInfos.getSize(); ++i)
    if (allSyncInfos[i])
      durationsToNextSyncPoint[i] =
          allSyncInfos[i]->m_activeInterval.m_syncPoints[1].m_time -
          allSyncInfos[i]->m_localTime;
  return master;
}
}   // namespace ns_hkbSyncUtils_findAndInitializeSyncData

// @f4 0x1419bb850  Havok/behavior/behavior/utils/hkbSyncUtils.cpp:202
namespace ns_hkbSyncUtils_updatePlaybackSpeeds {
template<class T> class hkLocalArray : public hkArray<T> {};
template<class T> class hkLocalBuffer {
public:
    T* m_data;
    T& operator[](int i) { return m_data[i]; }
};
class hkbGeneratorSyncInfo {
public:
    struct SyncPoint {
        int m_id;
        float m_time;
    };
    struct ActiveInterval {
        SyncPoint m_syncPoints[2];
        float m_fraction;
    };
    SyncPoint m_syncPoints[16];
    float m_duration, m_localTime, m_playbackSpeed;
    char m_numSyncPoints;
    hkBool m_isCyclic, m_isMirrored, m_isAdditive;
    ActiveInterval m_activeInterval;
    float m_nativePlaybackSpeed;
};
class hkbSyncUtils {
protected:
    static void updatePlaybackSpeeds(hkLocalArray<hkbGeneratorSyncInfo*>&, hkbGeneratorSyncInfo*,
        hkbGeneratorSyncInfo*, hkLocalBuffer<float>&, float, const hkLocalArray<int>&);
};

// src: PC_PDB_2019 0x1419bb850
void hkbSyncUtils::updatePlaybackSpeeds(hkLocalArray<hkbGeneratorSyncInfo*>& allSyncInfos,
    hkbGeneratorSyncInfo* masterSyncInfo, hkbGeneratorSyncInfo* parentSyncInfo,
    hkLocalBuffer<float>& durationsToNextSyncPoint, float desiredDurationToNextSyncPoint,
    const hkLocalArray<int>& commonSyncPointIds)
{
    if (desiredDurationToNextSyncPoint > 0.0001f && masterSyncInfo->m_activeInterval.m_syncPoints[1].m_id != -2) {
        for (int i = 0; i < allSyncInfos.getSize(); ++i) {
            if (allSyncInfos[i]) {
                allSyncInfos[i]->m_playbackSpeed = durationsToNextSyncPoint[i] / desiredDurationToNextSyncPoint;
                if (durationsToNextSyncPoint[i] == 0.0f || desiredDurationToNextSyncPoint <= 0.000001f)
                    allSyncInfos[i]->m_playbackSpeed = 1.0f;
            }
        }
    }
    if (masterSyncInfo && masterSyncInfo->m_playbackSpeed != 0.0f) {
        parentSyncInfo->m_numSyncPoints = 0;
        parentSyncInfo->m_nativePlaybackSpeed = masterSyncInfo->m_nativePlaybackSpeed;
        for (int i = 0; i < masterSyncInfo->m_numSyncPoints; ++i) {
            const hkbGeneratorSyncInfo::SyncPoint& point = masterSyncInfo->m_syncPoints[i];
            if (commonSyncPointIds.indexOf(point.m_id) != -1) {
                parentSyncInfo->m_syncPoints[parentSyncInfo->m_numSyncPoints].m_id = point.m_id;
                parentSyncInfo->m_syncPoints[parentSyncInfo->m_numSyncPoints].m_time = point.m_time / masterSyncInfo->m_playbackSpeed;
                ++parentSyncInfo->m_numSyncPoints;
            }
        }
        parentSyncInfo->m_duration = masterSyncInfo->m_duration / masterSyncInfo->m_playbackSpeed;
        parentSyncInfo->m_localTime = masterSyncInfo->m_localTime / masterSyncInfo->m_playbackSpeed;
        parentSyncInfo->m_activeInterval.m_fraction = -1.0f;
        parentSyncInfo->m_activeInterval = masterSyncInfo->m_activeInterval;
        parentSyncInfo->m_activeInterval.m_syncPoints[0].m_time = masterSyncInfo->m_activeInterval.m_syncPoints[0].m_time / masterSyncInfo->m_playbackSpeed;
        parentSyncInfo->m_activeInterval.m_syncPoints[1].m_time = masterSyncInfo->m_activeInterval.m_syncPoints[1].m_time / masterSyncInfo->m_playbackSpeed;
    }
    parentSyncInfo->m_playbackSpeed = 1.0f;
}
}   // namespace ns_hkbSyncUtils_updatePlaybackSpeeds
