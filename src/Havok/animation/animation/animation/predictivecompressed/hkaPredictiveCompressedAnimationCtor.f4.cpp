// Functions of Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimationCtor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkaAnimation.h"
#include "types/hkaInterleavedUncompressedAnimation.h"

// @f4 0x141fa6380  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimationCtor.cpp:58
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  struct Partition {
    hkStringPtr m_name;
    short m_startBoneIndex, m_numBones;
    short lastBone() const { return static_cast<short>(m_startBoneIndex + m_numBones - 1); }
  };
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
  hkArray<float> m_referenceFloats;
  hkArray<hkStringPtr> m_floatSlots;
  struct LocalFrameOnBone;
  hkArray<LocalFrameOnBone> m_localFrames;
  hkArray<Partition> m_partitions;
};
class hkaAnimationBinding : public hkReferencedObject {
public:
  hkStringPtr m_originalSkeletonName;
  const hkaAnimation *m_animation;
  hkArray<short> m_transformTrackToBoneIndices, m_floatTrackToFloatSlotIndices, m_partitionIndices;
};
class hkaPredictiveCompressedAnimation {
public:
  struct CompressionParams;
};
namespace hkaPredictiveCompressedAnimationUtil {
class Remapper {
  const hkaSkeleton &m_skel;
  const hkaAnimationBinding &m_binding;
  const hkaInterleavedUncompressedAnimation &m_anim;
  const hkaPredictiveCompressedAnimation::CompressionParams &m_params;
  hkArray<int> m_transformTrackFromBone, m_floatTrackFromSlot;

public:
  Remapper(const hkaSkeleton &, const hkaAnimationBinding &,
           const hkaPredictiveCompressedAnimation::CompressionParams &);
};
// src: PC_PDB_2019 0x141fa6380
Remapper::Remapper(const hkaSkeleton &s, const hkaAnimationBinding &b,
                   const hkaPredictiveCompressedAnimation::CompressionParams &params)
    : m_skel(s), m_binding(b),
      m_anim(static_cast<const hkaInterleavedUncompressedAnimation &>(*b.m_animation)),
      m_params(params), m_transformTrackFromBone(s.m_bones.getSize(), -1),
      m_floatTrackFromSlot(s.m_floatSlots.getSize(), -1) {
  if (m_binding.m_partitionIndices.getSize() > 0) {
    int track = 0;
    for (int i = 0; i < m_binding.m_partitionIndices.getSize(); ++i) {
      hkaSkeleton::Partition partition = m_skel.m_partitions[m_binding.m_partitionIndices[i]];
      for (int bone = partition.m_startBoneIndex; bone <= partition.lastBone(); ++bone)
        m_transformTrackFromBone[bone] = track++;
    }
  } else {
    for (int i = 0; i < m_binding.m_transformTrackToBoneIndices.getSize(); ++i)
      m_transformTrackFromBone[m_binding.m_transformTrackToBoneIndices[i]] = i;
  }
  for (int i = 0; i < m_binding.m_floatTrackToFloatSlotIndices.getSize(); ++i)
    m_floatTrackFromSlot[m_binding.m_floatTrackToFloatSlotIndices[i]] = i;
}
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
