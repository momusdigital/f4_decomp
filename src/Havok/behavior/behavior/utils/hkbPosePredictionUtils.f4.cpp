// Functions of Havok/behavior/behavior/utils/hkbPosePredictionUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a895b0  Havok/behavior/behavior/utils/hkbPosePredictionUtils.cpp:22
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2

class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbBehaviorGraph;

class hkbContext {
public:
  hkbContext(hkbCharacter *character, hkbPhysicsInterface *physicsInterface = 0,
             hkbAttachmentManager *attachmentManager = 0) throw();
  ~hkbContext() throw();
private:
  char m_data[0x58];
};

class hkbGeneratorOutput {
public:
  struct OutputSetup {
    int m_numPoseLocal;
    int m_a, m_b, m_c, m_d;
    int m_numTracks;
    hkArray<int> m_extra;
    int m_e;
    OutputSetup() throw() : m_numPoseLocal(0), m_a(0), m_b(0), m_c(0), m_d(0), m_numTracks(0), m_e(0) {}
  };
  struct TrackHeader {
    hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    hkReal m_onFraction;
    hkInt8 m_flags, m_type;
  };
  struct Tracks {
    hkInt32 m_numBytes, m_numTracks;
    hkInt8 m_unused[8];
    TrackHeader m_trackHeaders[1];
  };
  hkbGeneratorOutput(const OutputSetup &setup) throw();
  ~hkbGeneratorOutput() throw() {
    if (m_deleteTracks) {
      void *p = m_tracks;
      hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), p);
    }
  }
  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  Tracks *m_tracks;
  bool m_deleteTracks;
};

struct hkaSkeletonX { char pad[0x18]; const short *m_parentIndices; };
struct hkbCharacterSetup { char pad[0x20]; hkaSkeletonX *m_skeleton; };

extern void hkbBehaviorGraph_generate_bool(hkbBehaviorGraph *self, class hkbContext const &context, class hkbGeneratorOutput &output, bool setCharacterPose, float timeOffset, bool doUpdateActiveNodesFirst) throw();
extern void hkaSkeletonUtils_transformLocalBoneToModelBone(int boneIndex, short const *parentIndices, class hkQsTransformf const *poseLocal, class hkQsTransformf &boneModelOut) throw();

class hkbPosePredictionUtils {
public:
  static void predictWorldFromModelWithBone(const hkbCharacter &character, hkReal timeOffset,
                                            hkQsTransformf &predictedWorldFromModel, hkInt32 boneIndex,
                                            hkQsTransformf *boneFromModel);
};

class hkbCharacter {
public:
  char pad0[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  char pad1[0x40];
  hkbCharacterSetup *m_setup;
  hkbBehaviorGraph *m_behaviorGraph;
};

// src: PC_PDB_2019 0x141a895b0
void hkbPosePredictionUtils::predictWorldFromModelWithBone(const hkbCharacter &character, hkReal timeOffset,
                                                           hkQsTransformf &predictedWorldFromModel,
                                                           hkInt32 boneIndex, hkQsTransformf *modelFromBone) {
  const hkbGeneratorOutput *current = character.m_generatorOutput;
  int numPoseLocal = current->hasTrack(2) ? current->m_tracks->m_trackHeaders[2].m_numData : 0;
  int numTracks = 2;
  if (!modelFromBone)
    numPoseLocal = 0;
  else if (boneIndex >= 0)
    numTracks = 3;
  hkbContext tmpContext(const_cast<hkbCharacter *>(&character), 0, 0);
  hkbGeneratorOutput::OutputSetup setup;
  setup.m_numPoseLocal = numPoseLocal;
  setup.m_numTracks = numTracks;
  hkbGeneratorOutput output(setup);
  hkbBehaviorGraph_generate_bool(character.m_behaviorGraph, tmpContext, output, false, timeOffset, false);
  predictedWorldFromModel = *reinterpret_cast<const hkQsTransformf *>(
      reinterpret_cast<const char *>(output.m_tracks) + output.m_tracks->m_trackHeaders[0].m_dataOffset);
  if (modelFromBone) {
    if (boneIndex >= 0 && output.hasTrack(2)) {
      hkaSkeletonUtils_transformLocalBoneToModelBone(boneIndex, character.m_setup->m_skeleton->m_parentIndices,
                    reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<const char *>(output.m_tracks) +
                                                             output.m_tracks->m_trackHeaders[2].m_dataOffset),
                    *modelFromBone);
    } else {
      modelFromBone->setIdentity();
    }
  }
}
#pragma pop_macro("g_vectorfConstants")
