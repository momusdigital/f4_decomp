// Functions of Havok/behavior/behavior/utils/hkbSyncUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <float.h>

// @f4 0x1419bae60  Havok/behavior/behavior/utils/hkbSyncUtils.cpp:310
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

template <class T> class hkLocalBuffer {
public:
  __forceinline hkLocalBuffer(int n) : m_data(hkAllocateStack<T>(n)), m_size(n) {}
  __forceinline ~hkLocalBuffer() { hkDeallocateStack<T>(m_data, m_size); }
  T *m_data;
  int m_size;
  __forceinline T &operator[](int i) { return m_data[i]; }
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

class hkaAnimatedReferenceFrame : public hkReferencedObject {
public:
  enum hkaReferenceFrameTypeEnum {
    REFERENCE_FRAME_UNKNOWN,
    REFERENCE_FRAME_DEFAULT,
    REFERENCE_FRAME_PARAMETRIC
  };
  virtual void getReferenceFrame(hkReal, hkQsTransformf &) const = 0;
  virtual void getDeltaReferenceFrame(hkReal, hkReal, int, hkQsTransformf &, hkReal,
                                      hkReal) const = 0;
  virtual hkReal getDuration() const = 0;
  hkEnum<hkaReferenceFrameTypeEnum, hkInt8> m_frameType;
};

class hkaParameterizedReferenceFrame : public hkaAnimatedReferenceFrame {
public:
  virtual void getParameters(hkVector4f &) const = 0;
  virtual hkReal getDistanceCovered() const = 0;
};

class hkaAnimation : public hkReferencedObject {
public:
  int m_type;
  hkReal m_duration;
  int m_numberOfTransformTracks;
  int m_numberOfFloatTracks;
  hkRefPtr<hkaAnimatedReferenceFrame> m_extractedMotion;
};

class hkaAnimationBinding : public hkReferencedObject {
public:
  const char *m_originalSkeletonName;
  hkRefPtr<hkaAnimation> m_animation;
};

class hkaAnimationControl : public hkReferencedObject {
public:
  hkReal m_localTime, m_weight;
  hkArray<hkUint8> m_transformTrackWeights, m_floatTrackWeights;
  hkRefPtr<const hkaAnimationBinding> m_binding;
};

class hkaDefaultAnimationControl : public hkaAnimationControl {};

class hkbGenerator {
  char nodeAndPartitionInfo[120];
  hkbGeneratorSyncInfo *m_syncInfo;
  char m_pad[4];
};

class hkbClipGenerator : public hkbGenerator {
public:
  const char *m_animationBundleName, *m_animationName;
  hkRefPtr<class hkbClipTriggerArray> m_triggers;
  unsigned m_userPartitionMask;
  hkReal m_cropStartAmountLocalTime, m_cropEndAmountLocalTime, m_startTime;
  hkReal m_playbackSpeed, m_enforcedDuration, m_userControlledTimeFraction;
  short m_animationBindingIndex;
  char m_mode, m_flags;
  hkArray<class hkaAnimationSampleOnlyJobData> m_animDatas;
  hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
};

class hkbSyncUtils {
public:
  static void computePlaybackSpeedsVelocityBased(hkbGenerator **activeGenerators,
                                                 hkbGeneratorSyncInfo **activeSyncInfos,
                                                 hkReal *activeBlendWeights, int numActiveSyncInfos,
                                                 hkbGenerator **newGenerators,
                                                 hkbGeneratorSyncInfo **newSyncInfos,
                                                 hkReal *newBlendWeights, int numNewSyncInfos,
                                                 hkbGeneratorSyncInfo *parentSyncInfo);

  static int computeCommonSyncPoints(hkbGeneratorSyncInfo **, int, int *const);
};

// The static sync helper takes the parent first, with no object argument.
// @f4-second-body 0x1419bb570
hkbGeneratorSyncInfo *hkbSyncUtils_findAndInitializeSyncData(hkbGeneratorSyncInfo *parentSyncInfo, int numActiveSyncInfos,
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
  commonSyncPointIds.setSizeUnchecked(hkbSyncUtils::computeCommonSyncPoints(
      allSyncInfos.begin(), allSyncInfos.getSize(), commonSyncPointIds.begin()));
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
  if (!master->computeActiveIntervalFromCommonPoints(commonSyncPointIds.begin(),
                                                     commonSyncPointIds.getSize())) {
    master->m_duration = 0;
    parentSyncInfo->m_duration = parentSyncInfo->m_localTime = 0;
    parentSyncInfo->m_activeInterval.m_fraction = -1;
    parentSyncInfo->m_playbackSpeed = 1;
    return 0;
  }
  for (int i = allSyncInfos.getSize() - 1; i >= 0; --i) {
    if (allSyncInfos[i] && allSyncInfos[i] != master) {
      bool recompute = i > numActiveSyncInfos - 1;
      if (!allSyncInfos[i]->computeActiveIntervalFromOther(*master, recompute)) {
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
          allSyncInfos[i]->m_activeInterval.m_syncPoints[1].m_time - allSyncInfos[i]->m_localTime;
  return master;
}

// The static playback helper takes the sync array first, with no object argument.
// @f4-second-body 0x1419bb850
void hkbSyncUtils_updatePlaybackSpeeds(hkLocalArray<hkbGeneratorSyncInfo *> &allSyncInfos,
                   hkbGeneratorSyncInfo *masterSyncInfo, hkbGeneratorSyncInfo *parentSyncInfo,
                   hkLocalBuffer<float> &durationsToNextSyncPoint,
                   float desiredDurationToNextSyncPoint,
                   const hkLocalArray<int> &commonSyncPointIds) {
  if (desiredDurationToNextSyncPoint > 0.0001f &&
      masterSyncInfo->m_activeInterval.m_syncPoints[1].m_id != -2) {
    for (int i = 0; i < allSyncInfos.getSize(); ++i) {
      if (allSyncInfos[i]) {
        allSyncInfos[i]->m_playbackSpeed =
            durationsToNextSyncPoint[i] / desiredDurationToNextSyncPoint;
        if (durationsToNextSyncPoint[i] == 0.0f || desiredDurationToNextSyncPoint <= 0.000001f)
          allSyncInfos[i]->m_playbackSpeed = 1.0f;
      }
    }
  }
  if (masterSyncInfo && masterSyncInfo->m_playbackSpeed != 0.0f) {
    parentSyncInfo->m_numSyncPoints = 0;
    parentSyncInfo->m_nativePlaybackSpeed = masterSyncInfo->m_nativePlaybackSpeed;
    for (int i = 0; i < masterSyncInfo->m_numSyncPoints; ++i) {
      const hkbGeneratorSyncInfo::SyncPoint &point = masterSyncInfo->m_syncPoints[i];
      if (commonSyncPointIds.indexOf(point.m_id) != -1) {
        parentSyncInfo->m_syncPoints[parentSyncInfo->m_numSyncPoints].m_id = point.m_id;
        parentSyncInfo->m_syncPoints[parentSyncInfo->m_numSyncPoints].m_time =
            point.m_time / masterSyncInfo->m_playbackSpeed;
        ++parentSyncInfo->m_numSyncPoints;
      }
    }
    parentSyncInfo->m_duration = masterSyncInfo->m_duration / masterSyncInfo->m_playbackSpeed;
    parentSyncInfo->m_localTime = masterSyncInfo->m_localTime / masterSyncInfo->m_playbackSpeed;
    parentSyncInfo->m_activeInterval.m_fraction = -1.0f;
    parentSyncInfo->m_activeInterval = masterSyncInfo->m_activeInterval;
    parentSyncInfo->m_activeInterval.m_syncPoints[0].m_time =
        masterSyncInfo->m_activeInterval.m_syncPoints[0].m_time / masterSyncInfo->m_playbackSpeed;
    parentSyncInfo->m_activeInterval.m_syncPoints[1].m_time =
        masterSyncInfo->m_activeInterval.m_syncPoints[1].m_time / masterSyncInfo->m_playbackSpeed;
  }
  parentSyncInfo->m_playbackSpeed = 1.0f;
}

// src: PC_PDB_2019 0x1419bae60
void hkbSyncUtils::computePlaybackSpeedsVelocityBased(
    hkbGenerator **activeGenerators, hkbGeneratorSyncInfo **activeSyncInfos,
    hkReal *activeBlendWeights, int numActiveSyncInfos, hkbGenerator **newGenerators,
    hkbGeneratorSyncInfo **newSyncInfos, hkReal *newBlendWeights, int numNewSyncInfos,
    hkbGeneratorSyncInfo *parentSyncInfo) {
  const int numAll = numActiveSyncInfos + numNewSyncInfos;
  hkLocalArray<hkbGeneratorSyncInfo *> allSyncInfos(numAll);
  allSyncInfos.append(activeSyncInfos, numActiveSyncInfos);
  allSyncInfos.append(newSyncInfos, numNewSyncInfos);

  hkLocalArray<hkReal> allBlendWeights(numAll);
  allBlendWeights.append(activeBlendWeights, numActiveSyncInfos);
  allBlendWeights.append(newBlendWeights, numNewSyncInfos);

  hkLocalArray<hkbGenerator *> allGenerators(numAll);
  allGenerators.append(activeGenerators, numActiveSyncInfos);
  allGenerators.append(newGenerators, numNewSyncInfos);

  hkLocalArray<int> commonSyncPointIds(16);
  hkLocalBuffer<hkReal> durationsToNextSyncPoint(allSyncInfos.getSize());

  hkReal sumOfWeights;
  hkbGeneratorSyncInfo *masterSyncInfo =
      hkbSyncUtils_findAndInitializeSyncData(parentSyncInfo, numActiveSyncInfos, allBlendWeights, allSyncInfos,
                    durationsToNextSyncPoint, commonSyncPointIds, sumOfWeights);
  if (masterSyncInfo && sumOfWeights > 0.0f) {
    hkReal desiredDurationToNextSyncPoint = 0.0f;
    hkReal weightedDistance = 0.0f;
    hkReal weightedSpeed = 0.0f;
    const int numGenerators = allGenerators.getSize();
    for (int i = 0; i < numGenerators; ++i) {
      const hkReal &blend = allBlendWeights[i];
      if (blend > FLT_EPSILON) {
        const hkReal weight = blend;
        hkbClipGenerator *clip = static_cast<hkbClipGenerator *>(allGenerators[i]);
        hkaDefaultAnimationControl *control = clip->m_animationControl;
        if (control && control->m_binding) {
          const hkaAnimation *animation = control->m_binding->m_animation;
          const hkaAnimatedReferenceFrame *motion = animation->m_extractedMotion;
          if (motion->m_frameType == hkaAnimatedReferenceFrame::REFERENCE_FRAME_PARAMETRIC) {
            const hkaParameterizedReferenceFrame *frame =
                static_cast<const hkaParameterizedReferenceFrame *>(motion);
            const hkReal fraction = durationsToNextSyncPoint[i] / animation->m_duration;
            weightedDistance += frame->getDistanceCovered() * fraction * weight;
            weightedSpeed += (frame->getDistanceCovered() / animation->m_duration) * weight;
          }
        }
      }
    }
    if (weightedSpeed > 0.0f) {
      desiredDurationToNextSyncPoint = weightedDistance / weightedSpeed;
    }
    hkbSyncUtils_updatePlaybackSpeeds(allSyncInfos, masterSyncInfo, parentSyncInfo, durationsToNextSyncPoint,
                  desiredDurationToNextSyncPoint, commonSyncPointIds);
  }
}
