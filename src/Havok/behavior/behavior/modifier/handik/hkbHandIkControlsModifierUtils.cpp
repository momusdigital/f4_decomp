// Functions of Havok/behavior/behavior/modifier/handik/hkbHandIkControlsModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbHandle.h"

// @f4 0x141fcc030  Havok/behavior/behavior/modifier/handik/hkbHandIkControlsModifierUtils.cpp:15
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
  unsigned int validBit(int id) const {
    return ~((unsigned int)(int)m_tracks->m_trackHeaders[id].m_flags >> 4);
  }
  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && (validBit(id) & 1);
  }
  float *accessData(int id) {
    return reinterpret_cast<float *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[id].m_dataOffset);
  }
};

struct hkbHandIkControlData {
  hkVector4f m_targetPosition;
  hkVector4f m_targetRotation;
  hkVector4f m_targetNormal;
  hkbHandle* m_targetHandle;
  float m_transformOnFraction;
  float m_normalOnFraction;
  float m_fadeInDuration;
  float m_fadeOutDuration;
  float m_extrapolationTimeStep;
  float m_handleChangeSpeed;
  signed char m_handleChangeMode;
  hkBool m_fixUp;
};

class hkbHandIkControlsModifier {
public:
  char base[0x58];
  struct Hand {
    hkbHandIkControlData m_controlData;
    int m_handIndex;
    hkBool m_enable;
  };
  hkArray<Hand> m_hands;
};

class hkbHandIkControlsModifierUtils {
public:
  static void modifyInternal(hkbHandIkControlsModifier &mod, hkbGeneratorOutput &inOut);
};

// src: PC_PDB_2019 0x141fcc030
void hkbHandIkControlsModifierUtils::modifyInternal(hkbHandIkControlsModifier &mod, hkbGeneratorOutput &inOut)
{
  const hkArray<hkbHandIkControlsModifier::Hand> &hands = mod.m_hands;
  const int numHands = mod.m_hands.getSize();
  for (int i = 0; i < numHands; ++i) {
    hkbHandIkControlsModifier::Hand &hand = mod.m_hands[i];
    const int trackId = hand.m_handIndex + 8;
    if (hand.m_enable && inOut.hasTrack(trackId)) {
      hkbHandIkControlData *data = reinterpret_cast<hkbHandIkControlData *>(inOut.accessData(trackId));
      *data = hand.m_controlData;
      if (hands[i].m_controlData.m_transformOnFraction == 0.0f) {
        data->m_targetPosition.setZero();
      } else {
        data->m_targetPosition(3) = 1.0f;
      }
      inOut.m_tracks->m_trackHeaders[trackId].m_onFraction = 1.0f;
    }
  }
}
