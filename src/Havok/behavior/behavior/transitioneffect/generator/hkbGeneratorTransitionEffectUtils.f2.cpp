// Functions of Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffectUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbGeneratorOutput.h"
#include "types/hkbGeneratorOutputUtils.h"
#include "types/hkbGeneratorTransitionEffectUtils.h"

// @f4 0x1419beb00  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffectUtils.cpp:18
class hkaSkeleton;


class hkbGeneratorTransitionEffect {
public:
  enum ChildState { CHILD_FROM_GENERATOR, CHILD_TRANSITION_GENERATOR, CHILD_TO_GENERATOR, CHILD_NONE };
  char m_pad[0xb9];
  signed char m_childState[2];
  char m_pad2;
  float m_timeInTransition;
  float m_duration;
};


static __forceinline float getBlendWeight(const hkbGeneratorTransitionEffect &gen)
{
  float blendIn, blendOut;
  hkbGeneratorTransitionEffectUtils::getCappedBlendInAndBlendOutDuration(gen, blendIn, blendOut);
  float weight;
  switch (gen.m_childState[0]) {
  case hkbGeneratorTransitionEffect::CHILD_FROM_GENERATOR:
    if (blendIn == 0.0f) {
      weight = 1.0f;
    } else {
      weight = hkMath::min2(1.0f, gen.m_timeInTransition / blendIn);
    }
    break;
  case hkbGeneratorTransitionEffect::CHILD_TRANSITION_GENERATOR:
    weight = -1.0f;
    break;
  default: {
    float remaining = hkMath::max2(0.0f, gen.m_duration - gen.m_timeInTransition);
    weight = hkMath::max2(0.0f, blendOut == 0.0f ? 1.0f : remaining / blendOut);
    break;
  }
  }
  return weight;
}

// src: PC_PDB_2019 0x1419beb00
void hkbGeneratorTransitionEffectUtils::generateInternal(const hkbGeneratorTransitionEffect &gen,
                                                         const hkaSkeleton *skeleton,
                                                         const hkbGeneratorOutput *activeChildrenOutput[2],
                                                         hkbGeneratorOutput &output) {
  float weight = getBlendWeight(gen);
  if (weight == -1.0f) {
    if (&output != activeChildrenOutput[0]) {
      hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);
    }
  } else {
    hkbGeneratorOutputUtils::blendOutputs(skeleton, *activeChildrenOutput[0], *activeChildrenOutput[1], weight, output);
  }
}
