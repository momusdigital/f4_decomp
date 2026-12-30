// Adapted from nm_02b5a1cfa76e4563aede, checked against Mathisto PC_PDB_2019.
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "havok_base.h"

class hkbCharacterData {
public:
  char m_pad[0x40];
  hkVector4f m_modelUpMS;
};

class hkbCharacterSetup {
public:
  char m_pad[0x40];
  hkbCharacterData *m_data;
};

class hkbCharacter {
public:
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
};

struct hkbGeneratorOutput::Tracks {
  struct MasterHeader {
    int m_numBytes, m_numTracks;
    char m_unused[8];
  } m_masterHeader;
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  } m_trackHeaders[1];
};

static __forceinline hkQsTransformf& worldFromModel(hkbGeneratorOutput& output) {
  hkbGeneratorOutput::Tracks* tracks = output.m_tracks;
  return *reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(tracks) + tracks->m_trackHeaders[0].m_dataOffset);
}

class hkaSkeleton;
class hkaPose {
public:
  enum BoneFlag { LOCAL_DIRTY = 1, MODEL_DIRTY = 2 };
  const hkaSkeleton *m_skeleton;
  mutable hkArray<hkQsTransformf> m_localPose, m_modelPose;
  mutable hkArray<unsigned> m_boneFlags;
  const hkQsTransformf &getBoneModelSpace(int bone) const {
    return !(m_boneFlags[bone] & MODEL_DIRTY) ? m_modelPose[bone] : calculateBoneModelSpace(bone);
  }
  hkQsTransformf &accessBoneLocalSpace(int boneIdx);

private:
  const hkQsTransformf &calculateBoneModelSpace(int bone) const;
};

class hkbFootIkModifier {
public:
  struct Leg {
    char m_pad[0x7c];
    hkInt16 m_hipIndex;
    char m_pad2[0x12];
  };

private:
  void adjustHipOrientation(const hkbContext &context, hkbGeneratorOutput &inOut, hkaPose &pose,
                            const hkVector4f &upVector, float hipOrientationGain);
  char m_pad[0x88];
  hkArray<Leg> m_legs;
  char m_remaining[72];
};

static_assert(sizeof(hkbGeneratorOutput::Tracks) == 32, "Track layout");
static_assert(sizeof(hkbFootIkModifier::Leg) == 144, "Leg stride");
static_assert(sizeof(hkbFootIkModifier) == 224, "Modifier size");

// src: PC_PDB_2019 0x141eda680
void hkbFootIkModifier::adjustHipOrientation(const hkbContext &context, hkbGeneratorOutput &inOut, hkaPose &pose,
                                             const hkVector4f &upVector, float hipOrientationGain)
{
  if (hipOrientationGain > 0.0f) {
    hkVector4f currentUp;
    currentUp.setRotatedDir(worldFromModel(inOut).m_rotation, context.m_character->m_setup->m_data->m_modelUpMS);
    currentUp.normalize<3>();

    hkSimdFloat32 eps(0.001f);
    if (!currentUp.allEqual<3>(upVector, eps)) {
      hkQuaternionf rotation;
      hkQuaternionUtil::_computeShortestRotation(currentUp, upVector, rotation);

      for (int i = 0; i < m_legs.getSize(); ++i) {
        const int& hipIndex = m_legs[i].m_hipIndex;
        hkQuaternionf worldFromBone;
        const hkQuaternionf &hipModelRot = pose.getBoneModelSpace(hipIndex).m_rotation;
        const hkQuaternionf &wfmRot = worldFromModel(inOut).m_rotation;
        worldFromBone.setMul(wfmRot, hipModelRot);
        if (rotation.hasValidAxis()) {
          hkVector4f rotationAxisInWS;
          rotation.getAxis(rotationAxisInWS);
          hkVector4f rotationAxisInLS;
          rotationAxisInLS.setRotatedInverseDir(worldFromBone, rotationAxisInWS);
          hkQuaternionf rotationInLS;
          rotationInLS.setAxisAngle(rotationAxisInLS, hipOrientationGain * rotation.getAngleSr().getReal());
          hkQsTransformf &local = pose.accessBoneLocalSpace(hipIndex);
          local.m_rotation.mul(rotationInLS);
        }
      }
    }
  }
}


