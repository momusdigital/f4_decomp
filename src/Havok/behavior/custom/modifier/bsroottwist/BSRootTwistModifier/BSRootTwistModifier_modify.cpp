#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkbContext.h"

class hkbNode {
public:
  virtual ~hkbNode();
  char m_nodeState[0x48];
};
class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  char pad[7];
};
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    hkInt16 m_capacity;
    hkInt16 m_numData;
    hkInt16 m_dataOffset;
    hkInt16 m_elementSizeBytes;
    float m_onFraction;
    hkInt8 m_flags;
    hkInt8 m_type;
    __forceinline int getNumData() const { return m_numData; }
  };
  struct Tracks {
    hkInt32 m_numBytes;
    hkInt32 m_numTracks;
    hkInt8 m_unused[8];
    TrackHeader m_trackHeaders[1];
  };
  Tracks *m_tracks;
  enum StandardTracks { TRACK_WORLD_FROM_MODEL, TRACK_EXTRACTED_MOTION, TRACK_POSE };
  __forceinline bool trackExists(int trackId) const { return m_tracks->m_numTracks > trackId; }
  __forceinline int getNumPoseLocal() const {
    if (trackExists(TRACK_POSE)) {
      return m_tracks->m_trackHeaders[TRACK_POSE].m_numData;
    }
    return 0;
  }
  __forceinline hkQsTransformf *getTrackData(int trackId) const {
    return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) +
                                              m_tracks->m_trackHeaders[trackId].m_dataOffset);
  }
};
class hkbCharacter {
public:
  char m_characterData[0x30];
  hkbGeneratorOutput *m_generatorOutput;
};
class BSRootTwistModifier : public hkbModifier {
public:
  float m_rootTwistAngle;
  hkEnum<int, hkInt8> m_twistType;
  hkQsTransformf m_calculatedRotation;
  virtual void modify(const hkbContext &arContext, hkbGeneratorOutput &arInOut);
};

// src: PC_PDB_2019 0x141f75580
void BSRootTwistModifier::modify(const hkbContext &arContext, hkbGeneratorOutput &arInOut) {
  hkQsTransformf &motion = *arInOut.getTrackData(0);
  hkQsTransformf frameMotionDelta;
  frameMotionDelta.setMulInverseMul(*arContext.m_character->m_generatorOutput->getTrackData(0), motion);
  hkQsTransformf rotatedMotionDelta = frameMotionDelta;
  rotatedMotionDelta.m_translation.setTransformedPos(m_calculatedRotation, frameMotionDelta.m_translation);
  motion.setMul(*arContext.m_character->m_generatorOutput->getTrackData(0), rotatedMotionDelta);
  if (arInOut.trackExists(hkbGeneratorOutput::TRACK_POSE) && !(arInOut.m_tracks->m_trackHeaders[hkbGeneratorOutput::TRACK_POSE].m_flags & 0x10) && arInOut.getNumPoseLocal() > 0) {
    hkQsTransformf *pose = arInOut.getTrackData(hkbGeneratorOutput::TRACK_POSE);
    pose[0].setMul(pose[0], m_calculatedRotation);
  }
}
