// Functions of Havok/behavior/behavior/modifier/lookat/hkbLookAtModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fd1c90  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifierUtils.cpp:23
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern int hkBitFieldBase_countOnes(const hkUint32 *words, int numBits);

class hkaSkeleton {
public:
  char m_pad[0x18];
  hkArray<hkInt16> m_parentIndices;
  hkArray<char> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
};

class hkaLookAtIkSolver {
public:
  struct Setup {
    hkVector4f m_fwdLS;
    hkVector4f m_eyePositionLS;
    hkVector4f m_limitAxisMS;
    float m_limitAngle;
  };
  struct RangeLimits {
    float m_limitAngleUp;
    float m_limitAngleDown;
    float m_limitAngleLeft;
    float m_limitAngleRight;
    hkVector4f m_upAxisMS;
  };
  static hkBool solve(const Setup &setup, const hkVector4f &targetMS, float gain, hkQsTransformf &boneModelSpaceInOut,
                      const RangeLimits *range);
};

class hkbGeneratorPartitionInfo {
public:
  __forceinline bool hasPartitions() const { return m_numMaxPartitions > 0; }
  __forceinline hkInt16 getTrackIndexFromBoneIndex(hkInt16 boneIndex) const
  {
    if (boneIndex == 0) {
      return 0;
    }
    return !hasPartitions() ? boneIndex : (hkInt16)hkBitFieldBase_countOnes(m_boneMask, boneIndex);
  }

private:
  hkUint32 m_boneMask[8];
  hkUint32 m_partitionMask[1];
  hkInt16 m_numBones;
  hkInt16 m_numMaxPartitions;
};

class hkbGeneratorOutput {
public:
  enum StandardTracks { TRACK_WORLD_FROM_MODEL, TRACK_EXTRACTED_MOTION, TRACK_POSE };

  struct TrackHeader {
    hkInt16 m_capacity;
    hkInt16 m_numData;
    hkInt16 m_dataOffset;
    hkInt16 m_elementSizeBytes;
    float m_onFraction;
    hkInt8 m_flags;
    hkInt8 m_type;
  };
  struct Tracks {
    int m_numBytes;
    int m_numTracks;
    char m_masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  };

  __forceinline bool trackExists(int trackId) const
  {
    return (m_tracks->m_numTracks > trackId) && !(m_tracks->m_trackHeaders[trackId].m_flags & 0x10);
  }
  __forceinline hkQsTransformf *accessTrackDataQsTransform(int trackId) const
  {
    return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) +
                                              m_tracks->m_trackHeaders[trackId].m_dataOffset);
  }
  __forceinline int getNumBoneWeights() const
  {
    if (trackExists(TRACK_POSE)) {
      return m_tracks->m_trackHeaders[TRACK_POSE].m_numData + 1;
    }
    return 0;
  }
  __forceinline const hkQsTransformf &getWorldFromModel() const
  {
    return *accessTrackDataQsTransform(TRACK_WORLD_FROM_MODEL);
  }
  __forceinline hkQsTransformf *accessPoseLocal() { return accessTrackDataQsTransform(TRACK_POSE); }
  class Track {
  public:
    __forceinline Track(TrackHeader *header, float *data) : m_header(header), m_data(data) {}
    __forceinline hkQsTransformf *accessDataQsTransform() { return reinterpret_cast<hkQsTransformf *>(m_data); }
    __forceinline int getNumData() const { return m_header->m_numData; }

    TrackHeader *m_header;
    float *m_data;
  };
  __forceinline Track accessTrack(int trackId)
  {
    TrackHeader *header = &(m_tracks->m_trackHeaders[trackId]);
    float *data = reinterpret_cast<float *>(reinterpret_cast<char *>(m_tracks) +
                                            m_tracks->m_trackHeaders[trackId].m_dataOffset);
    return Track(header, data);
  }
  __forceinline float *accessBoneWeights()
  {
    Track trackInfo = accessTrack(TRACK_POSE);
    return reinterpret_cast<float *>(trackInfo.accessDataQsTransform() + trackInfo.getNumData());
  }
  __forceinline hkbGeneratorPartitionInfo &accessPartitionInfo()
  {
    return *reinterpret_cast<hkbGeneratorPartitionInfo *>(accessBoneWeights() + ((getNumBoneWeights() + 3) & ~3));
  }

  Tracks *m_tracks;
};

class hkbGeneratorOutputUtils {
public:
  static bool isBoneWithinRange(const hkbGeneratorOutput &output, const hkaSkeleton &skeleton, short leafwardBoneIdx,
                                short rootwardBoneIdx);
  static void fillInMissingBone(hkbGeneratorOutput &inOut, short boneIndex, const hkQsTransformf *referencePose);
};

class hkbLookAtModifier {
public:
  char m_pad[0x60];
  hkVector4f m_targetWS;
  hkVector4f m_headForwardLS;
  hkVector4f m_neckForwardLS;
  hkVector4f m_neckRightLS;
  hkVector4f m_eyePositionHS;
  float m_newTargetGain;
  float m_onGain;
  float m_offGain;
  float m_limitAngleDegrees;
  float m_limitAngleLeft;
  float m_limitAngleRight;
  float m_limitAngleUp;
  float m_limitAngleDown;
  hkInt16 m_headIndex;
  hkInt16 m_neckIndex;
  hkBool m_isOn;
  hkBool m_individualLimitsOn;
  hkBool m_isTargetInsideLimitCone;
  hkVector4f m_lookAtLastTargetWS;
  float m_lookAtWeight;
};

class hkbLookAtModifierUtils {
public:
  static void modifyInternal(hkbLookAtModifier &mod, const hkaSkeleton *animationSkeleton, hkbGeneratorOutput &inOut,
                             float timeOffset);
};

// src: PC_PDB_2019 0x141fd1c90
void hkbLookAtModifierUtils::modifyInternal(hkbLookAtModifier &mod, const hkaSkeleton *animationSkeleton,
                                            hkbGeneratorOutput &inOut, float timeOffset)
{
  if (!hkbGeneratorOutputUtils::isBoneWithinRange(inOut, *animationSkeleton, mod.m_headIndex, 0) ||
      !hkbGeneratorOutputUtils::isBoneWithinRange(inOut, *animationSkeleton, mod.m_neckIndex, 0)) {
    return;
  }

  hkVector4f lookAtLastTargetWS = mod.m_lookAtLastTargetWS;
  float lookAtWeight = mod.m_lookAtWeight;
  bool isOn = mod.m_isOn;
  bool isTargetInsideLimitCone;

  const hkQsTransformf *referencePose = animationSkeleton->m_referencePose.begin();
  hkbGeneratorOutputUtils::fillInMissingBone(inOut, mod.m_headIndex, referencePose);
  hkbGeneratorOutputUtils::fillInMissingBone(inOut, mod.m_neckIndex, referencePose);

  hkQsTransformf *poseLocal = inOut.accessPoseLocal();
  const hkbGeneratorPartitionInfo &partitionInfo = inOut.accessPartitionInfo();

  hkInt16 boneIndex = mod.m_headIndex;
  const hkInt16 headTrack = partitionInfo.getTrackIndexFromBoneIndex(boneIndex);
  hkQsTransformf headMS = poseLocal[headTrack];
  const hkQsTransformf headLocal = headMS;
  hkQsTransformf &neckLocal = poseLocal[partitionInfo.getTrackIndexFromBoneIndex(mod.m_neckIndex)];
  hkQsTransformf neckMS = neckLocal;
  {
    hkQsTransformf headInNeckChildSpace = headLocal;

    boneIndex = animationSkeleton->m_parentIndices[boneIndex];
    while (boneIndex >= 0) {
      hkbGeneratorOutputUtils::fillInMissingBone(inOut, boneIndex, referencePose);
      headMS.setMul(poseLocal[partitionInfo.getTrackIndexFromBoneIndex(boneIndex)], headMS);
      boneIndex = animationSkeleton->m_parentIndices[boneIndex];
      if (boneIndex == mod.m_neckIndex) {
        headInNeckChildSpace = headMS;
      }
  }

    neckMS.setMulMulInverse(headMS, headInNeckChildSpace);
  }
  neckMS.m_rotation.normalize();

  hkQsTransformf headParentMS;
  headParentMS.setMulMulInverse(headMS, poseLocal[headTrack]);

  hkVector4f forwardDirMS;
  forwardDirMS.setRotatedDir(headMS.m_rotation, mod.m_headForwardLS);

  hkVector4f targetWS = mod.m_targetWS;

  if (isOn) {
    hkVector4f targetMS;
    targetMS.setTransformedInversePos(inOut.getWorldFromModel(), targetWS);
    hkVector4f headToTarget;
    headToTarget.setSub(targetMS, headMS.m_translation);
    if (headToTarget.dot<3>(forwardDirMS).getReal() < 0.0f) {
      isOn = false;
    }
  }

  float targetWeight;
  float gain;
  if (isOn) {
    if (lookAtWeight > 0.0f) {
      lookAtLastTargetWS.setInterpolate(lookAtLastTargetWS, targetWS, hkSimdFloat32(mod.m_newTargetGain));
    } else {
      lookAtLastTargetWS = targetWS;
    }
    targetWeight = 1.0f;
    gain = mod.m_onGain;
  } else {
    gain = mod.m_offGain;
    targetWeight = 0.0f;
  }
  lookAtWeight += (targetWeight - lookAtWeight) * gain;

  if (lookAtWeight < 0.01f) {
    lookAtWeight = 0.0f;
    isTargetInsideLimitCone = false;
  } else {
    hkaLookAtIkSolver::Setup setup;
    setup.m_fwdLS = mod.m_headForwardLS;
    setup.m_eyePositionLS = mod.m_eyePositionHS;
    setup.m_limitAxisMS.setRotatedDir(neckMS.m_rotation, mod.m_neckForwardLS);
    setup.m_limitAxisMS.normalize<3>();
    setup.m_limitAngle = mod.m_limitAngleDegrees * 0.017453292f;

    hkVector4f targetMS;
    targetMS.setTransformedInversePos(inOut.getWorldFromModel(), lookAtLastTargetWS);

    hkVector4f neckRightMS;
    neckRightMS.setRotatedDir(neckMS.m_rotation, mod.m_neckRightLS);

    hkaLookAtIkSolver::RangeLimits range;
    range.m_upAxisMS.setCross(neckRightMS, setup.m_limitAxisMS);
    range.m_limitAngleUp = mod.m_limitAngleUp * 0.017453292f;
    range.m_limitAngleDown = mod.m_limitAngleDown * 0.017453292f;
    range.m_limitAngleLeft = mod.m_limitAngleLeft * 0.017453292f;
    range.m_limitAngleRight = mod.m_limitAngleRight * 0.017453292f;

    isTargetInsideLimitCone =
        hkaLookAtIkSolver::solve(setup, targetMS, lookAtWeight, headMS, mod.m_individualLimitsOn ? &range : 0);

    poseLocal[headTrack].setMulInverseMul(headParentMS, headMS);
  }

  if (timeOffset == 0.0f) {
    mod.m_lookAtLastTargetWS = lookAtLastTargetWS;
    mod.m_lookAtWeight = lookAtWeight;
    mod.m_isTargetInsideLimitCone = isTargetInsideLimitCone;
  }
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
