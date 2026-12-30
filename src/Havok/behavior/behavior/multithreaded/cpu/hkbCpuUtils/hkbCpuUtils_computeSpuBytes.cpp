#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkaAnimation.h"

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
public:
  struct TimerCommand {
    const char *name;
    unsigned time0, time1;
  };
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;
  static hkMonitorStream *getInstance() { return static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance)); }
  void timer(const char *name) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *t = reinterpret_cast<TimerCommand *>(m_end);
      t->name = name;
      t->time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(t + 1);
    }
  }
};

template <class T> struct hkLocalArray : hkArray<T> {
  __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    if (capacity) {
      this->m_data = hkAllocateStack<T>(capacity);
    } else {
      this->m_data = 0;
    }
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

enum hkbNodeType {
  HKB_NODE_TYPE_BLENDER_GENERATOR = 3,
  HKB_NODE_TYPE_CLIP_GENERATOR = 4,
  HKB_NODE_TYPE_MODIFIER_GENERATOR = 6,
  HKB_NODE_TYPE_LAYER_GENERATOR = 10,
  HKB_NODE_TYPE_BLENDING_TRANSITION_EFFECT = 48,
  HKB_NODE_TYPE_GENERATOR_TRANSITION_EFFECT = 49
};

class hkbNode;
class hkbModifier;
class hkbBehaviorGraph;
class hkbClipGenerator;


#define ROUND_UP_FOR_SPU(x) HK_NEXT_MULTIPLE_OF(128, x)


class hkaAnimationBinding : public hkReferencedObject {
public:
  hkStringPtr m_originalSkeletonName;
  hkRefPtr<hkaAnimation> m_animation;
  hkArray<hkInt16> m_transformTrackToBoneIndices;
  hkArray<hkInt16> m_floatTrackToFloatSlotIndices;
  hkArray<hkInt16> m_partitionIndices;
  unsigned char m_blendHint;
};

struct hkaAnimationControl {
  char m_pad0[0x38];
  hkRefPtr<hkaAnimationBinding> m_binding;
  const hkaAnimationBinding *getAnimationBinding() const { return m_binding; }
};

struct hkaSkeleton {
  char m_pad0[0x20];
  int m_numParentIndices;
  char m_pad1[0x30 - 0x24];
  int m_numBones;
};

struct hkbCharacterSetup {
  char m_pad0[0x20];
  hkaSkeleton *m_animationSkeleton;
};

class hkbCharacter {
public:
  char m_pad0[0x78];
  hkbCharacterSetup *m_setup;
};


struct hkbGeneratorOutputTrackHeader {
  short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
  float m_onFraction;
  char m_flags, m_type;
  char m_pad[2];
};
struct hkbGeneratorOutput::Tracks {
  int m_numBytes;
  int m_numTracks;
  char m_unused[8];
  hkbGeneratorOutputTrackHeader m_trackHeaders[1];
};

class hkbBehaviorGraph {
public:
  hkbNode *getNodeClone(hkbNode *nodeTemplate) const;
  class GenerateWorkingData {
  public:
    char m_nodeToOutputMap[16];
    hkbBehaviorGraph &m_behaviorGraph;
    hkbContext &m_context;
    hkbGeneratorOutput &m_output;
  };
};

struct hkbBoneWeightArray {
  char m_pad0[0x38];
  int m_numBoneWeights;
};
struct hkbBlenderGeneratorChild {
  char m_pad0[0x38];
  hkRefPtr<hkbBoneWeightArray> m_boneWeights;
};
struct hkbLayer {
  char m_pad0[0x40];
  hkRefPtr<hkbBoneWeightArray> m_boneWeights;
};

class hkbNode {};
class hkbModifier : public hkbNode {};
class hkbGenerator : public hkbNode {};
struct hkbModifierGenerator : hkbGenerator {
  char m_pad0[0x88];
  hkbModifier *m_modifier;
};
struct hkbBlenderGenerator : hkbGenerator {
  char m_pad0[0xa0];
  hkArray<hkRefPtr<hkbBlenderGeneratorChild> > m_children;
};
struct hkbLayerGenerator : hkbGenerator {
  char m_pad0[0x74];
  unsigned short m_numBones;
  short m_numBonesValid;
  char m_pad1[0x88 - 0x78];
  hkbLayer **m_layers;
  int m_numLayers;
};

class hkbMapperData;

class hkbClipGenerator : public hkbGenerator {
  friend class hkbCpuUtils;
  void getNumTracksNumFloatTracksAndAnimation(const hkbContext&, int, int&, int&, hkaAnimation*&);
public:
  hkaAnimationControl *getAnimationControl() const { return m_animationControl; }
  char m_pad0[0xd0];
  hkRefPtr<hkaAnimationControl> m_animationControl;
  char m_pad1[0xe0 - 0xd8];
  hkbMapperData *m_mapperData;
  char m_pad2[0x130 - 0xe8];
  struct Echo {
    __declspec(align(16)) float m_offsetLocalTime;
    float m_weight, m_dwdt;
  };
  hkArray<Echo> m_echos;
};

class hkbCpuUtils {
public:
  static int computeSpuBytes(hkbGenerator *gen, hkbNodeType gt, hkbBehaviorGraph::GenerateWorkingData &data);
  static int computeSpuBytes(hkbModifier *mod, hkbBehaviorGraph::GenerateWorkingData &data);
  static int computeMapperDataSizeForSpu(const hkbMapperData &mapper, bool additive);
  static void flattenModifiers(hkbModifier *rootModifierClone, hkbBehaviorGraph &rootBehavior,
                               hkArray<hkbModifier *> &modifiersLeafFirst);
};

// src: PC_PDB_2019 0x142020590
int hkbCpuUtils::computeSpuBytes(hkbGenerator *node, hkbNodeType gt, hkbBehaviorGraph::GenerateWorkingData &data) {
  hkMonitorStream::getInstance()->timer("TtcomputeSpuBytes - Gen");
  int bytes = 0;
  switch (gt) {
  case HKB_NODE_TYPE_CLIP_GENERATOR: {
    hkbClipGenerator *clip = static_cast<hkbClipGenerator *>(node);
    const hkaAnimationBinding *binding = clip->getAnimationControl()->getAnimationBinding();
    const hkaAnimation *animation = binding->m_animation.val();
    int numTracks = 0;
    int numFloatTracks = 0;
    const bool additive = (unsigned char)(binding->m_blendHint - 1) <= 1;
    hkaAnimation *_animation = 0;
    hkbGeneratorOutput::Tracks *tracks = data.m_output.m_tracks;
    const int numPoseLocal =
        (tracks->m_numTracks > 2 && !(tracks->m_trackHeaders[2].m_flags & 0x10)) ? tracks->m_trackHeaders[2].m_numData : 0;
    clip->getNumTracksNumFloatTracksAndAnimation(data.m_context, numPoseLocal,
                  numTracks, numFloatTracks, _animation);
    const int numEchos = clip->m_echos.getSize();
    const int mapperBytes = clip->m_mapperData
                                ? computeMapperDataSizeForSpu(*clip->m_mapperData, additive)
                                : 0;
    bytes = 512 + mapperBytes +
            ROUND_UP_FOR_SPU(numFloatTracks * sizeof(float)) +
            ROUND_UP_FOR_SPU(numTracks * sizeof(hkQsTransformf)) +
            ROUND_UP_FOR_SPU((numEchos + 1) * 240) +
            ROUND_UP_FOR_SPU(binding->m_partitionIndices.getSize() * sizeof(hkInt16)) +
            ROUND_UP_FOR_SPU(binding->m_transformTrackToBoneIndices.getSize() * sizeof(hkInt16)) +
            ROUND_UP_FOR_SPU(binding->m_floatTrackToFloatSlotIndices.getSize() * sizeof(hkInt16)) +
            ROUND_UP_FOR_SPU(animation->getMaxSizeOfCombinedDataChunks());
    if (numEchos > 0) {
      bytes += ROUND_UP_FOR_SPU(numEchos * sizeof(hkbClipGenerator::Echo)) + ROUND_UP_FOR_SPU(numTracks * sizeof(hkQsTransformf));
    }
    bytes += animation->getMaxDecompressionTempBytes();
    break;
  }
  case HKB_NODE_TYPE_BLENDER_GENERATOR: {
    hkbBlenderGenerator *blender = static_cast<hkbBlenderGenerator *>(node);
    const int numChildren = blender->m_children.getSize();
    const int perChild = numChildren * 128;
    bytes = perChild + perChild + perChild + (ROUND_UP_FOR_SPU(numChildren * 8) + 256);
    for (int i = 0; i < numChildren; i++) {
      hkbBoneWeightArray *weights = blender->m_children[i]->m_boneWeights;
      int numWeights = 0;
      if (weights) {
        numWeights = weights->m_numBoneWeights;
      }
      bytes += ROUND_UP_FOR_SPU(numWeights * 4);
    }
    break;
  }
  case HKB_NODE_TYPE_MODIFIER_GENERATOR: {
    hkMonitorStream::getInstance()->timer("TtflattenModifiers");
    hkLocalArray<hkbModifier *> modifiers(32);
    hkbModifier* modifier = static_cast<hkbModifierGenerator*>(node)->m_modifier;
    flattenModifiers(static_cast<hkbModifier *>(data.m_behaviorGraph.getNodeClone(modifier)),
                     data.m_behaviorGraph, modifiers);
    hkMonitorStream::getInstance()->timer(str_Et);
    int i = 0;
    bytes = ROUND_UP_FOR_SPU(modifiers.getSize() * 16);
    if (modifiers.getSize() > 0) {
      hkLong offset = 0;
      do {
        hkbModifier *current = *hkAddByteOffset(modifiers.begin(), offset);
        bytes += computeSpuBytes(current, data);
        offset += sizeof(hkbModifier *);
      } while (++i < modifiers.getSize());
    }
    break;
  }
  case HKB_NODE_TYPE_LAYER_GENERATOR: {
    hkbLayerGenerator *layer = static_cast<hkbLayerGenerator *>(node);
    const int numLayers = layer->m_numLayers;
    const short numBones = (layer->m_numBonesValid > 0)
                               ? layer->m_numBones
                               : (unsigned short)data.m_context.m_character->m_setup->m_animationSkeleton->m_numBones;
    bytes = ROUND_UP_FOR_SPU(numBones * sizeof(hkQsTransformf)) + ROUND_UP_FOR_SPU(numBones * 8 + 8) + ROUND_UP_FOR_SPU(numLayers * 16) +
            (numLayers + 2) * 128;
    for (int i = 0; i < numLayers; i++) {
      hkbBoneWeightArray *weights = layer->m_layers[i]->m_boneWeights;
      int numWeights = 0;
      if (weights) {
        numWeights = weights->m_numBoneWeights;
      }
      bytes += ROUND_UP_FOR_SPU(numWeights * 4);
    }
    break;
  }
  case HKB_NODE_TYPE_BLENDING_TRANSITION_EFFECT: {
    hkaSkeleton *skeleton = data.m_context.m_character->m_setup->m_animationSkeleton;
    bytes = ROUND_UP_FOR_SPU(skeleton->m_numParentIndices * 2) + 384 + ROUND_UP_FOR_SPU(skeleton->m_numBones * 48);
    break;
  }
  case HKB_NODE_TYPE_GENERATOR_TRANSITION_EFFECT:
    bytes = 256;
    break;
  }
  hkMonitorStream::getInstance()->timer(str_Et);
  return bytes;
}
