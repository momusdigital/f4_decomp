#include "hkPlanarPrelude.h"
#include "hkbGeneratorOutput.h"
// Each call passes a source index buffer address in the second argument.
extern void hkString_memCpy(void *dst, const void *src, int size);
struct hkbGeneratorPartitionInfo {
  hkUint32 m_boneMask[8], m_partitionMask[1];
  short m_numBones, m_numMaxPartitions;
  __forceinline void copy(const hkbGeneratorPartitionInfo &p) {
    const hkUint32 *src = reinterpret_cast<const hkUint32 *>(&p);
    hkUint32 *dst = reinterpret_cast<hkUint32 *>(this);
    hkString::memCpy4(dst, src, sizeof(*this) / sizeof(hkUint32));
  }
};

enum { PoseTrack = 2 };

struct TrackHeader {
  short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
  float m_onFraction;
  signed char m_flags, m_type;
};

struct TrackMasterHeader {
  int m_numBytes, m_numTracks;
  char m_unused[8];
};

struct hkbGeneratorOutput::Tracks {
  TrackMasterHeader m_masterHeader;
  TrackHeader m_trackHeaders[1];
};

struct ConstTrack {
  TrackHeader *m_header;
  float *m_data;
  float *boneWeights() const {
    return reinterpret_cast<float *>(reinterpret_cast<hkQsTransformf *>(m_data) +
                                     m_header->m_numData);
  }
  char *extraData() const {
    int n = m_header->m_capacity * m_header->m_elementSizeBytes;
    return reinterpret_cast<char *>(m_data) + ((n + 15) & ~hkLong(15));
  }
  __forceinline bool flag(int index) const {
    return (static_cast<unsigned>(m_header->m_flags) >> index) & 1;
  }
};

struct Track : ConstTrack {};

static inline char *data(const hkbGeneratorOutput &output, int i) {
  return reinterpret_cast<char *>(output.m_tracks) +
         output.m_tracks->m_trackHeaders[i].m_dataOffset;
}

static inline Track getTrack(const hkbGeneratorOutput &output, int i) {
  Track t;
  t.m_header = &output.m_tracks->m_trackHeaders[i];
  t.m_data = reinterpret_cast<float *>(data(output, i));
  return t;
}

static inline bool enabled(const hkbGeneratorOutput &output, int i) {
  return output.m_tracks->m_masterHeader.m_numTracks > i &&
         !(output.m_tracks->m_trackHeaders[i].m_flags & 16);
}

static inline float *weights(const hkbGeneratorOutput &output) {
  return reinterpret_cast<float *>(reinterpret_cast<hkQsTransformf *>(data(output, PoseTrack)) +
                                   output.m_tracks->m_trackHeaders[PoseTrack].m_numData);
}

static __forceinline const hkbGeneratorPartitionInfo &
partition(const hkbGeneratorOutput &output) {
  ConstTrack track = getTrack(output, PoseTrack);
  int count =
      enabled(output, PoseTrack) ? output.m_tracks->m_trackHeaders[PoseTrack].m_numData + 1 : 0;
  return *reinterpret_cast<const hkbGeneratorPartitionInfo *>(track.boneWeights() +
                                                              ((count + 3) & ~hkLong(3)));
}

static __forceinline hkbGeneratorPartitionInfo &partition(hkbGeneratorOutput &output) {
  Track track = getTrack(output, PoseTrack);
  int count =
      enabled(output, PoseTrack) ? output.m_tracks->m_trackHeaders[PoseTrack].m_numData + 1 : 0;
  return *reinterpret_cast<hkbGeneratorPartitionInfo *>(track.boneWeights() +
                                                        ((count + 3) & ~hkLong(3)));
}

class hkbGeneratorOutputUtils {
public:
  static int getSizeOfBoneWeightsBuffer(int);
  static void copyTrackData(const hkbGeneratorOutput &, hkbGeneratorOutput &, bool);
};

// src: PC_PDB_2019 0x14188a020
void hkbGeneratorOutputUtils::copyTrackData(const hkbGeneratorOutput &from,
                                            hkbGeneratorOutput &to, bool copyPoseTrack) {
  int count = to.m_tracks->m_masterHeader.m_numTracks;
  for (int i = 0; i < count; ++i) {
    if (!enabled(from, i) || !enabled(to, i))
      continue;
    ConstTrack src = getTrack(from, i);
    Track dst = getTrack(to, i);
    float fraction = src.m_header->m_onFraction;
    dst.m_header->m_onFraction = fraction;
    int numData = src.m_header->m_numData;
    if (fraction > 0 && (i != PoseTrack || copyPoseTrack)) {
      const hkVector4f *in = reinterpret_cast<const hkVector4f *>(src.m_data);
      hkVector4f *out = reinterpret_cast<hkVector4f *>(dst.m_data);
      int quads = (numData * src.m_header->m_elementSizeBytes + 15) >> 4;
      do {
        *out++ = *in++;
      } while (--quads > 0);
      if (i == PoseTrack) {
        int bytes = getSizeOfBoneWeightsBuffer(numData);
        const float *sourceWeights = weights(from);
        float *destWeights = weights(to);
        hkString::memCpy16NonEmpty(destWeights, sourceWeights, bytes >> 4);
        partition(to).copy(partition(from));
        signed char f = from.m_tracks->m_trackHeaders[PoseTrack].m_flags;
        signed char additive = (f & 3) ? ((f & 1) ? 1 : 2) : 0;
        if ((additive == 1) ^ (additive == 2))
          to.m_tracks->m_trackHeaders[PoseTrack].m_flags |= additive;
      }
      if (src.flag(2))
        hkString_memCpy(dst.extraData(), src.extraData(), src.m_header->m_capacity);
      else if (src.flag(3))
        hkString_memCpy(dst.extraData(), src.extraData(), numData);
      dst.m_header->m_numData = static_cast<short>(numData);
    }
  }
}
