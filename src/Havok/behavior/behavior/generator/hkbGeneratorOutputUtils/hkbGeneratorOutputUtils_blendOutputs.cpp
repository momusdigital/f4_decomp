#include "hkPlanarPrelude.h"
#include "havok_base.h"

template <typename T> class hkLocalBuffer {
public:
  hkLocalBuffer(int size) : m_size(size) { m_data = hkAllocateStack<T>(size); }
  ~hkLocalBuffer() { hkDeallocateStack<T>(m_data, m_size); }
  T *begin() { return m_data; }

protected:
  T *m_data;
  int m_size;
};

class hkaSkeleton;

#include "hkbGeneratorOutput.h"

struct hkbGeneratorOutput::Tracks {
  struct TrackHeader {
    hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    hkReal m_onFraction;
    hkInt8 m_flags, m_type;
  };
  hkInt32 m_numBytes, m_numTracks;
  hkInt8 m_unused[8];
  TrackHeader m_trackHeaders[1];

  bool hasTrack(int id) const { return m_numTracks > id && !(m_trackHeaders[id].m_flags & 16); }
  hkQsTransformf *accessTrackDataQsTransform(int id) {
    return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(this) +
                                              m_trackHeaders[id].m_dataOffset);
  }
  int getNumPoseLocal() const { return hasTrack(2) ? m_trackHeaders[2].m_numData : 0; }
  hkReal *accessBoneWeights() {
    return reinterpret_cast<hkReal *>(accessTrackDataQsTransform(2) + m_trackHeaders[2].m_numData);
  }
};

class hkbGeneratorOutputUtils {
public:
  static void blendOutputs(const hkaSkeleton *skeleton, const hkbGeneratorOutput &outputA,
                           const hkbGeneratorOutput &outputB, hkReal weightB, hkbGeneratorOutput &output);

private:
  static void blendOutput(const hkaSkeleton *skeleton, const hkbGeneratorOutput &childOutput, hkReal weight,
                          hkbGeneratorOutput &output);

public:
  static void zeroTracks(hkbGeneratorOutput &output);
  static void blendInTracks(const hkbGeneratorOutput &outputIn, hkReal weight,
                            hkbGeneratorOutput &finalOutput, hkReal *trackWeightSums,
                            hkReal *sparseTrackWeights, unsigned int greedyBlend);
  static void normalizeTracks(hkReal *trackWeightSums, hkReal *sparseTrackWeights,
                              hkbGeneratorOutput &output);
  static int computeNumSparseTrackWeights(const hkbGeneratorOutput &output);
};

static __forceinline void blendTransform(hkbGeneratorOutput &output, const hkbGeneratorOutput &outputA,
                                         const hkbGeneratorOutput &outputB, int id,
                                         hkSimdFloat32Parameter weightA, hkSimdFloat32Parameter weightB) {
  hkQsTransformf &out = *output.m_tracks->accessTrackDataQsTransform(id);
  out.setZero();
  out.blendAddMul(*outputA.m_tracks->accessTrackDataQsTransform(id), weightA);

  const hkQsTransformf &b = *outputB.m_tracks->accessTrackDataQsTransform(id);
  const hkVector4f &basis = out.m_scale;
  out.m_translation.m_quad =
      _mm_add_ps(out.m_translation.m_quad, _mm_mul_ps(weightB.m_real, b.m_translation.m_quad));
  out.m_scale.setAddMul(basis, b.m_scale, weightB);
  const hkVector4f &rotationB = b.m_rotation.m_vec;
  const hkVector4fComparison flip = out.m_rotation.m_vec.dot<4>(rotationB).lessZero();
  hkVector4f aligned;
  aligned.setFlipSign(rotationB, flip);
  out.m_rotation.m_vec.addMul(weightB, aligned);

  const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
  // Keep the unnormalized length test independent of the reciprocal square root.
  const __m128 rotation = out.m_rotation.m_vec.m_quad;
  const __m128 &squares = _mm_mul_ps(rotation, rotation);
  const __m128 pairs = _mm_add_ps(_mm_shuffle_ps(squares, squares, _MM_SHUFFLE(1, 0, 3, 2)), squares);
  hkQuaternionf q = out.m_rotation;
  q.normalize();
  const hkSimdFloat32 norm =
      hkSimdFloat32::convert(_mm_add_ps(_mm_shuffle_ps(pairs, pairs, _MM_SHUFFLE(2, 3, 0, 1)), pairs));
  hkVector4f result;
  result.setSelect(norm.less(eps), hkVector4f::getConstant<HK_QUADREAL_0001>(), q.m_vec);
  out.m_rotation.m_vec = result;

  const hkVector4f scale = out.m_scale;
  out.m_scale.setSelect(scale.lengthSquared<3>().less(eps), hkVector4f::getConstant<HK_QUADREAL_1>(), scale);
}

static __forceinline unsigned char getAdditiveHint(unsigned char flags) {
  if (flags & 3) {
    return (flags & 1) ? 1 : 2;
  }
  return 0;
}

// src: PC_PDB_2019 0x14188c7e0
void hkbGeneratorOutputUtils::blendOutputs(const hkaSkeleton *skeleton, const hkbGeneratorOutput &outputA,
                                           const hkbGeneratorOutput &outputB, hkReal weightB,
                                           hkbGeneratorOutput &output) {
  const int numPoseLocal = output.m_tracks->getNumPoseLocal();
  const hkReal weightA = 1.0f - weightB;
  hkSimdFloat32 wA, wB;
  wA.m_real = _mm_set1_ps(weightA);
  wB.m_real = _mm_set1_ps(weightB);

  blendTransform(output, outputA, outputB, 0, wA, wB);

  if (output.m_tracks->hasTrack(1)) {
    blendTransform(output, outputA, outputB, 1, wA, wB);
    output.m_tracks->m_trackHeaders[1].m_onFraction = 1.0f;
  }

  if (numPoseLocal > 0) {
    if (output.m_tracks->hasTrack(2)) {
      hkbGeneratorOutput::Tracks *tracks = output.m_tracks;
      const int &count = tracks->m_trackHeaders[2].m_numData;
      hkQsTransformf *poseLocal = tracks->accessTrackDataQsTransform(2);
      hkString::memSet16(poseLocal, &hkVector4f::getConstant<HK_QUADREAL_0>(),
                         (count * sizeof(hkQsTransformf)) / 16);
      const int numBoneWeights =
          output.m_tracks->hasTrack(2) ? output.m_tracks->m_trackHeaders[2].m_numData + 1 : 0;
      hkString::memSet4(output.m_tracks->accessBoneWeights(), 0, (numBoneWeights * sizeof(hkReal)) / 4);
    }

    blendOutput(skeleton, outputA, weightA, output);
    blendOutput(skeleton, outputB, weightB, output);

    hkReal *boneWeights = output.m_tracks->accessBoneWeights();
    bool dense = true;
    for (long long i = 0; i < numPoseLocal; ++i) {
      if (boneWeights[i] == 0.0f) {
        dense = false;
        break;
      }
    }
    boneWeights[numPoseLocal] = static_cast<float>(dense);

    hkQsTransformf *pose = output.m_tracks->accessTrackDataQsTransform(2);
    if (dense) {
      hkQsTransformf::fastRenormalizeBatch(pose, boneWeights, numPoseLocal);
    } else {
      for (long long i = 0; i < numPoseLocal; ++i) {
        if (boneWeights[i] > 0.0f) {
          hkSimdFloat32 w;
          w.m_real = _mm_set1_ps(boneWeights[i]);
          hkQsTransformf &bone = pose[i];
          const hkVector4f &translation = bone.m_translation;
          const hkVector4f &scale = bone.m_scale;
          hkSimdFloat32 inv;
          inv.setDiv(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), w);
          bone.m_translation.m_quad = _mm_mul_ps(translation.m_quad, inv.m_real);
          bone.m_scale.m_quad = _mm_mul_ps(scale.m_quad, inv.m_real);
          bone.m_rotation.normalize();
        }
      }
    }
    output.m_tracks->m_trackHeaders[2].m_onFraction = 1.0f;

    const unsigned char flagsA = outputA.m_tracks->m_trackHeaders[2].m_flags;
    const unsigned char hintA = getAdditiveHint(flagsA);
    const unsigned char hintB = getAdditiveHint(outputB.m_tracks->m_trackHeaders[2].m_flags);
    if (hintA == hintB) {
      const unsigned char hint = getAdditiveHint(flagsA);
      if ((hint == 2) ^ (hint == 1))
        output.m_tracks->m_trackHeaders[2].m_flags |= hint;
    }
  }

  const int numTracks = output.m_tracks->m_numTracks;
  hkLocalBuffer<hkReal> trackWeightSums(numTracks);
  hkString::memSet4(trackWeightSums.begin(), 0, numTracks);
  hkLocalBuffer<hkReal> sparseTrackWeights(computeNumSparseTrackWeights(output));
  zeroTracks(output);
  blendInTracks(outputA, weightA, output, trackWeightSums.begin(), sparseTrackWeights.begin(), 0);
  blendInTracks(outputB, weightB, output, trackWeightSums.begin(), sparseTrackWeights.begin(), 0);
  normalizeTracks(trackWeightSums.begin(), sparseTrackWeights.begin(), output);
  output.m_tracks->m_trackHeaders[0].m_onFraction = 1.0f;
}
