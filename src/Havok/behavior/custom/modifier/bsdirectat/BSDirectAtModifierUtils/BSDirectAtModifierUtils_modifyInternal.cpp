#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkbGeneratorOutput.h"

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
  hkArray<float> m_referenceFloats;
  hkArray<hkStringPtr> m_floatSlots;
};

class hkaPose {
public:
  const hkaSkeleton *m_skeleton;
  hkArray<hkQsTransformf> m_localPose, m_modelPose;
  hkArray<unsigned> m_boneFlags;
  hkBool m_modelInSync, m_localInSync;
  hkArray<float> m_floatSlotValues;

  __forceinline hkaPose(const hkaSkeleton *skel, char *storage)
      : m_skeleton(skel), m_localPose(reinterpret_cast<hkQsTransformf *>(storage),
                                      skel->m_bones.getSize(), skel->m_bones.getSize()),
        m_modelPose(reinterpret_cast<hkQsTransformf *>(storage) + skel->m_bones.getSize(),
                    skel->m_bones.getSize(), skel->m_bones.getSize()),
        m_boneFlags(reinterpret_cast<unsigned *>(m_modelPose.begin() + skel->m_bones.getSize()),
                    skel->m_bones.getSize(), skel->m_bones.getSize()),
        m_modelInSync(false), m_localInSync(false),
        m_floatSlotValues(reinterpret_cast<float *>(m_boneFlags.begin() + skel->m_bones.getSize()),
                          skel->m_floatSlots.getSize(), (skel->m_floatSlots.getSize() + 3) & ~3) {}
  ~hkaPose();
};

// The returned array supplies the writable destination for local-space transforms.
extern hkArray<hkQsTransformf> &hkaPose_accessUnsyncedPoseLocalSpace(hkaPose *self);
class hkbGeneratorPartitionInfo;

struct hkbGeneratorOutput::Tracks {
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    unsigned char m_flags, m_type;
  };
  int m_numBytes, m_numTracks;
  char m_masterAlignment[8];
  TrackHeader m_trackHeaders[1];
  enum { WORLD_FROM_MODEL, EXTRACTED_MOTION, POSE };
  const hkQsTransformf *transforms(int track) const {
    return reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<const char *>(this) +
                                                    m_trackHeaders[track].m_dataOffset);
  }
  bool hasPose() const { return m_numTracks > POSE && !(m_trackHeaders[POSE].m_flags & 16); }
  int numPoseLocal() const { return hasPose() ? m_trackHeaders[POSE].m_numData : 0; }

  __forceinline const float *getBoneWeights() const {
    const hkQsTransformf *base = transforms(POSE);
    const float *words = reinterpret_cast<const float *>(base);
    return words + 12 * hkLong(m_trackHeaders[POSE].m_numData);
  }
  __forceinline int getNumBoneWeights() const {
    if (hasPose())
      return m_trackHeaders[POSE].m_numData + 1;
    return 0;
  }
  __forceinline const hkbGeneratorPartitionInfo &partition() const {
    return *reinterpret_cast<const hkbGeneratorPartitionInfo *>(
        getBoneWeights() + (hkLong(getNumBoneWeights() + 3) & ~hkLong(3)));
  }
};

class BSDirectAtModifier {
public:
  char m_modifierState[88];
  hkBool m_directAtOn;
  char m_target, m_context;
  short m_sourceBoneIndex;
  hkBool m_offsetsCharacterRelative;
  short m_startBoneIndex, m_endBoneIndex;
  char m_limitsAndGains[96];
  float m_headingOffset, m_pitchOffset;
  hkBool m_buseSourceBonePoseCapture;
  float m_sourceBonePoseGain;
  hkQsTransformf m_sourceBonePoseCapture, m_sourceBonePose;
  hkVector4f m_sourceBoneDirWS;
  hkBool m_snapToTarget;
  float m_timeStep;
  hkBool m_directAtTarget;
  hkVector4f m_targetLocation;
  hkQsTransformf m_worldTransform;
  hkArray<short> m_boneChainIndices;
};
class BSDirectAtModifierUtils {
public:
  static void modifyInternal(BSDirectAtModifier &, const hkaSkeleton *, const hkQsTransformf &,
                             const hkVector4f &, hkbGeneratorOutput &);
};
extern const hkVector4f CharacterFwd;
extern void BSCustomUtils_GetVectorRotation(class hkQuaternionf const &arQuat, class hkVector4f const &arInVector,
                          class hkVector4f &arOutVector);
extern void hkbLodUtils_initPoseFromPartialPoseLocal(class hkbGeneratorOutput const &outputIn, class hkaSkeleton const *skeleton,
                          class hkbGeneratorPartitionInfo const &partitionInfo,
                          class hkQsTransformf *poseLocalOut, int numPoseLocalOut);
extern void GetSourceBonePose(class BSDirectAtModifier &arMod, class hkaSkeleton const &arSkeleton,
                          class hkaPose const &arPose, float aTimeStep);
extern void GetSourceBoneTargetOffsets(class BSDirectAtModifier const &arMod, class hkBool aDirectAt,
                          class hkVector4f const &arTargetLocation,
                          class hkVector4f const &arSourceLocation, class hkVector4f const &arSourceDir,
                          float &arYawOffset, float &arPitchOffset);
extern hkBool HasHeadingLimits(const BSDirectAtModifier &arMod);
namespace BSCustomUtils {
void Wrap(float &arVal, float aMinC, float aMaxC);
}

// External linkage retains the standalone definition of the unit-local function.
// @f4-second-body 0x142007e20
hkBool WrapForNoYawLimit(BSDirectAtModifier &arMod, float &aYawTargetOffset) {
  const float pi = 3.14159265358979323846f;
  hkBool adjusted = false;
  if (!HasHeadingLimits(arMod) &&
      (hkMath::fabs(aYawTargetOffset) > pi / 2 || hkMath::fabs(arMod.m_headingOffset) > pi / 2)) {
    float wrappedHeading = aYawTargetOffset;
    float wrappedOffset = arMod.m_headingOffset;
    BSCustomUtils::Wrap(wrappedHeading, 0.0f, 2 * pi);
    BSCustomUtils::Wrap(wrappedOffset, 0.0f, 2 * pi);
    if (hkMath::fabs(wrappedHeading - wrappedOffset) < pi) {
      aYawTargetOffset = wrappedHeading;
      adjusted = true;
      arMod.m_headingOffset = wrappedOffset;
    }
  }
  return adjusted;
}

extern void ApplySourceWSCounterAct(class BSDirectAtModifier &arMod, class hkBool aDirectAt,
                          class hkVector4f const &arSourceDirWS, float aYawTargetOffset,
                          float aPitchTargetOffset);
extern void UpdateGains(class BSDirectAtModifier &arMod, class hkBool aDirectAt, float aTimeStep);
extern void UpdateAngles(class BSDirectAtModifier &arMod, float aYawTargetOffset,
                          float aPitchTargetOffset);
extern void ApplyHeuristics(class BSDirectAtModifier &arMod, class hkBool aDirectAt,
                          float aYawTargetOffset, float aPitchTargetOffset);
extern void ApplyTwistToPose(class hkaSkeleton const &arSkeleton, const hkArray<short> &arBoneChainIndices,
                          int aStartBoneIndex, class hkVector4f const &arUp, float aYaw, float aPitch,
                          class hkbGeneratorOutput &arInOut, class hkaPose &arPose);
extern void UnwrapForNoYawLimit(class BSDirectAtModifier &arMod, class hkBool aWasWrapped);
extern void SetOutputVariables(class hkVector4f const &arCharacterDir, class hkVector4f const &arSourceDir,
                          class BSDirectAtModifier &arMod);
extern void DrawDebugVisuals(class BSDirectAtModifier const &arMod,
                          class hkQsTransformf const &arSourceBonePose);
extern void PostModify(class BSDirectAtModifier &arMod, class hkVector4f const &aSourceDirWS);

// src: PC_PDB_2019 0x1420073c0
void BSDirectAtModifierUtils::modifyInternal(BSDirectAtModifier &arMod, const hkaSkeleton *apSkeleton,
                                             const hkQsTransformf &, const hkVector4f &arWorldUpWS,
                                             hkbGeneratorOutput &arInOut) {
  const int numPoseLocal = arInOut.m_tracks->numPoseLocal();
  if (!apSkeleton || arMod.m_startBoneIndex < 0 || arMod.m_endBoneIndex < 0 ||
      arMod.m_startBoneIndex >= numPoseLocal || arMod.m_endBoneIndex >= numPoseLocal)
    return;
  hkBool directAt = arMod.m_directAtOn && arMod.m_directAtTarget;
  hkVector4f characterDirCS;
  BSCustomUtils_GetVectorRotation(arInOut.m_tracks->transforms(0)->m_rotation, CharacterFwd, characterDirCS);
  const hkaSkeleton &skeleton = *apSkeleton;
  int bones = (skeleton.m_bones.getSize() + 3) & ~3;
  int slots = (skeleton.m_floatSlots.getSize() + 3) & ~3;
  int bytes = ((bones * 25 + slots) * 4 + 15) & ~15;
  char *storage = hkAllocateStack<char>(bytes);
  {
    hkaPose pose(&skeleton, storage);
    hkbLodUtils_initPoseFromPartialPoseLocal(arInOut, apSkeleton, arInOut.m_tracks->partition(), hkaPose_accessUnsyncedPoseLocalSpace(&pose).begin(),
                  apSkeleton->m_bones.getSize());
    GetSourceBonePose(arMod, *apSkeleton, pose, arMod.m_timeStep);
    hkQsTransformf sourceBonePoseCS;
    const hkQsTransformf &world = *arInOut.m_tracks->transforms(0);
    const hkQsTransformf &local = arMod.m_sourceBonePose;
    hkVector4f translated;
    translated._setRotatedDir(world.m_rotation, local.m_translation);
    sourceBonePoseCS.m_translation.setAdd(world.m_translation, translated);
    sourceBonePoseCS.m_rotation.setMul(world.m_rotation, local.m_rotation);
    sourceBonePoseCS.m_scale.setMul(local.m_scale, world.m_scale);
    hkVector4f sourceDirCS, sourceDirWS;
    BSCustomUtils_GetVectorRotation(sourceBonePoseCS.m_rotation, CharacterFwd, sourceDirCS);
    BSCustomUtils_GetVectorRotation(arMod.m_worldTransform.m_rotation, sourceDirCS, sourceDirWS);
    float targetHeadingOffset = 0, targetPitchOffset = 0;
    GetSourceBoneTargetOffsets(arMod, directAt, arMod.m_targetLocation, sourceBonePoseCS.m_translation, sourceDirCS,
                  targetHeadingOffset, targetPitchOffset);
    hkBool wrappedForNoYawLimit = WrapForNoYawLimit(arMod, targetHeadingOffset);
    const float pitchTarget = targetPitchOffset, yawTarget = targetHeadingOffset;
    ApplySourceWSCounterAct(arMod, directAt, sourceDirWS, yawTarget, pitchTarget);
    UpdateGains(arMod, directAt, arMod.m_timeStep);
    UpdateAngles(arMod, yawTarget, pitchTarget);
    ApplyHeuristics(arMod, directAt, yawTarget, pitchTarget);
    ApplyTwistToPose(*apSkeleton, arMod.m_boneChainIndices, arMod.m_startBoneIndex, arWorldUpWS,
                  arMod.m_headingOffset, arMod.m_pitchOffset, arInOut, pose);
    UnwrapForNoYawLimit(arMod, wrappedForNoYawLimit);
    SetOutputVariables(characterDirCS, sourceDirCS, arMod);
    DrawDebugVisuals(arMod, sourceBonePoseCS);
    PostModify(arMod, sourceDirWS);
  }
  hkDeallocateStack(storage, bytes);
}
