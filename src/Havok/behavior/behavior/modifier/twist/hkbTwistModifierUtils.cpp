// Functions of Havok/behavior/behavior/modifier/twist/hkbTwistModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fd4690  Havok/behavior/behavior/modifier/twist/hkbTwistModifierUtils.cpp:21
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

extern int hkBitFieldBase_countOnes(const hkUint32 *words,
                         int numBits); // hkBitField::countOnes

class hkaSkeleton : public hkReferencedObject {
public:
  char m_pad[0x38 - 0x10];
  hkArray<hkQsTransformf> m_referencePose; // 38
};

class hkbGeneratorPartitionInfo {
public:
  __forceinline bool hasPartitions() const { return m_numMaxPartitions > 0; }
  __forceinline hkInt16 getTrackIndexFromBoneIndex(hkInt16 boneIndex) const {
    if (boneIndex == 0) {
      return 0;
    }
    return !hasPartitions() ? boneIndex
                            : (hkInt16)hkBitFieldBase_countOnes(m_boneMask, boneIndex);
  }

private:
  hkUint32 m_boneMask[(256 + 31) / 32];     // 00
  hkUint32 m_partitionMask[(32 + 31) / 32]; // 20
  hkInt16 m_numBones;                       // 24
  hkInt16 m_numMaxPartitions;               // 26
};

class hkbGeneratorOutput {
public:
  enum StandardTracks {
    TRACK_WORLD_FROM_MODEL,
    TRACK_EXTRACTED_MOTION,
    TRACK_POSE
  };

  struct TrackHeader {
    hkInt16 m_capacity;
    hkInt16 m_numData;
    hkInt16 m_dataOffset;
    hkInt16 m_elementSizeBytes;
    hkFloat32 m_onFraction;
    hkInt8 m_flags;
    hkInt8 m_type;
  };
  struct Tracks {
    int m_numBytes;
    int m_numTracks;
    char m_masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  };

  __forceinline bool trackExists(int trackId) const {
    return (m_tracks->m_numTracks > trackId) &&
           !(m_tracks->m_trackHeaders[trackId].m_flags & 0x10);
  }
  __forceinline hkQsTransformf *accessTrackDataQsTransform(int trackId) {
    return reinterpret_cast<hkQsTransformf *>(
        reinterpret_cast<char *>(m_tracks) +
        m_tracks->m_trackHeaders[trackId].m_dataOffset);
  }
  __forceinline int getNumPoseLocal() const {
    if (trackExists(TRACK_POSE)) {
      return m_tracks->m_trackHeaders[TRACK_POSE].m_numData;
    }
    return 0;
  }
  __forceinline int getNumBoneWeights() const {
    if (trackExists(TRACK_POSE)) {
      return m_tracks->m_trackHeaders[TRACK_POSE].m_numData + 1;
    }
    return 0;
  }
  __forceinline hkQsTransformf *accessPoseLocal() {
    return accessTrackDataQsTransform(TRACK_POSE);
  }
  class Track {
  public:
    __forceinline Track(TrackHeader *header, hkFloat32 *data)
        : m_header(header), m_data(data) {}
    __forceinline hkQsTransformf *accessDataQsTransform() {
      return reinterpret_cast<hkQsTransformf *>(m_data);
    }
    __forceinline int getNumData() const { return m_header->m_numData; }

    TrackHeader *m_header;
    hkFloat32 *m_data;
  };
  __forceinline Track accessTrack(int trackId) {
    TrackHeader *header = &(m_tracks->m_trackHeaders[trackId]);
    hkFloat32 *data = reinterpret_cast<hkFloat32 *>(
        reinterpret_cast<char *>(m_tracks) +
        m_tracks->m_trackHeaders[trackId].m_dataOffset);
    return Track(header, data);
  }
  __forceinline hkFloat32 *accessBoneWeights() {
    Track trackInfo = accessTrack(TRACK_POSE);
    return reinterpret_cast<hkFloat32 *>(trackInfo.accessDataQsTransform() +
                                         trackInfo.getNumData());
  }
  __forceinline hkbGeneratorPartitionInfo &accessPartitionInfo() {
    return *reinterpret_cast<hkbGeneratorPartitionInfo *>(
        accessBoneWeights() + ((getNumBoneWeights() + 3) & ~3));
  }

  Tracks *m_tracks;
};

class hkbGeneratorOutputUtils {
public:
  static void __cdecl forceDensePose(hkbGeneratorOutput &inOut,
                                     const hkQsTransformf *referencePose);
  static bool __cdecl isBoneWithinRange(const hkbGeneratorOutput &output,
                                        const hkaSkeleton &skeleton,
                                        hkInt16 endBoneIndex,
                                        hkInt16 startBoneIndex);
};

class hkbTwistModifier {
public:
  enum SetAngleMethod { LINEAR, RAMPED };
  enum RotationAxisCoordinates {
    ROTATION_AXIS_IN_MODEL_COORDINATES = 0,
    ROTATION_AXIS_IN_PARENT_COORDINATES,
    ROTATION_AXIS_IN_LOCAL_COORDINATES,
  };

  char m_pad[0x60];
  hkVector4f m_axisOfRotation;          // 60
  hkReal m_twistAngle;                  // 70
  hkInt16 m_startBoneIndex;             // 74
  hkInt16 m_endBoneIndex;               // 76
  hkUint8 m_setAngleMethod;             // 78
  hkUint8 m_rotationAxisCoordinates;    // 79
  hkBool m_isAdditive;                  // 7a
  hkArray<hkInt16> m_boneChainIndices;  // 80
  hkArray<hkInt16> m_parentBoneIndices; // 90

protected:
  void getBonesForChain(hkInt16 &startBoneIndex, hkInt16 &endBoneIndex) const;

  friend class hkbTwistModifierUtils;
};

class hkbTwistModifierUtils {
public:
  static void __cdecl modifyInternal(hkbTwistModifier &mod,
                                     const hkaSkeleton *animationSkeleton,
                                     hkbGeneratorOutput &inOut);
};

// src: PC_PDB_2019 0x141fd4690
void __cdecl hkbTwistModifierUtils::modifyInternal(
    hkbTwistModifier &mod, const hkaSkeleton *animationSkeleton,
    hkbGeneratorOutput &inOut) {
  hkInt16 startBoneIndex;
  hkInt16 endBoneIndex;
  mod.getBonesForChain(startBoneIndex, endBoneIndex);

  if (inOut.getNumPoseLocal() != 0 && startBoneIndex >= 0 &&
      endBoneIndex >= 0 && mod.m_boneChainIndices.getSize() > 0 &&
      hkbGeneratorOutputUtils::isBoneWithinRange(
          inOut, *animationSkeleton, endBoneIndex, startBoneIndex) &&
      (mod.m_rotationAxisCoordinates !=
           hkbTwistModifier::ROTATION_AXIS_IN_MODEL_COORDINATES ||
       hkbGeneratorOutputUtils::isBoneWithinRange(inOut, *animationSkeleton,
                                                  startBoneIndex, 0))) {
    hkbGeneratorOutputUtils::forceDensePose(
        inOut, animationSkeleton->m_referencePose.begin());

    hkQsTransformf *poseLocal = inOut.accessPoseLocal();
    hkbGeneratorPartitionInfo &partitionInfo = inOut.accessPartitionInfo();

    hkQuaternionf parentRotation;
    parentRotation.setIdentity();
    hkUint8 coordinates = mod.m_rotationAxisCoordinates;
    if (coordinates == hkbTwistModifier::ROTATION_AXIS_IN_MODEL_COORDINATES) {
      const hkLong numParents = mod.m_parentBoneIndices.getSize();
      if (numParents > 0) {
        const hkInt16 *parentBone = mod.m_parentBoneIndices.begin();
        for (hkLong i = 0; i < numParents; i++) {
          const hkInt16 trackIndex =
              partitionInfo.getTrackIndexFromBoneIndex(*parentBone++);
          const hkQuaternionf& bone = poseLocal[trackIndex].m_rotation;
          const hkSimdFloat32 leftW = bone.getRealPart(), rightW = parentRotation.getRealPart();
          const hkVector4f left = bone.getImag(), right = parentRotation.getImag();
          hkVector4f axis;
          axis.setCross(left, right);
          axis.addMul(leftW, right);
          axis.addMul(rightW, left);
          const hkSimdFloat32 w = leftW * rightW - left.dot<3>(right);
          parentRotation.m_vec.setXYZ_W(axis, w);
        }
      }
    }

    const int numChain = mod.m_boneChainIndices.getSize();
    const hkReal invNum = 1.0f / (hkReal)numChain;
    hkReal angle = mod.m_twistAngle * 0.017453292f * invNum;
    if (mod.m_setAngleMethod == hkbTwistModifier::RAMPED) {
      angle *= invNum * 2.0f;
    }

    for (int i = 0; i < numChain; i++) {
      if (mod.m_setAngleMethod == hkbTwistModifier::RAMPED) {
        angle /= ((hkReal)i + 0.5f);
      }

      hkVector4f twistAxis = mod.m_axisOfRotation;
      if (coordinates == hkbTwistModifier::ROTATION_AXIS_IN_MODEL_COORDINATES) {
        hkQuaternionf localFromModel;
        localFromModel.setInverse(parentRotation);
        twistAxis.setRotatedDir(localFromModel, twistAxis);
      }
      twistAxis.normalize<3>();

      hkQuaternionf twistRotation;
      twistRotation.setAxisAngle(twistAxis, angle);

      const hkInt16 trackIndex =
          partitionInfo.getTrackIndexFromBoneIndex(mod.m_boneChainIndices[i]);
      hkQuaternionf rotation = poseLocal[trackIndex].m_rotation;
      if (mod.m_isAdditive) {
        switch (mod.m_rotationAxisCoordinates) {
        case hkbTwistModifier::ROTATION_AXIS_IN_LOCAL_COORDINATES: {
          const hkSimdFloat32 leftW = rotation.getRealPart(), rightW = twistRotation.getRealPart();
          const hkVector4f left = rotation.getImag(), right = twistRotation.getImag();
          hkVector4f axis;
          axis.setCross(left, right);
          axis.addMul(leftW, right);
          axis.addMul(rightW, left);
          const hkSimdFloat32 w = leftW * rightW - left.dot<3>(right);
          rotation.m_vec.setXYZ_W(axis, w);
          break;
        }
        case hkbTwistModifier::ROTATION_AXIS_IN_MODEL_COORDINATES:
        case hkbTwistModifier::ROTATION_AXIS_IN_PARENT_COORDINATES: {
          const hkSimdFloat32 leftW = twistRotation.getRealPart(), rightW = rotation.getRealPart();
          const hkVector4f left = twistRotation.getImag(), right = rotation.getImag();
          hkVector4f axis;
          axis.setCross(left, right);
          axis.addMul(leftW, right);
          axis.addMul(rightW, left);
          const hkSimdFloat32 w = leftW * rightW - left.dot<3>(right);
          rotation.m_vec.setXYZ_W(axis, w);
          break;
        }
        }
      } else {
        rotation = twistRotation;
      }
      poseLocal[trackIndex].m_rotation = rotation;

      coordinates = mod.m_rotationAxisCoordinates;
      if (coordinates == hkbTwistModifier::ROTATION_AXIS_IN_MODEL_COORDINATES) {
        const hkSimdFloat32 leftW = parentRotation.getRealPart(), rightW = rotation.getRealPart();
        const hkVector4f left = parentRotation.getImag(), right = rotation.getImag();
        hkVector4f axis;
        axis.setCross(left, right);
        axis.addMul(leftW, right);
        axis.addMul(rightW, left);
        const hkSimdFloat32 w = leftW * rightW - left.dot<3>(right);
        parentRotation.m_vec.setXYZ_W(axis, w);
      }
    }
  }
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
