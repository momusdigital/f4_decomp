// Functions of Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkaAnimatedReferenceFrame.h"

// @f4 0x142016390  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:36
namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_ctor_float {
class hkaPredictiveCompressedAnimation {
public:
    struct TrackCompressionParams {
        float m_staticTranslationTolerance;
        float m_staticRotationTolerance;
        float m_staticScaleTolerance;
        float m_staticFloatTolerance;
        float m_dynamicTranslationTolerance;
        float m_dynamicRotationTolerance;
        float m_dynamicScaleTolerance;
        float m_dynamicFloatTolerance;
        TrackCompressionParams() throw();
        TrackCompressionParams(float a, float b, float c, float d, float e, float f, float g, float h)
            : m_staticTranslationTolerance(a), m_staticRotationTolerance(b), m_staticScaleTolerance(c), m_staticFloatTolerance(d), m_dynamicTranslationTolerance(e), m_dynamicRotationTolerance(f), m_dynamicScaleTolerance(g), m_dynamicFloatTolerance(h) {}
    };
    struct CompressionParams {
        hkArray<TrackCompressionParams, hkContainerHeapAllocator> m_parameterPalette;
        hkArray<unsigned int, hkContainerHeapAllocator> m_trackIndexToPaletteIndex;
        hkArray<unsigned int, hkContainerHeapAllocator> m_floatTrackIndexToPaletteIndex;
        CompressionParams(float afST, float afSR, float afSS, float afSF, float afDT, float afDR, float afDS, float afDF);
    };
};

// src: PC_PDB_2019 0x142016390
hkaPredictiveCompressedAnimation::CompressionParams::CompressionParams(float staticTranslationTolerance, float staticRotationTolerance, float staticScaleTolerance, float staticFloatTolerance, float dynamicTranslationTolerance, float dynamicRotationTolerance, float dynamicScaleTolerance, float dynamicFloatTolerance)
{
    TrackCompressionParams params;
    m_parameterPalette.pushBack(TrackCompressionParams(staticTranslationTolerance, staticRotationTolerance, staticScaleTolerance, staticFloatTolerance, dynamicTranslationTolerance, dynamicRotationTolerance, dynamicScaleTolerance, dynamicFloatTolerance));
}
}   // namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_ctor_float

// @f4 0x1420164e0  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:964
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaPredictiveCompressedAnimation_sampleTracks {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject {
public:
  virtual void sampleTracks(float, hkQsTransformf *, float *) const = 0;
  virtual void samplePartialTracks(float, unsigned, hkQsTransformf *, unsigned,
                                   float *) const;
  virtual void sampleIndividualTransformTracks(float, const short *, unsigned,
                                               hkQsTransformf *) const = 0;
  virtual void sampleIndividualFloatTracks(float, const short *, unsigned,
                                           float *) const = 0;
  virtual int getSizeInBytes() const = 0;
  virtual int getNumOriginalFrames() const = 0;
  void getFrameAndDelta(float time, unsigned &frame, float &delta) const;
  int m_type;
  float m_duration;
  int m_numberOfTransformTracks, m_numberOfFloatTracks;
  const class hkaAnimatedReferenceFrame *m_extractedMotion;
  hkArray<hkaAnnotationTrack> m_annotationTracks;
};
__forceinline void hkaAnimation::getFrameAndDelta(float time, unsigned &frame,
                                                  float &delta) const {
  const hkUint32 maxFrameIndex = getNumOriginalFrames() - 1;

  const hkSimdReal sampleTime = hkSimdReal::fromFloat(time);

  hkSimdReal frameFloat;
  hkSimdReal duration;
  duration.load<1>(&m_duration);
  frameFloat.setFromInt32(static_cast<hkInt32>(maxFrameIndex));
  frameFloat.mul(sampleTime / duration);
  frameFloat.zeroIfFalse(duration.greaterZero());

  hkSimdReal floorFrame;
  floorFrame.setFloor(frameFloat);
  floorFrame.storeSaturateInt32(reinterpret_cast<hkInt32 *>(&frame));

  if (frame > maxFrameIndex - 1) {
    frame = maxFrameIndex - 1;
    delta = hkReal(1);
    return;
  }

  hkSimdReal clampedDelta;
  clampedDelta.setClampedZeroOne(frameFloat - floorFrame);
  delta = clampedDelta.getReal();
}

template <class T> class hkFixedArray {
protected:
  hkPadSpu<T *> m_data;
  hkPadSpu<int> m_size;
  hkFixedArray(T *ptr, int size) : m_data(ptr), m_size(size) {}

public:
  T *begin() { return m_data; }
  T &operator[](int i) { return m_data[i]; }
  int getSize() const { return m_size; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
public:
  hkLocalBuffer(int n) : hkFixedArray<T>(hkAllocateStack<T>(n), n) {}
  ~hkLocalBuffer() { hkDeallocateStack(begin(), getSize()); }
};

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
  hkArray<float> m_referenceFloats;
};

class hkaPredictiveCompressedAnimation : public hkaAnimation {
public:
  hkArray<unsigned char> m_compressedData;
  hkArray<unsigned short> m_intData;
  int m_intArrayOffsets[9];
  hkArray<float> m_floatData;
  int m_floatArrayOffsets[3];
  int m_numBones, m_numFloatSlots;
  int m_numFrames, m_firstFloatBlockScaleAndOffsetIndex;
  const hkaSkeleton *m_skeleton;
  virtual void sampleTracks(float time, hkQsTransformf *transformTracksOut,
                            float *floatTracksOut) const;
  void sampleFullPose(unsigned, float, const unsigned char *,
                      const hkQsTransformf *, const float *, int, int,
                      hkQsTransformf *, float *, unsigned char *,
                      unsigned char *) const;
};

// src: PC_PDB_2019 0x1420164e0
void hkaPredictiveCompressedAnimation::sampleTracks(
    float time, hkQsTransformf *transformTracksOut,
    float *floatTracksOut) const {
  const int numBones =
      hkMath::min2(m_numBones, m_skeleton->m_referencePose.getSize());
  const int numFloats =
      hkMath::min2(m_numFloatSlots, m_skeleton->m_referenceFloats.getSize());
  hkLocalBuffer<hkQsTransformf> bones(numBones);
  hkLocalBuffer<float> floats(numFloats);
  hkLocalBuffer<unsigned char> boneWeights(numBones);
  hkLocalBuffer<unsigned char> floatWeights(numFloats);
  hkString::memSet(boneWeights.begin(), 255, numBones);
  hkString::memSet(floatWeights.begin(), 255, numFloats);
  unsigned frameIndex;
  float frameDelta;
  getFrameAndDelta(time, frameIndex, frameDelta);
  sampleFullPose(frameIndex, frameDelta, 0, m_skeleton->m_referencePose.begin(),
                 m_skeleton->m_referenceFloats.begin(), numBones, numFloats,
                 bones.begin(), floats.begin(), boneWeights.begin(),
                 floatWeights.begin());
  for (int bone = 0; bone < numBones; ++bone) {
    if (boneWeights[bone])
      *transformTracksOut++ = bones[bone];
  }
  for (int slot = 0; slot < numFloats; ++slot) {
    if (floatWeights[slot])
      *floatTracksOut++ = floats[slot];
  }
}
}   // namespace ns_hkaPredictiveCompressedAnimation_sampleTracks
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x142019540  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:910
namespace ns_hkaPredictiveCompressedAnimation_samplePartialWithDataChunks {

class hkaAnnotationTrack;
class hkaSkeleton;

// hkString::memSet (the shared map names this address memCmp: folded)
extern "C" void hkString_memSet(void* dst, int c, int n);

// Havok 2014.1 hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
	public:
		__forceinline T& operator[] (int i) { return m_data.val()[i]; }
		__forceinline const T& operator[] (int i) const { return m_data.val()[i]; }
		__forceinline T* begin() { return m_data.val(); }

	protected:
		__forceinline hkFixedArray() {}

		hkPadSpu<T*> m_data;
		hkPadSpu<int> m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
	public:
		__forceinline hkLocalBuffer(int capacity, const char* what = 0)
		{
			this->m_data = hkAllocateStack<T>(capacity);
			this->m_size = capacity;
		}

		__forceinline ~hkLocalBuffer()
		{
			hkDeallocateStack(this->m_data.val(), this->m_size);
		}

		__forceinline int getSize() const { return this->m_size; }
};
// Havok 2014.1 hkaAnimation.h
class hkaAnimation : public hkReferencedObject
{
	public:
		enum AnimationType
		{
			HK_UNKNOWN_ANIMATION = 0,
			HK_INTERLEAVED_ANIMATION,
			HK_MIRRORED_ANIMATION,
			HK_SPLINE_COMPRESSED_ANIMATION,
			HK_QUANTIZED_COMPRESSED_ANIMATION,
			HK_PREDICTIVE_COMPRESSED_ANIMATION,
			HK_REFERENCE_POSE_ANIMATION,
		};

		struct DataChunk
		{
			const hkUint8* m_data;
			hkUint32 m_size;
		};

		hkEnum<hkaAnimation::AnimationType, hkInt32> m_type;
		hkReal m_duration;
		int m_numberOfTransformTracks;
		int m_numberOfFloatTracks;
		hkRefPtr< const class hkaAnimatedReferenceFrame > m_extractedMotion;
		hkArray< class hkaAnnotationTrack > m_annotationTracks;
};

// Havok 2014.1 hkaPredictiveCompressedAnimation.h
class hkaPredictiveCompressedAnimation : public hkaAnimation
{
	public:
		void sampleFullPose(	hkUint32 frameIndex, hkReal frameDelta,
								const hkUint8* compressedData,
								const hkQsTransform* refBones, const hkReal* refFloats,
								int numBones, int numFloats,
								hkQsTransform* bonesOut, hkReal* floatsOut,
								hkUint8* boneWeightsInOut, hkUint8* floatWeightsInOut ) const;

		static void __cdecl samplePartialWithDataChunks(	int frameIndex, hkReal frameDelta,
															int numTransformTracks, int numFloatTracks,
															const hkQsTransform* referenceBones, const hkReal* referenceFloats,
															const DataChunk* chunks, int numChunks,
															hkQsTransform* transformTracksOut, hkReal* floatTracksOut );

	private:
		enum IntArrayID
		{
			BLOCK_OFFSETS,
			FIRST_FLOAT_BLOCK_OFFSETS,
			IS_ANIMATED_BITMAP,
			IS_FIXED_RANGE_BITMAP,
			DYNAMIC_BONE_TRACK_INDEX,
			DYNAMIC_FLOAT_TRACK_INDEX,
			STATIC_BONE_TRACK_INDEX,
			STATIC_FLOAT_TRACK_INDEX,
			RENORM_QUATERNION_INDEX,

			NUM_INT_ARRAYS
		};

		enum FloatArrayID
		{
			STATIC_VALUES,
			DYNAMIC_SCALES,
			DYNAMIC_OFFSETS,

			NUM_FLOAT_ARRAYS
		};

		hkArray<hkUint8> m_compressedData;
		hkArray<hkUint16> m_intData;
		hkInt32 m_intArrayOffsets[NUM_INT_ARRAYS];
		hkArray<hkReal> m_floatData;
		hkInt32 m_floatArrayOffsets[NUM_FLOAT_ARRAYS];
		hkInt32 m_numBones;
		hkInt32 m_numFloatSlots;
		hkInt32 m_numFrames;
		hkInt32 m_firstFloatBlockScaleAndOffsetIndex;
		const hkaSkeleton* m_skeleton;
		hkInt32 m_maxCompressedBytesPerFrame;
};

// src: PC_PDB_2019 0x142019540
void __cdecl hkaPredictiveCompressedAnimation::samplePartialWithDataChunks(	int frameIndex, hkReal frameDelta,
																			int numTransformTracks, int numFloatTracks,
																			const hkQsTransform* referenceBones, const hkReal* referenceFloats,
																			const DataChunk* chunks, int numChunks,
																			hkQsTransform* transformTracksOut, hkReal* floatTracksOut )
{
	const hkaPredictiveCompressedAnimation* anim = reinterpret_cast<const hkaPredictiveCompressedAnimation*>(chunks[0].m_data);
	const int numBones = anim->m_numBones;
	const int numFloats = anim->m_numFloatSlots;

	hkLocalBuffer<hkQsTransform> bones((numBones + 3) & ~3);
	hkLocalBuffer<hkReal> floats((numFloats + 3) & ~3);
	hkLocalBuffer<hkUint8> boneWeights((numBones + 15) & ~15);
	hkLocalBuffer<hkUint8> floatWeights((numFloats + 15) & ~15);

	hkString_memSet(boneWeights.begin(), 0xff, numBones);
	hkString_memSet(floatWeights.begin(), 0xff, numFloats);

	anim->sampleFullPose(frameIndex, frameDelta, chunks[1].m_data, referenceBones, referenceFloats,
		numBones, numFloats, bones.begin(), floats.begin(), boneWeights.begin(), floatWeights.begin());

	int i, j;
	for (i = 0, j = 0; i < numBones && j < numTransformTracks; ++i)
	{
		if (boneWeights[i] > 0)
		{
			*transformTracksOut++ = bones[i];
			j++;
		}
	}

	for (i = 0, j = 0; i < numFloats && j < numFloatTracks; ++i)
	{
		if (floatWeights[i] > 0)
		{
			*floatTracksOut++ = floats[i];
			j++;
		}
	}
}
}   // namespace ns_hkaPredictiveCompressedAnimation_samplePartialWithDataChunks
