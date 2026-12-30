#include "hkPlanarPrelude.h"
#include "havok_base.h"

#include "hkbGeneratorOutput.h"

#define HK_REAL_MAX 3.40282e+38f

struct hkbGeneratorOutput::Tracks {
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
    __forceinline bool flag(int index) const { return (static_cast<unsigned>(m_flags) >> index) & 1; }
  };
  int m_numBytes, m_numTracks;
  hkUint32 m_reserved[2];
  TrackHeader m_trackHeaders[1];

  class ConstTrack {
  public:
    TrackHeader *m_header;
    float *m_data;
  };
  class Track : public ConstTrack {};
};
typedef hkbGeneratorOutput::Tracks Tracks;
static inline bool hasTrack(const hkbGeneratorOutput &output, int id) {
  return output.m_tracks->m_numTracks > id && !(output.m_tracks->m_trackHeaders[id].m_flags & 16);
}
static inline bool isValid(const hkbGeneratorOutput &output, int id) {
  if (hasTrack(output, id))
    return output.m_tracks->m_trackHeaders[id].m_onFraction > 0.0f;
  return false;
}
class hkbGeneratorOutputUtils {
public:
  static void blendInTracks(const hkbGeneratorOutput &outputIn, hkReal weight, hkbGeneratorOutput &finalOutput,
                            hkReal *trackWeightSums, hkReal *sparseTrackWeights, unsigned int clampWeight);
};

// Each call passes the input view by reference and copies the full output view by value.
// The shared output class only declares Tracks, so its views are scoped there.
extern void hkbGeneratorOutputUtils_blendInPaletteTrack(const Tracks::ConstTrack &trackIn, hkReal weight, Tracks::Track trackInOut,
                          hkReal *sparseTrackWeights, bool overlay);
extern void hkbGeneratorOutputUtils_blendInSparseTrack(const Tracks::ConstTrack &trackIn, hkReal weight, Tracks::Track trackInOut,
                          hkReal *sparseTrackWeights, bool overlay);

static __forceinline void accumulate(hkQsTransformf &pose, const hkQsTransformf &child, hkSimdFloat32 &s) {
  pose.m_translation.addMul(s, child.m_translation);
  pose.m_scale.addMul(s, child.m_scale);
  const hkVector4fComparison lessZero = child.m_rotation.m_vec.dot<4>(pose.m_rotation.m_vec).lessZero();
  hkVector4f signedChild;
  signedChild.setFlipSign(child.m_rotation.m_vec, lessZero);
  pose.m_rotation.m_vec.addMul(s, signedChild);
}

static __forceinline hkReal clampUnit(hkReal x) { return x > 1.0f ? 1.0f : x; }
static __forceinline bool isSet(hkReal value) { return value != HK_REAL_MAX; }
static __forceinline bool isUsed(hkReal value, hkReal other, bool additive) {
  return !(value == HK_REAL_MAX || (additive && value == 0.0f && other == HK_REAL_MAX));
}

static __forceinline float clampWeightToSum(float remaining, float current) {
  return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&current), _mm_load_ss(&remaining)));
}
// The sixth argument controls the clamp before accumulating a valid track.
// src: PC_PDB_2019 0x14188a490
void hkbGeneratorOutputUtils::blendInTracks(const hkbGeneratorOutput &outputIn, hkReal weight,
                                            hkbGeneratorOutput &finalOutput, hkReal *trackWeightSums,
                                            hkReal *sparseTrackWeights, unsigned int greedyBlend) {
  const int numTracks = hkMath::min2(outputIn.m_tracks->m_numTracks, finalOutput.m_tracks->m_numTracks);
  const bool additive = numTracks > 2 && (outputIn.m_tracks->m_trackHeaders[2].m_flags & 3);
  for (int i = 3; i < numTracks; i++) {
    if (hasTrack(finalOutput, i) && hasTrack(outputIn, i)) {
      Tracks::ConstTrack trackIn;
      Tracks::Track trackOut;
      trackOut.m_data = reinterpret_cast<float *>(reinterpret_cast<char *>(finalOutput.m_tracks) +
                                                    finalOutput.m_tracks->m_trackHeaders[i].m_dataOffset);
      trackIn.m_data = reinterpret_cast<float *>(reinterpret_cast<char *>(outputIn.m_tracks) +
                                                 outputIn.m_tracks->m_trackHeaders[i].m_dataOffset);
      trackIn.m_header = &outputIn.m_tracks->m_trackHeaders[i];
      trackOut.m_header = &finalOutput.m_tracks->m_trackHeaders[i];
      Tracks::TrackHeader *const inHeader = trackIn.m_header;
      Tracks::TrackHeader *const outHeader = trackOut.m_header;
      float *const inData = trackIn.m_data;
      float *const outData = trackOut.m_data;
      if (isValid(outputIn, i)) {
        if (i == 3 || i == 4) {
          const int numWords = (inHeader->m_elementSizeBytes * inHeader->m_capacity) >> 2;
          if (numWords > 0) {
            hkUint32 *src = reinterpret_cast<hkUint32 *>(inData);
            hkUint32 *dst = reinterpret_cast<hkUint32 *>(outData);
            const hkLong offset = hkGetByteOffset(src, dst);
            size_t left = hkUint32(numWords);
            do {
              *hkAddByteOffset(src, offset) = *src;
              ++src;
            } while (--left > 0);
          }
          outHeader->m_onFraction = inHeader->m_onFraction;
        } else {
          if (greedyBlend) {
            weight = clampWeightToSum(1.0f - trackWeightSums[i], weight);
          }
          outHeader->m_onFraction += weight * inHeader->m_onFraction;
          const int numData = inHeader->m_numData;
          if (numData > 0) {
            trackWeightSums[i] += weight;
            if (inHeader->flag(2)) {
              hkbGeneratorOutputUtils_blendInPaletteTrack(trackIn, weight, trackOut, sparseTrackWeights, false);
            } else if (inHeader->flag(3)) {
              hkbGeneratorOutputUtils_blendInSparseTrack(trackIn, weight, trackOut, sparseTrackWeights, false);
            } else if (inHeader->m_type == 1) {
              const hkQsTransformf *inPose = reinterpret_cast<const hkQsTransformf *>(inData);
              hkQsTransformf *outPose = reinterpret_cast<hkQsTransformf *>(outData);
              for (int k = 0; k < numData; k++) {
                hkSimdFloat32 s;
                s.m_real = _mm_set1_ps(weight);
                accumulate(outPose[k], inPose[k], s);
              }
            } else if (inHeader->m_type == 0) {
              const int numFloats = (inHeader->m_elementSizeBytes * numData) >> 2;
              for (int k = 0; k < numFloats; k++) {

                const bool used = isUsed(inData[k], outData[k], additive);
                hkReal inW = clampUnit(hkReal(used));

                const bool set = isSet(outData[k]);
                hkReal outW = clampUnit(hkReal(set));
                hkReal missingIn = 1.0f - inW;
                hkReal missingOut = 1.0f - outW;
                outData[k] = (outW * weight + missingOut * trackWeightSums[i]) * (inData[k] * inW) +
                             (missingIn * weight + 1.0f) * (outData[k] * outW) +
                             missingOut * missingIn * HK_REAL_MAX;
              }
            } else {
              const int numWords = (inHeader->m_elementSizeBytes * inHeader->m_capacity) >> 2;
              hkUint32 *dst = reinterpret_cast<hkUint32 *>(outData);
              const hkUint32 *src = reinterpret_cast<const hkUint32 *>(inData);
              for (int j = 0; j < numWords; ++j) {
                *dst++ = *src++;
              }
            }
          }
        }
      }
      if (inHeader->flag(2) || inHeader->flag(3))
        sparseTrackWeights += inHeader->m_capacity;
    }
  }
}
