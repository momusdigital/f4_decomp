// Functions of Havok/behavior/behavior/generator/hkbGeneratorOutputUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbGeneratorOutputUtils.h"
#include "shared/hkbGeneratorPartitionInfo.h"

// @f4 0x14188ab20  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:564
namespace ns_hkbGeneratorOutputUtils_scaleTracks {
// stand-in: hkbGeneratorOutput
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
  bool trackExists(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  bool isValid(int id) const {
    if (trackExists(id))
      return m_tracks->m_trackHeaders[id].m_onFraction > 0.0f;
    return false;
  }
  bool m_deleteTracks;

  struct Track {
    TrackHeader *m_header;
    char *m_data;
  };
  Track accessTrack(int id) {
    TrackHeader *header = &(m_tracks->m_trackHeaders[id]);
    char *data = reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[id].m_dataOffset;
    Track t = {header, data};
    return t;
  }
};
class hkbGeneratorOutputUtils {
public:
  static void scaleTracks(hkReal scalar, hkbGeneratorOutput &output);
};

// src: PC_PDB_2019 0x14188ab20
void hkbGeneratorOutputUtils::scaleTracks(hkReal scalar, hkbGeneratorOutput &output)
{
  for (int i = 3; i < output.m_tracks->m_numTracks; ++i) {
    if (i != 3 && i != 4 && output.isValid(i)) {
      hkbGeneratorOutput::Track track = output.accessTrack(i);
      if (track.m_header->m_type == 0) {
        float *data = reinterpret_cast<float *>(track.m_data);
        const int numFloats = (track.m_header->m_elementSizeBytes * track.m_header->m_numData) >> 2;
        for (int k = 0; k < numFloats; ++k)
          data[k] *= scalar;
      }
    }
  }
}
}   // namespace ns_hkbGeneratorOutputUtils_scaleTracks

// @f4 0x14188ad30  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:608
namespace ns_hkbGeneratorOutputUtils_normalizeTracks {
// src: PDB 1.10.155 (class hkbGeneratorOutput: nested track types, members, getNumTracks, trackExists, isValid and accessTrack; the size, 0x10)
class hkbGeneratorOutput {
public:
  enum TrackFlags {
    TRACK_FLAG_ADDITIVE_POSE = 1,
    TRACK_FLAG_ADDITIVE_DEPRECATED_POSE = 2,
    TRACK_FLAG_PALETTE = 4,
    TRACK_FLAG_SPARSE = 8,
    TRACK_FLAG_DISABLED = 0x10
  };
  enum TrackTypes {
    TRACK_TYPE_REAL = 0,
    TRACK_TYPE_QSTRANSFORM = 1,
    TRACK_TYPE_BINARY = 2
  };
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    hkFlags<TrackFlags, signed char> m_flags;
    hkEnum<TrackTypes, signed char> m_type;
  };
  struct TrackMasterHeader {
    int m_numBytes;
    int m_numTracks;
    signed char m_unused[8];
  };
  struct Tracks {
    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool m_deleteTracks;

  // src: PDB 1.10.155 0x141729fc0 (getNumTracks), with the body of the game's own copy
  int getNumTracks() const { return m_tracks->m_masterHeader.m_numTracks; }
  // src: PDB 1.10.155 0x14164ad70 (trackExists), with the body of the game's own copy
  bool trackExists(int trackId) const {
    return m_tracks->m_masterHeader.m_numTracks > trackId && !(m_tracks->m_trackHeaders[trackId].m_flags.get() & TRACK_FLAG_DISABLED);
  }
  // src: PDB 1.10.155 0x14164a4c0 (isValid), with the body of the game's own copy
  bool isValid(int trackId) const {
    if (trackExists(trackId))
      return 0.0f < m_tracks->m_trackHeaders[trackId].m_onFraction;
    return false;
  }
  class ConstTrack {
  public:
    // src: PDB 1.10.155 0x141633150 (ConstTrack), with the body of the game's own copy
    ConstTrack(TrackHeader *header, float *data) : m_header(header), m_data(data) {}
    TrackHeader *m_header;
    float *m_data;
    // src: PDB 1.10.155 0x14188ecc0 (isSparse), with the body of the game's own copy
    bool isSparse() const { return m_header->m_flags.anyIsSet(TRACK_FLAG_SPARSE); }
    // src: PDB 1.10.155 0x14188eca0 (isPalette), with the body of the game's own copy
    bool isPalette() const { return m_header->m_flags.anyIsSet(TRACK_FLAG_PALETTE); }
    // src: PDB 1.10.155 (isValid; the game has no copy of its own for it)
    bool isValid() const { return m_header->m_onFraction > 0.0f; }
    // src: PDB 1.10.155 0x14188ec30 (getType), with the body of the game's own copy
    TrackTypes getType() const { return m_header->m_type; }
  };
  class Track : public ConstTrack {
  public:
    // src: PDB 1.10.155 0x1416340c0 (Track), with the body of the game's own copy
    Track(TrackHeader *header, float *data) : ConstTrack(header, data) {}
  };
  // src: PDB 1.10.155 0x141648490 (accessTrack), with the body of the game's own copy
  Track accessTrack(int trackId) {
    return Track(&(m_tracks->m_trackHeaders[trackId]), reinterpret_cast<float *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset));
  }
};
// src: PDB 1.10.155 (class hkbGeneratorOutputUtils: normalizeTracks)
class hkbGeneratorOutputUtils {
public:
  static void normalizeTracks(hkReal *trackWeightSums, hkReal *sparseTrackWeights, hkbGeneratorOutput &output);
};

// src: PC_PDB_2019 0x14188ad30
void hkbGeneratorOutputUtils::normalizeTracks(hkReal *trackWeightSums, hkReal *sparseTrackWeights, hkbGeneratorOutput &output)
{
  const int numTracks = output.getNumTracks();
  for (int i = 0; i < numTracks; ++i) {
    if (output.trackExists(i)) {
      hkbGeneratorOutput::Track track = output.accessTrack(i);
      if (output.isValid(i) && trackWeightSums[i] != 0.0f) {
        if (track.isPalette() || track.isSparse()) {
          const int numData = track.m_header->m_numData;
          if (track.getType() == hkbGeneratorOutput::TRACK_TYPE_QSTRANSFORM) {
            hkQsTransformf *transforms = reinterpret_cast<hkQsTransformf *>(track.m_data);
            for (int j = 0; j < numData; ++j) {
              if (sparseTrackWeights[j] != 0.0f) {
                transforms[0].blendNormalize(sparseTrackWeights[j]);
                ++transforms;
              }
            }
          } else if (track.m_header->m_type == hkbGeneratorOutput::TRACK_TYPE_REAL) {
            float *data = track.m_data;
            const int elems = track.m_header->m_elementSizeBytes >> 2;
            for (int j = 0; j < numData; ++j) {
              const float w = sparseTrackWeights[j];
              if (w != 0.0f) {
                const float scalar = 1.0f / w;
                for (int k = 0; k < elems; ++k) {
                  *data *= scalar;
                  ++data;
                }
              }
            }
          }
        } else if (track.m_header->m_type == hkbGeneratorOutput::TRACK_TYPE_REAL) {
          float *data = track.m_data;
          const int numData = track.m_header->m_numData;
          const float scalar = 1.0f / trackWeightSums[i];
          for (int k = 0; k < numData; ++k) {
            if (data[k] != 3.40282e+38f)
              data[k] *= scalar;
          }
        }
      }
      if (track.isPalette() || track.isSparse())
        sparseTrackWeights += track.m_header->m_capacity;
    }
  }
}
}   // namespace ns_hkbGeneratorOutputUtils_normalizeTracks

// @f4 0x14188b1d0  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:696
extern const float real_3f800000;   // 1.0f
class hkbGeneratorOutput;

// src: PC_PDB_2019 0x14188b1d0
void hkbGeneratorOutputUtils::normalizeTracksOnFraction(float weightSum, hkbGeneratorOutput& output) {
    if (weightSum != 0.0f)
        scaleTracksOnFraction(real_3f800000 / weightSum, output);
}

// @f4 0x14188b800  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:1089
bool hkbGeneratorOutputUtils_isOutputPoseDense(float* output, int count)
{
    for (int index = 0; index < count; ++index)
    {
        if (output[index] == 0.0f)
            return false;
    }
    return true;
}

// @f4 0x14188b830  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:1102
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbGeneratorOutputUtils_fillInMissingBones {
#define g_vectorfConstants g_vectorfConstants_2

class hkbGeneratorOutputUtils {
public:
  static void fillInMissingBones(int numPoseLocal, hkQsTransformf *poseLocal,
                                 const float *boneWeights, const hkQsTransformf *referencePose);
};

// src: PC_PDB_2019 0x14188b830
void hkbGeneratorOutputUtils::fillInMissingBones(int numPoseLocal, hkQsTransformf *poseLocal,
                                                 const float *boneWeights,
                                                 const hkQsTransformf *referencePose) {
  if (boneWeights[numPoseLocal] != 0.0f)
    return;
  if (!referencePose) {
    for (long long i = 0; i < numPoseLocal; ++i) {
      if (boneWeights[i] == 0.0f)
        poseLocal[i].setIdentity();
    }
  } else {
    for (long long i = 0; i < numPoseLocal; ++i) {
      if (boneWeights[i] == 0.0f)
        poseLocal[i] = referencePose[i];
    }
  }
}
}   // namespace ns_hkbGeneratorOutputUtils_fillInMissingBones
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14188bad0  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:1157
class hkbGeneratorOutput
{
public:
    struct TrackMasterHeader
    {
        int m_numBytes;
        int m_numTracks;
        int m_unused0;
        int m_unused1;
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        float m_onFraction;
        hkUint8 m_flags;
        hkUint8 m_type;
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };

    Tracks* m_tracks;
    bool m_deleteTracks;
};


// src: PC_PDB_2019 0x14188bad0
void hkbGeneratorOutputUtils::forceDensePose(hkbGeneratorOutput& inOut, const hkQsTransformf* referencePose)
{
    hkbGeneratorOutput::Tracks* tracks = inOut.m_tracks;
    if (tracks->m_masterHeader.m_numTracks > 2 && !(tracks->m_trackHeaders[2].m_flags & 0x10))
    {
        int numData = tracks->m_trackHeaders[2].m_numData;
        hkQsTransformf* pose = (hkQsTransformf*)((char*)tracks + tracks->m_trackHeaders[2].m_dataOffset);
        float* weights = (float*)((char*)tracks + (tracks->m_trackHeaders[2].m_numData * sizeof(hkQsTransformf) + tracks->m_trackHeaders[2].m_dataOffset));

        fillInMissingBones(numData, pose, weights, referencePose);

        hkbGeneratorOutput::Tracks* t2 = inOut.m_tracks;
        int numWeights = (t2->m_masterHeader.m_numTracks > 2 && !(t2->m_trackHeaders[2].m_flags & 0x10)) ? t2->m_trackHeaders[2].m_numData + 1 : 0;

        if (weights[numData] == 0.0f)
        {
            for (int i = 0; i < numWeights; ++i) weights[i] = 1.0f;
        }
    }
}

// @f4 0x14188bb80  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:1227
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2

class hkaSkeleton;

// src: PC_PDB_2019 0x14188bb80
void hkbGeneratorOutputUtils::blendPoses(
    const hkaSkeleton *skeleton, const hkQsTransformf *poseA, const float *boneWeightsA,
    const hkbGeneratorPartitionInfo &partitionInfoA, const int numPoseLocalA,
    const hkQsTransformf *poseB, const float *boneWeightsB,
    const hkbGeneratorPartitionInfo &partitionInfoB, const int numPoseLocalB, float weightB,
    hkQsTransformf *poseOut, float *boneWeights,
    const hkbGeneratorPartitionInfo &outputPartitionInfo, const int numPoseLocal) {
  if (numPoseLocal <= 0)
    return;
  hkString::memSet16(poseOut, &hkVector4f::getConstant<HK_QUADREAL_0>(), (numPoseLocal * sizeof(hkQsTransformf)) / 16);
  hkString::memSet4(boneWeights, 0, (numPoseLocal * sizeof(float) + 1) / 4);
  blendPose(skeleton, poseA, boneWeightsA, partitionInfoA, numPoseLocalA, 1.0f - weightB, poseOut,
            boneWeights, outputPartitionInfo);
  blendPose(skeleton, poseB, boneWeightsB, partitionInfoB, numPoseLocalB, weightB, poseOut,
            boneWeights, outputPartitionInfo);
  bool dense = true;
  for (long long i = 0; i < numPoseLocal; ++i) {
    if (boneWeights[i] == 0.0f) {
      dense = false;
      break;
    }
  }
  boneWeights[numPoseLocal] = static_cast<float>(dense);
}
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14188d1b0  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:31
namespace ns_hkbGeneratorOutputUtils_blendInPaletteTrack {
extern void hkString_memCpy(void *dst, const void *src, int n) throw();

template <typename T> class hkLocalBuffer {
public:
  hkLocalBuffer(int size) throw() : m_size(size) { m_data = hkAllocateStack<T>(size); }
  ~hkLocalBuffer() throw() { hkDeallocateStack<T>(m_data, m_size); }
  T *begin() { return m_data; }
  T &operator[](int i) { return m_data[i]; }

protected:
  T *m_data;
  int m_size;
};

// stand-in: hkbGeneratorOutput
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    hkReal m_onFraction;
    hkInt8 m_flags, m_type;
  };
  class ConstTrack {
  public:
    const hkReal *getDataReal() const { return m_data; }
    const hkInt8 *getIndices() const {
      int numDataBytes = (((m_header->m_elementSizeBytes * m_header->m_capacity) + ((16) - 1)) & (~((16) + (m_header->m_elementSizeBytes * m_header->m_capacity) * 0 - 1)));
      return reinterpret_cast<const hkInt8 *>(m_data) + numDataBytes;
    }
    const TrackHeader *getTrackHeader() const { return m_header; }
    int getNumData() const { return m_header->m_numData; }

  protected:
    TrackHeader *m_header;
    hkReal *m_data;
  };
  class Track : public ConstTrack {
  public:
    Track(TrackHeader *header, hkReal *data);
    hkReal *accessDataReal() { return m_data; }
    hkInt8 *accessIndices() const {
      int numDataBytes = (((m_header->m_elementSizeBytes * m_header->m_capacity) + ((16) - 1)) & (~((16) + (m_header->m_elementSizeBytes * m_header->m_capacity) * 0 - 1)));
      return reinterpret_cast<hkInt8 *>(m_data) + numDataBytes;
    }
    void setNumData(hkInt16 numData) { m_header->m_numData = numData; }
  };
};

class hkbGeneratorOutputUtils {
private:
  static void blendInPaletteTrack(const hkbGeneratorOutput::ConstTrack &trackIn, hkReal weight,
                                  hkbGeneratorOutput::Track trackInOut, hkReal *sparseTrackWeights, bool overlay);
};

extern int hkString_memCmp(const void *buf1, const void *buf2, int n) throw();

static inline bool indicesMatch(int numA, int numB, const hkInt8 *a, const hkInt8 *b, int capacity)
{
  bool match = false;
  if (numA == numB)
    match = hkString_memCmp(a, b, capacity) == 0;
  return match;
}

// src: PC_PDB_2019 0x14188d1b0
void hkbGeneratorOutputUtils::blendInPaletteTrack(const hkbGeneratorOutput::ConstTrack &trackIn, hkReal weight,
                                                  hkbGeneratorOutput::Track trackInOut, hkReal *sparseTrackWeights,
                                                  bool overlay)
{
  const int numDataIn = trackIn.getNumData();
  if (numDataIn == 0 || weight == 0.0f)
    return;

  const int numDataInOut = trackInOut.getNumData();
  const int capacity = trackIn.getTrackHeader()->m_capacity;
  const int numReals = trackIn.getTrackHeader()->m_elementSizeBytes >> 2;
  const hkInt8 *indicesIn = trackIn.getIndices();
  hkInt8 *indicesInOut = trackInOut.accessIndices();

    if (numDataInOut != 0 && !indicesMatch(numDataIn, numDataInOut, indicesIn, indicesInOut, capacity)) {
    const int numRealsInOut = numReals * numDataInOut;
    hkLocalBuffer<hkInt8> oldIndices(capacity);
    hkLocalBuffer<hkReal> oldData(numRealsInOut);
    hkLocalBuffer<hkReal> oldWeights(numDataInOut);

    hkString_memCpy(oldIndices.begin(), indicesInOut, capacity);
    hkString::memCpy4(oldData.begin(), trackInOut.accessDataReal(), numRealsInOut);
    hkString::memCpy4(oldWeights.begin(), sparseTrackWeights, numDataInOut);

    {
      hkReal *dataInOut = trackInOut.accessDataReal();
      for (int i = 0; i < capacity; i++) {
        const int oldIndex = oldIndices[i];
        if (oldIndex == -1) {
          hkString::memSet4(dataInOut, 0, numReals);
          sparseTrackWeights[i] = 0.0f;
          indicesInOut[i] = -1;
        } else {
          hkString::memCpy4(dataInOut, oldData.begin() + oldIndex * numReals, numReals);
          sparseTrackWeights[i] = oldWeights[oldIndex];
          indicesInOut[i] = (hkInt8)i;
        }
        dataInOut += numReals;
      }
    }
    {
      hkReal *dataInOut = trackInOut.accessDataReal();
      for (int i = 0; i < capacity; i++) {
        const int index = indicesIn[i];
        if (index == -1) {
          dataInOut += numReals;
        } else {
          const hkReal *dataIn = trackIn.getDataReal() + index * numReals;
          if (overlay && indicesInOut[i] != -1) {
            hkString::memSet4(dataInOut, 0, numReals);
            sparseTrackWeights[i] = 0.0f;
          }
          for (int j = 0; j < numReals; j++) {
            *dataInOut += weight * *dataIn;
            dataInOut++;
            dataIn++;
          }
          sparseTrackWeights[i] += weight;
          indicesInOut[i] = (hkInt8)i;
        }
      }
    }
    trackInOut.setNumData((hkInt16)capacity);
  } else {
    hkReal *dataInOut = trackInOut.accessDataReal();
    const int numRealsTotal = numReals * numDataIn;
    const hkReal *dataIn = trackIn.getDataReal();
    if (overlay || numDataInOut == 0) {
      hkString_memCpy(indicesInOut, indicesIn, capacity);
      hkString::memSet4(dataInOut, 0, numRealsTotal);
      hkString::memSet4(sparseTrackWeights, 0, numDataIn);
      trackInOut.setNumData((hkInt16)numDataIn);
    }
    for (int i = 0; i < numRealsTotal; i++)
      dataInOut[i] += weight * dataIn[i];
    for (int i = 0; i < numDataIn; i++)
      sparseTrackWeights[i] += weight;
  }
}
}   // namespace ns_hkbGeneratorOutputUtils_blendInPaletteTrack

// @f4 0x14188da10  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:206
namespace ns_hkbGeneratorOutputUtils_blendInSparseTrack {

// src: PC_PDB_2019 (class hkbGeneratorOutput; a private copy with its track types, the kit header is data-only)
class hkbGeneratorOutput
{
public:
    enum TrackFlags
    {
        TRACK_FLAG_ADDITIVE_POSE = 1,
        TRACK_FLAG_ADDITIVE_DEPRECATED_POSE = 2,
        TRACK_FLAG_PALETTE = 4,
        TRACK_FLAG_SPARSE = 8,
        TRACK_FLAG_DISABLED = 0x10
    };

    enum TrackTypes
    {
        TRACK_TYPE_REAL = 0,
        TRACK_TYPE_QSTRANSFORM = 1,
        TRACK_TYPE_BINARY = 2
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkFlags<TrackFlags, hkInt8> m_flags;
        hkEnum<TrackTypes, hkInt8> m_type;
    };

    struct Tracks;

    class ConstTrack
    {
    public:
        ConstTrack(TrackHeader* header, hkReal* data) : m_header(header), m_data(data) {}
        int getNumData() const { return m_header->m_numData; }
        int getElementSizeBytes() const { return m_header->m_elementSizeBytes; }
        TrackTypes getType() const { return m_header->m_type; }
        const hkReal* getDataReal() const { return m_data; }
        const hkQsTransformf* getDataQsTransform() const { return reinterpret_cast<const hkQsTransformf*>(m_data); }
        const hkInt8* getIndices() const { return reinterpret_cast<const hkInt8*>(m_data) + ((m_header->m_capacity * m_header->m_elementSizeBytes + 15) & ~15); }

        TrackHeader* m_header;
        hkReal* m_data;
    };

    class Track : public ConstTrack
    {
    public:
        Track(TrackHeader* header, hkReal* data) : ConstTrack(header, data) {}
        hkReal* accessDataReal() { return m_data; }
        hkQsTransformf* accessDataQsTransform() { return reinterpret_cast<hkQsTransformf*>(m_data); }
        hkInt8* accessIndices() { return reinterpret_cast<hkInt8*>(m_data) + ((m_header->m_capacity * m_header->m_elementSizeBytes + 15) & ~15); }
        void setNumData(int numData) { m_header->m_numData = static_cast<hkInt16>(numData); }
    };

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbGeneratorOutputUtils
{
private:
    static void blendInSparseTrack(const hkbGeneratorOutput::ConstTrack& trackIn, hkReal weight, hkbGeneratorOutput::Track trackInOut, hkReal* sparseTrackWeights, bool overlay);
};

// src: PC_PDB_2019 0x14188da10
void hkbGeneratorOutputUtils::blendInSparseTrack(const hkbGeneratorOutput::ConstTrack& trackIn, hkReal weight, hkbGeneratorOutput::Track trackInOut, hkReal* sparseTrackWeights, bool overlay)
{
    const int numDataIn = trackIn.getNumData();

    if ((numDataIn == 0) || (weight == 0.0f))
    {
        return;
    }

    const int numDataInOut = trackInOut.getNumData();

    if (numDataInOut == 0)
    {
        // An empty output can take the incoming indices directly.
        const hkReal* src = trackIn.getDataReal();
        hkReal* dst = trackInOut.accessDataReal();

        if (weight == 1.0f)
        {
            hkString::memCpy4(dst, src, (trackIn.getElementSizeBytes() * numDataIn) >> 2);
        }
        else if (trackIn.getType() == hkbGeneratorOutput::TRACK_TYPE_QSTRANSFORM)
        {
            const hkQsTransformf* srcTransforms = reinterpret_cast<const hkQsTransformf*>(src);
            hkQsTransformf* dstTransforms = reinterpret_cast<hkQsTransformf*>(dst);
            for (int i = 0; i < numDataIn; i++)
            {
                // Q14: Keep the SIMD weight local to the transform and the scalar product local to its loop.
                const hkSimdFloat32& amount = weight;
                dstTransforms[i].setZero();
                dstTransforms[i].blendAddMul(srcTransforms[i], amount);
            }
        }
        else
        {
            for (int i = 0; i < numDataIn; i++)
            {
                const hkReal scaled = weight * src[i];
                dst[i] = scaled;
            }
        }

        hkString::memCpy(trackInOut.accessIndices(), trackIn.getIndices(), numDataIn);
        trackInOut.setNumData(numDataIn);

        for (int i = 0; i < numDataIn; i++)
        {
            sparseTrackWeights[i] = weight;
        }
    }
    else
    {
        const int numFloatsPerElement = trackIn.getElementSizeBytes() >> 2;
        const int numTempFloats = numFloatsPerElement * numDataInOut;

        hkReal* tempData = hkAllocateStack<hkReal>(numTempFloats);
        hkInt8* tempIndices = hkAllocateStack<hkInt8>(numDataInOut);
        hkReal* tempWeights = hkAllocateStack<hkReal>(numDataInOut);

        // Snapshot the output before the sorted merge writes over it.
        {
            const hkReal* dataInOut = trackInOut.accessDataReal();
            const hkInt8* indicesInOut = trackInOut.accessIndices();
            hkString::memCpy4(tempData, dataInOut, numTempFloats);
            hkString::memCpy(tempIndices, indicesInOut, numDataInOut);
        }
        hkString::memCpy4(tempWeights, sparseTrackWeights, numDataInOut);

        hkInt16 inIndex = 0;
        bool inDone = false;
        hkInt16 tempIndex = 0;
        hkInt16 outIndex = 0;
        bool tempDone = false;

        hkReal* tempDataPtr = tempData;
        hkInt8* outIndices = trackInOut.accessIndices();
        const hkInt8* inIndices = trackIn.getIndices();
        const hkInt8* tempIndicesPtr = tempIndices;
        const hkReal* inData = trackIn.getDataReal();
        hkReal* outData = trackInOut.accessDataReal();

        enum { COPY_IN = 0, COPY_TEMP = 1, BLEND = 2 };

        while (true)
        {
            if (inDone && tempDone)
            {
                break;
            }

            int mode = BLEND;
            if (inDone)
            {
                mode = COPY_TEMP;
            }
            else if (tempDone)
            {
                mode = COPY_IN;
            }
            else if (*inIndices > *tempIndicesPtr)
            {
                mode = COPY_TEMP;
            }
            else if (*inIndices < *tempIndicesPtr)
            {
                mode = COPY_IN;
            }

            if (mode == COPY_IN)
            {
                if (weight == 1.0f)
                {
                    hkString::memCpy4(outData, inData, numFloatsPerElement);
                }
                else if (trackIn.getType() == hkbGeneratorOutput::TRACK_TYPE_QSTRANSFORM)
                {
                    hkQsTransformf* dst = reinterpret_cast<hkQsTransformf*>(outData);
                    dst->setZero();
                    const hkSimdFloat32& w = weight;
                    const hkQsTransformf& transform = *reinterpret_cast<const hkQsTransformf*>(inData);
                    dst->blendAddMul(transform, w);
                }
                else
                {
                    for (int i = 0; i < numFloatsPerElement; i++)
                    {
                        const hkReal delta = inData[i] * weight;
                        outData[i] += delta;
                    }
                }

                *outIndices = *inIndices;
                sparseTrackWeights[outIndex] = weight;

                inIndex++;
                inIndices++;
                inData += numFloatsPerElement;
                if (inIndex >= numDataIn)
                {
                    inDone = true;
                }
            }
            else
            {
                if (overlay && (mode == BLEND))
                {
                    hkString::memSet4(outData, 0, numFloatsPerElement);
                    sparseTrackWeights[outIndex] = 0.0f;
                }
                else
                {
                    hkString::memCpy4(outData, tempDataPtr, numFloatsPerElement);
                    sparseTrackWeights[outIndex] = tempWeights[tempIndex];
                }

                *outIndices = *tempIndicesPtr;

                tempIndex++;
                tempIndicesPtr++;
                tempDataPtr += numFloatsPerElement;
                if (tempIndex >= numDataInOut)
                {
                    tempDone = true;
                }

                if (mode == BLEND)
                {
                    if (overlay && (weight == 1.0f))
                    {
                        hkString::memCpy4(outData, inData, numFloatsPerElement);
                    }
                    else if (trackIn.getType() == hkbGeneratorOutput::TRACK_TYPE_QSTRANSFORM)
                    {
                        hkQsTransformf& dst = *reinterpret_cast<hkQsTransformf*>(outData);
                        const hkQsTransformf& other = *reinterpret_cast<const hkQsTransformf*>(inData);
                        hkVector4f w;
                        w.setAll(weight);

                        hkVector4f weightedTranslation;
                        weightedTranslation.setMul(w, other.m_translation);
                        dst.m_translation.add(weightedTranslation);
                        const hkVector4f scale = other.m_scale;
                        dst.m_scale.addMul(scale, w);

                        // Choose the quaternion sign that agrees with the accumulated rotation.
                        const hkVector4f previous = dst.m_rotation.m_vec;
                        const hkVector4fComparison flip = other.m_rotation.m_vec.dot<4>(previous).lessZero();
                        hkVector4f adjusted;
                        adjusted.setFlipSign(other.m_rotation.m_vec, flip);
                        dst.m_rotation.m_vec.setAddMul(dst.m_rotation.m_vec, adjusted, w);
                    }
                    else
                    {
                        for (int i = 0; i < numFloatsPerElement; i++)
                        {
                            outData[i] = weight * inData[i] + outData[i];
                        }
                    }

                    sparseTrackWeights[outIndex] += weight;

                    inIndex++;
                    inIndices++;
                    inData += numFloatsPerElement;
                    if (inIndex >= numDataIn)
                    {
                        inDone = true;
                    }
                }
            }

            outIndex++;
            outIndices++;
            outData += numFloatsPerElement;
        }

        trackInOut.setNumData(outIndex);

        hkDeallocateStack<hkReal>(tempWeights, numDataInOut);
        hkDeallocateStack<hkInt8>(tempIndices, numDataInOut);
        hkDeallocateStack<hkReal>(tempData, numTempFloats);
    }
}
}   // namespace ns_hkbGeneratorOutputUtils_blendInSparseTrack
