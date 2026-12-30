// Functions of Havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbHoldFromBlendingTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <intrin.h>
#include "shared/hkbGeneratorPartitionInfo.h"

// @f4 0x141f51400  Havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbHoldFromBlendingTransitionEffect.cpp:42
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2
extern void hkString_memCpy(void *dst, const void *src, int bytes);
extern void hkbLodUtils_fillWeights(int numWeightsBones, float *weightsInOut);
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    unsigned char m_flags, m_type;
  };
  struct Tracks {
    int m_sizeBytes, m_numTracks;
    int reserved[2];
    TrackHeader m_trackHeaders[1];
  };
  struct OutputSetup {
    int m_numBones, m_numRagdollBones, m_numAttributes, m_numHands,
        m_numFloatSlots, m_numTracks;
    struct {
      hkArray<unsigned> words;
      int numBits;
    } m_enabledTracks;
    OutputSetup()
        : m_numBones(0), m_numRagdollBones(0), m_numAttributes(0),
          m_numHands(0), m_numFloatSlots(0), m_numTracks(21) {
      m_enabledTracks.numBits = 0;
    }
  };
  Tracks *m_tracks;
  bool m_deleteTracks;
  hkbGeneratorOutput(const OutputSetup &);
  ~hkbGeneratorOutput() {
    if (m_deleteTracks) {
      Tracks *tracks = m_tracks;
      hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), tracks);
    }
  }
  bool hasTrack(int i) const {
    return m_tracks->m_numTracks > i &&
           !(m_tracks->m_trackHeaders[i].m_flags & 16);
  }
  int numBones() const {
    return hasTrack(2) ? m_tracks->m_trackHeaders[2].m_numData : 0;
  }
  char *data(int i) const {
    return reinterpret_cast<char *>(m_tracks) +
           m_tracks->m_trackHeaders[i].m_dataOffset;
  }
  hkQsTransformf *pose() const {
    return reinterpret_cast<hkQsTransformf *>(data(2));
  }
  float *weights() const {
    return reinterpret_cast<float *>(pose() +
                                     m_tracks->m_trackHeaders[2].m_numData);
  }
  hkQsTransformf &transform(int i) const {
    return *reinterpret_cast<hkQsTransformf *>(data(i));
  }
  void setValid(int i) { m_tracks->m_trackHeaders[i].m_onFraction = 1.0f; }
};
class hkaSkeleton;
struct hkbCharacterSetup {
  char skeletonMappers[32];
  const hkaSkeleton *m_animationSkeleton;
};
struct hkbCharacter {
  char characterState[48];
  hkbGeneratorOutput *m_generatorOutput;
  char drivers[64];
  hkbCharacterSetup *m_setup;
};
class hkbContext {
public:
  hkbCharacter *m_character;
};
class hkbBlendingTransitionEffect {
  char state[312];

public:
  virtual void generate(const hkbContext &, const hkbGeneratorOutput **,
                        hkbGeneratorOutput &, float) const;
};
class hkbHoldFromBlendingTransitionEffect : public hkbBlendingTransitionEffect {
  mutable hkQsTransformf *m_heldFromPose;
  mutable int m_heldFromPoseSize;
  mutable hkQsTransformf m_heldWorldFromModel;
  mutable const hkaSkeleton *m_heldFromSkeleton;

public:
  virtual void generate(const hkbContext &, const hkbGeneratorOutput **,
                        hkbGeneratorOutput &, float) const;
};
// src: PC_PDB_2019 0x141f51400
void hkbHoldFromBlendingTransitionEffect::generate(
    const hkbContext &context, const hkbGeneratorOutput **activeChildrenOutput,
    hkbGeneratorOutput &output, float timeOffset) const {
  if (!m_heldFromSkeleton) {
    if (output.numBones() > 0) {
      m_heldFromSkeleton = context.m_character->m_setup->m_animationSkeleton;
      int n = output.numBones();
      if (m_heldFromPoseSize != n) {
        hkQsTransformf *oldPose = m_heldFromPose;
        hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), oldPose);
        m_heldFromPose = static_cast<hkQsTransformf *>(
            hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(),
                                      n * sizeof(hkQsTransformf)));
        m_heldFromPoseSize = n;
      }
      hkString_memCpy(m_heldFromPose,
                    context.m_character->m_generatorOutput->pose(),
                    n * sizeof(hkQsTransformf));
    }
    m_heldWorldFromModel = context.m_character->m_generatorOutput->transform(0);
  }
  const hkbGeneratorOutput *activeChildrenOutputB[2];
  hkbGeneratorOutput::OutputSetup setup;
  setup.m_numBones = m_heldFromPoseSize;
  hkbGeneratorOutput outputA(setup);
  if (outputA.hasTrack(2)) {
    hkString_memCpy(outputA.pose(), m_heldFromPose,
                  m_heldFromPoseSize * sizeof(hkQsTransformf));
    float *w = outputA.weights();
    hkbLodUtils_fillWeights(m_heldFromPoseSize, w);
    w[m_heldFromPoseSize] = 1.0f;
    hkQsTransformf *pose = outputA.pose();
    int n = outputA.hasTrack(2)
                ? outputA.m_tracks->m_trackHeaders[2].m_numData + 1
                : 0;
    new (reinterpret_cast<float *>(
             pose + outputA.m_tracks->m_trackHeaders[2].m_numData) +
         ((n + 3) & ~3)) hkbGeneratorPartitionInfo;
    outputA.setValid(2);
  }
  outputA.transform(0) = m_heldWorldFromModel;
  outputA.setValid(0);
  if (outputA.hasTrack(1)) {
    outputA.transform(1).setIdentity();
    outputA.setValid(1);
  }
  activeChildrenOutputB[1] = &outputA;
  activeChildrenOutputB[0] = activeChildrenOutput[0];
  hkbBlendingTransitionEffect::generate(context, activeChildrenOutputB, output,
                                        0.0f);
}
#pragma pop_macro("g_vectorfConstants")
