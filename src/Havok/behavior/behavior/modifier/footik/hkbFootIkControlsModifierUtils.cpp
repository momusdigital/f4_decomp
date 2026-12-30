// Functions of Havok/behavior/behavior/modifier/footik/hkbFootIkControlsModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbEventProperty.h"

// @f4 0x141fcbca0  Havok/behavior/behavior/modifier/footik/hkbFootIkControlsModifierUtils.cpp:19
namespace ns_hkbFootIkControlsModifierUtils_modifyInternal {
class hkbFootIkDriver { public: struct InternalLegData; };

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
  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  float *accessData(int id) {
    return reinterpret_cast<float *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[id].m_dataOffset);
  }
};

class hkbFootIkControlsModifier {
public:
  struct Leg {
    char pad[0x26];
    char m_isPlantedMS;
    char pad2[9];
  };
  char base[0x60];
  struct ControlData {
    float gains[12];
    float legFlags[8];
  } m_controlData;
  hkArray<Leg> m_legs;
};

class hkbFootIkControlsModifierUtils {
public:
  static void modifyInternal(hkbFootIkControlsModifier &mod, hkbGeneratorOutput &inOut, const hkbFootIkDriver::InternalLegData *legData, int numLegData);
  static void setLegOutputProperties(hkbFootIkControlsModifier &mod, const hkbFootIkDriver::InternalLegData *legData, int numLegData);
};

extern void hkbFootIkControlsModifierUtils_setLegOutputProperties(class hkbFootIkControlsModifier &mod, void *internalLegData, int numInternalLegData);

// src: PC_PDB_2019 0x141fcbca0
void hkbFootIkControlsModifierUtils::modifyInternal(hkbFootIkControlsModifier &mod, hkbGeneratorOutput &inOut, const hkbFootIkDriver::InternalLegData *internalLegData, int numInternalLegData)
{
  hkbGeneratorOutput::Tracks *tracks = inOut.m_tracks;
  if (tracks->m_numTracks > 20 && !(tracks->m_trackHeaders[20].m_flags & 16)) {
    float *data = reinterpret_cast<float *>(reinterpret_cast<char *>(tracks) + tracks->m_trackHeaders[20].m_dataOffset);
    if (tracks->m_trackHeaders[20].m_numData > 0) {
      for (int i = mod.m_legs.getSize(); i < numInternalLegData; ++i) {
        mod.m_controlData.legFlags[i] = 1.0f;
      }
      for (int i = 0; i < mod.m_legs.getSize() && i < 8; ++i) {
        bool planted = mod.m_legs[i].m_isPlantedMS != 0;
        mod.m_controlData.legFlags[i] = (float)planted;
      }
      hkString::memCpy4(data, &mod.m_controlData, 20);
      tracks->m_trackHeaders[20].m_onFraction = 1.0f;
    }
    hkbFootIkControlsModifierUtils_setLegOutputProperties(mod, (void *)internalLegData, numInternalLegData);
  }
}
}   // namespace ns_hkbFootIkControlsModifierUtils_modifyInternal

// @f4 0x141fcbdb0  Havok/behavior/behavior/modifier/footik/hkbFootIkControlsModifierUtils.cpp:55
namespace ns_hkbFootIkControlsModifierUtils_setLegOutputProperties {


struct hkaFootPlacementIkSolver;

struct hkbFootIkDriver
{
    struct InternalLegData
    {
        hkVector4f m_groundPosition;
        hkVector4f m_groundNormal;
        hkaFootPlacementIkSolver* m_footIkSolver;
        float m_verticalError;
        hkBool m_hitSomething;
        hkBool m_isPlantedMS;
    };
};

struct hkbFootIkControlsModifier
{
    struct Leg
    {
        hkVector4f m_groundPosition;
        hkbEventProperty m_ungroundedEvent;
        float m_verticalError;
        hkBool m_hitSomething;
        hkBool m_isPlantedMS;
    };

    char pad00[0xb0];
    Leg* m_legsData;            // 0xb0
    int m_legsSize;             // 0xb8
    int m_legsCapacity;         // 0xbc
};

struct hkbFootIkControlsModifierUtils
{
    // src: PC_PDB_2019 0x141fcbdb0
    static void setLegOutputProperties(hkbFootIkControlsModifier& mod, const hkbFootIkDriver::InternalLegData* internalLegData, int numInternalLegData);
};

void hkbFootIkControlsModifierUtils::setLegOutputProperties(hkbFootIkControlsModifier& mod, const hkbFootIkDriver::InternalLegData* internalLegData, int numInternalLegData)
{
    const int numLegs = mod.m_legsSize;
    for (int i = 0; i < numLegs; i++)
    {
        hkbFootIkControlsModifier::Leg& leg = mod.m_legsData[i];
        if (i < numInternalLegData)
        {
            leg.m_groundPosition = internalLegData[i].m_groundPosition;
            leg.m_verticalError = internalLegData[i].m_verticalError;
            leg.m_hitSomething = internalLegData[i].m_hitSomething;
            leg.m_isPlantedMS = internalLegData[i].m_isPlantedMS;
        }
        else
        {
            leg.m_verticalError = 0.0f;
            leg.m_groundPosition.setZero();
            leg.m_hitSomething = false;
            leg.m_isPlantedMS = false;
        }
    }
}
}   // namespace ns_hkbFootIkControlsModifierUtils_setLegOutputProperties
