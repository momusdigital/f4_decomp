// Functions of Havok/behavior/behavior/driver/footik/hkbFootIkDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbFootIkGains.h"

// @f4 0x141726950  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:685
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbFootIkDriver_adjustHipOrientation {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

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

struct hkbFootIkDriverInfo : public hkReferencedObject {
  struct Leg {
    char m_pad[0x3c];
    hkInt16 m_hipIndex;
    char m_pad2[0x50 - 0x3e];
  };
  hkArray<Leg> m_legs;
};

struct hkbCharacterData {
  char m_pad[0x40];
  hkVector4f m_modelUpMS;
  char m_pad2[0x98 - 0x50];
  hkbFootIkDriverInfo *m_footIkDriverInfo;
};

class hkbCharacterSetup {
public:
  char m_pad[0x40];
  hkbCharacterData *m_data;
};

struct hkbCharacter {
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbContext {
public:
  hkbCharacter *m_character;
};


class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  hkQsTransformf &getWorldFromModel() {
    return *reinterpret_cast<hkQsTransformf *>((&m_tracks->m_trackHeaders[0].m_dataOffset)[0] + reinterpret_cast<char *>(m_tracks));
  }
};

class hkbFootIkDriver {
private:
  void adjustHipOrientation(const hkbContext &context, hkbGeneratorOutput &inOut, hkaPose &pose,
                            const hkVector4f &upVector, hkbFootIkGains &gains);
};

// src: PC_PDB_2019 0x141726950
void hkbFootIkDriver::adjustHipOrientation(const hkbContext &context, hkbGeneratorOutput &inOut, hkaPose &pose,
                                           const hkVector4f &upVector, hkbFootIkGains &gains) {
  hkbFootIkDriverInfo *info = context.m_character->m_setup->m_data->m_footIkDriverInfo;
  int numLegs = info->m_legs.getSize();
  if (gains.m_hipOrientationGain > 0.0f) {
    hkVector4f epsilon;
    epsilon.setAll(1e-3f);
    hkVector4f currentUp;
    currentUp.setRotatedDir(inOut.getWorldFromModel().m_rotation, context.m_character->m_setup->m_data->m_modelUpMS);
    currentUp.normalize<3>();
    hkVector4f diff;
    diff.setSub(currentUp, upVector);
    diff.setAbs(diff);

    if (!diff.lessEqual(epsilon).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
      hkQuaternionf rotation;
      hkQuaternionUtilImpl<float>::_computeShortestRotation(currentUp, upVector, rotation);
      for (int i = 0; i < numLegs; i++) {
        int hip = info->m_legs[i].m_hipIndex;
        const hkQsTransformf &hipModel = pose.getBoneModelSpace(hip);
        const hkQsTransformf &worldFromModel = inOut.getWorldFromModel();
        hkQuaternionf worldFromBone;
        worldFromBone.setMul(worldFromModel.m_rotation, hipModel.m_rotation);
        if (rotation.hasValidAxis()) {
          hkVector4f rotationAxisInWS;
          rotation.getAxis(rotationAxisInWS);
          hkVector4f rotationAxisInLS;
          rotationAxisInLS.setRotatedInverseDir(worldFromBone, rotationAxisInWS);
          hkQuaternionf rotationInLS;
          rotationInLS.setAxisAngle(rotationAxisInLS, rotation.getAngleSr().getReal() * gains.m_hipOrientationGain);
          hkQsTransformf &local = pose.accessBoneLocalSpace(hip);
          local.m_rotation.setMul(local.m_rotation, rotationInLS);
        }
      }
    }
  }
}
}   // namespace ns_hkbFootIkDriver_adjustHipOrientation
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141726ea0  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:729
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbFootIkDriver_alignWorldFromModelUpWithGroundNormal {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf


class hkbContext;
class hkbFootIkDriver;

struct hkbFootIkDriverInfo {
  char m_pad[0x42];
  hkBool m_useNarrowQuadrupedNormal;
};

struct hkbCharacterData {
  char m_pad[0x40];
  hkVector4f m_modelUpMS;
};

class hkbCharacterSetup {
public:
  char m_pad[0x40];
  hkbCharacterData *m_data;
};

struct hkbCharacter {
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbContext {
public:
  hkbCharacter *m_character;
};

struct hkbFootIkGains {
  float m_pad[8];
  float m_alignWorldFromModelGain;
};

class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  enum StandardTracks { TRACK_WORLD_FROM_MODEL = 0 };
  __forceinline const hkQsTransformf *getTrackDataQsTransform(int trackId) const {
    const hkQsTransformf *p = reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
    return p;
  }
  __forceinline hkQsTransformf *accessTrackDataQsTransform(int trackId) {
    hkQsTransformf *p = reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
    return p;
  }
  __forceinline const hkQsTransformf &getWorldFromModel() const { return *(getTrackDataQsTransform(TRACK_WORLD_FROM_MODEL)); }
  __forceinline hkQsTransformf &accessWorldFromModel() { return *(accessTrackDataQsTransform(TRACK_WORLD_FROM_MODEL)); }
};

extern void hkbFootIkDriver_computeGroundNormal(hkbFootIkDriver *self, const hkbContext &context, const hkQsTransformf &worldFromModel,
                          const hkVector4f &raycastUp, hkVector4f &groundNormal) throw();

class hkbFootIkDriver {
public:
  void alignWorldFromModelUpWithGroundNormal(const hkbContext &context, const hkVector4f &raycastUp,
                                             hkbGeneratorOutput &inOut, hkbFootIkGains &gains);
  __forceinline void computeGroundNormal(const hkbContext &context, const hkQsTransformf &worldFromModel,
                                         const hkVector4f &raycastUp, hkVector4f &groundNormal) throw() {
    hkbFootIkDriver_computeGroundNormal(this, context, worldFromModel, raycastUp, groundNormal);
  }

  char m_pad[0x30];
  hkQuaternionf m_alignRotation;
};

// src: PC_PDB_2019 0x141726ea0
void hkbFootIkDriver::alignWorldFromModelUpWithGroundNormal(const hkbContext &context, const hkVector4f &raycastUp,
                                                            hkbGeneratorOutput &inOut, hkbFootIkGains &gains) {
  if (gains.m_alignWorldFromModelGain > 0.0f) {
    const hkQsTransformf &worldFromModel = inOut.getWorldFromModel();
    hkVector4f desiredUp = hkVector4f::getZero();
    computeGroundNormal(context, worldFromModel, raycastUp, desiredUp);
    hkVector4f currentUp;
    currentUp.setRotatedDir(worldFromModel.m_rotation, context.m_character->m_setup->m_data->m_modelUpMS);
    currentUp.normalize<3>();
    hkVector4f diff;
    diff.setSub(desiredUp, currentUp);
    diff.setAbs(diff);
    hkVector4f epsilon;
    epsilon.setAll(1e-3f);
    if (!diff.lessEqual(epsilon).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
      hkQuaternionf rotation;
      hkQuaternionUtilImpl<float>::_computeShortestRotation(currentUp, desiredUp, rotation);
      if (rotation.getAngleSr().getReal() > 0.0f) {
        hkVector4f rotationAxisInWS;
        rotation.getAxis(rotationAxisInWS);
        m_alignRotation.setAxisAngle(rotationAxisInWS, rotation.getAngleSr().getReal() * gains.m_alignWorldFromModelGain);
        {
          inOut.accessWorldFromModel().m_rotation.setMul(m_alignRotation, inOut.getWorldFromModel().m_rotation);
        }
      }
    }
  }
}
}   // namespace ns_hkbFootIkDriver_alignWorldFromModelUpWithGroundNormal
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1417289f0  Havok/behavior/behavior/driver/footik/hkbFootIkDriver.cpp:1222
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf

class hkbFootIkDriver
{
    bool computePlaneForward(const hkVector4f points[], int numPoints, const hkVector4f& forward,
                             const hkVector4f& up, hkVector4f& planeForward);
};

// src: 1.10.163 symbol map
bool hkbFootIkDriver::computePlaneForward(const hkVector4f points[], int numPoints,
                                          const hkVector4f& forward, const hkVector4f& up,
                                          hkVector4f& planeForward)
{
    // Fit the up coordinate to the forward coordinate by least squares.
    const float count = static_cast<float>(numPoints);
    float xy = 0.0f;
    float y = 0.0f;
    float xx = 0.0f;
    float x = 0.0f;
    float xTranspose = 0.0f;
    for (ptrdiff_t i = 0; i < numPoints; ++i) {
        const float xCoord = points[i].dot<3>(forward).getReal();
        const float yCoord = points[i].dot<3>(up).getReal();
        x += xCoord;
        xy += yCoord * xCoord;
        y += yCoord;
        xx += xCoord * xCoord;
        xTranspose += xCoord;
    }

    const float diagonal = static_cast<float>(numPoints) * xx;
    const float offDiagonal = xTranspose * x;
    const float determinant = diagonal - offDiagonal;
    if (determinant == 0.0f) {
        return false;
    }

    const float invDet = 1.0f / determinant;
    const float inv11 = invDet * xx;
    const float inv10 = -(invDet * xTranspose);
    const float inv01 = -(invDet * x);
    const float inv00 = invDet * count;
    const float intercept = inv10 * xy + inv11 * y;
    const float slope = inv01 * y + inv00 * xy;

    hkVector4f pointAtZero;
    pointAtZero.setMul(up, hkSimdFloat32::convert(_mm_set1_ps(intercept)));
    const float heightAtOne = slope + intercept;
    hkVector4f pointAtOne;
    pointAtOne.setAddMul(forward, up, hkSimdFloat32::convert(_mm_set1_ps(heightAtOne)));
    planeForward.setSub(pointAtOne, pointAtZero);
    planeForward.normalize<3>();
    if (planeForward.dot<3>(forward).getReal() < 0.0f) {
        planeForward.mul(hkSimdFloat32::convert(_mm_set1_ps(-1.0f)));
    }
    return true;
}
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
