// Functions of Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkaAnimatedReferenceFrame.h"

// @f4 0x142016d10  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:313
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_TIMER_BEGIN_LIST")
#pragma push_macro("HK_TIMER_END_LIST")
#pragma push_macro("HK_TIMER_INTERN")
#pragma push_macro("HK_TIMER_INTERN_LIST")
#pragma push_macro("HK_TIMER_SPLIT_LIST")
namespace ns_hkaPredictiveCompressedAnimation_sampleFullPose_uint {
// The game's Havok build has no math constructors.
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h and hkMonitorStream.inl
class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		void setTime() { m_time0 = static_cast<hkUint32>( __rdtsc() ); }

		hkUint32 m_time0;
		hkUint32 m_time1;
	};

	struct TimerBeginListCommand : public TimerCommand
	{
		const char* m_nameOfFirstSplit;
	};

	static hkMonitorStream& getInstance()
	{
		extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
		return *hkMonitorStream__m_instance.getData();
	}

	char* getEnd() { return m_end.val(); }
	char* getCapacityMinus16() { return m_capacityMinus16.val(); }
	hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	void setEnd( char* ptr ) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl
#define HK_TIMER_INTERN(STREAM, NAME, COMMAND) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND "t" NAME; h->setTime(); (STREAM).setEnd((char*)(h + 1)); } }
#define HK_TIMER_INTERN_LIST(STREAM, NAME1, NAME2, COMMAND) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND "t" NAME1; h->m_nameOfFirstSplit = "St" NAME2; h->setTime(); (STREAM).setEnd((char*)(h + 1)); } }
#define HK_TIMER_BEGIN_LIST(NAME, FIRSTITEM) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN_LIST(mStream, NAME, FIRSTITEM, "L"); }
#define HK_TIMER_SPLIT_LIST(NEXTITEM) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, NEXTITEM, "S"); }
#define HK_TIMER_END_LIST() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, "", "l"); }

// src: Havok 2014.1.0 SDK, Animation/Internal/Compression/Predictive/hkaPredictiveBlockCompression.h
// A block holds sixteen channels for sixteen frames and shares one frame with the next block.
namespace hkaPredictiveBlockCompression
{
struct Block
{
	enum { FRAMES = 16, CHANNELS = 16 };
	enum { MAX_CODEABLE = (1 << 13) - 1, MIN_CODEABLE = -(1 << 13) };
	enum { MAX_COMPRESSED_SIZE = CHANNELS + (16 * FRAMES * CHANNELS) / 8 };
	enum { FRAME_OVERLAP = 1 };

	__declspec(align(16)) hkInt16 data[CHANNELS][FRAMES];
};

const hkUint8* decodeAdjacentFrames(const hkUint8* data, int whichFrame, hkInt16* frameData);
}

// src: PDB 1.10.155 (hkaPredictiveBlockCompression::decodeSingleFrame)
const hkUint8* hkaPredictiveBlockCompression_decodeSingleFrame(const hkUint8* data, int whichFrame, hkInt16* frameData);

class hkaSkeleton;
class hkaAnimationBinding;
class hkaAnnotationTrack;

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/hkaAnimation.h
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

	struct TrackAnnotation;

	virtual void sampleTracks(hkReal time, hkQsTransform* transformTracksOut, hkReal* floatTracksOut) const = 0;
	virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransform* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const;
	virtual void sampleIndividualTransformTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks, hkQsTransform* transformOut) const = 0;
	virtual void sampleIndividualFloatTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks, hkReal* out) const = 0;
	virtual int getSizeInBytes() const = 0;
	virtual int getNumOriginalFrames() const = 0;
	virtual int getNumDataChunks(hkUint32 frame, hkReal delta) const;
	virtual void getDataChunks(hkUint32 frame, hkReal delta, DataChunk* dataChunks, int m_numDataChunks) const;
	virtual int getMaxSizeOfCombinedDataChunks() const;
	virtual int getMaxDecompressionTempBytes() const;
	virtual void getExtractedMotionReferenceFrame(hkReal time, hkQsTransform& motionOut) const;
	virtual void getExtractedMotionDeltaReferenceFrame(hkReal time, hkReal nextTime, int loops, hkQsTransform& deltaMotionOut, hkReal cropStartAmount, hkReal cropEndAmount) const;
	virtual hkUint32 getNumAnnotations(hkReal startTime, hkReal deltaTime) const;
	virtual hkUint32 getAnnotations(hkReal startTime, hkReal deltaTime, TrackAnnotation* annotationsOut, hkUint32 maxAnnotations) const;
	virtual bool requiresSkeleton() const;
	virtual const hkaSkeleton* getSkeleton() const;
	virtual void setSkeleton(const hkaSkeleton* skeleton);

protected:
	hkaAnimation(const hkaAnimation&);

	hkEnum<AnimationType, hkInt32> m_type;

public:
	hkReal m_duration;
	int m_numberOfTransformTracks;
	int m_numberOfFloatTracks;

protected:
	hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;

public:
	hkArray<hkaAnnotationTrack> m_annotationTracks;
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/PredictiveCompressed/hkaPredictiveCompressedAnimation.h
class hkaPredictiveCompressedAnimation : public hkaAnimation
{
public:
	virtual void sampleTracks(hkReal time, hkQsTransform* transformTracksOut, hkReal* floatTracksOut) const;
	virtual void sampleIndividualTransformTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks, hkQsTransform* transformOut) const;
	virtual void sampleIndividualFloatTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks, hkReal* out) const;
	virtual int getNumOriginalFrames() const;
	virtual int getNumDataChunks(hkUint32 frame, hkReal delta) const;
	virtual void getDataChunks(hkUint32 frame, hkReal delta, DataChunk* dataChunks, int m_numDataChunks) const;
	virtual int getMaxSizeOfCombinedDataChunks() const;
	virtual int getMaxDecompressionTempBytes() const;
	virtual bool requiresSkeleton() const;
	virtual const hkaSkeleton* getSkeleton() const;
	virtual void setSkeleton(const hkaSkeleton* skeleton);

	void recoverChunkData(const DataChunk* chunks, int numChunks);
	void sampleFullPose(hkQsTransform* bones, hkReal* floats, hkReal time) const;
	void sampleFullPose(hkUint32 frameIndex, hkReal frameDelta, const hkUint8* compressedData, const hkQsTransform* refBones, const hkReal* refFloats, int numBones, int numFloats, hkQsTransform* bonesOut, hkReal* floatsOut, hkUint8* boneWeightsInOut, hkUint8* floatWeightsInOut) const;
	virtual int getSizeInBytes() const;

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

	void getCompressedDataOffset(hkUint32 frame, hkUint32& start, hkUint32& end) const;
	hkUint32 getCompressedDataOffsetForFirstFloatBlock(hkUint32 frame) const;

	template <IntArrayID intArrayId>
	hkUint32 getBlockOffset(int blockColumnIndex) const;

	enum FloatArrayID
	{
		STATIC_VALUES,
		DYNAMIC_SCALES,
		DYNAMIC_OFFSETS,

		NUM_FLOAT_ARRAYS
	};

	const hkUint16* getArray(IntArrayID x) const;
	const hkReal* getArray(FloatArrayID x) const;
	int getArrayLength(IntArrayID x) const;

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

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/PredictiveCompressed/hkaPredictiveCompressedAnimation.inl
inline const hkUint16* hkaPredictiveCompressedAnimation::getArray(IntArrayID x) const
{
	return m_intData.begin() + m_intArrayOffsets[x];
}

inline const hkReal* hkaPredictiveCompressedAnimation::getArray(FloatArrayID x) const
{
	return m_floatData.begin() + m_floatArrayOffsets[x];
}

inline int hkaPredictiveCompressedAnimation::getArrayLength(IntArrayID x) const
{
	// The data array ends with one spare vector.
	enum { EXTRA_ELEMS = sizeof(hkVector4) / sizeof(hkInt16) };
	int start = m_intArrayOffsets[x];
	int end = (x == NUM_INT_ARRAYS - 1) ? (m_intData.getSize() - EXTRA_ELEMS) : m_intArrayOffsets[x + 1];
	return end - start;
}

template <hkaPredictiveCompressedAnimation::IntArrayID intArrayId>
inline hkUint32 hkaPredictiveCompressedAnimation::getBlockOffset(int blockColumnIndex) const
{
	const hkUint16* b = getArray(intArrayId);
	return b[blockColumnIndex * 2] | (b[blockColumnIndex * 2 + 1] << 16);
}

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/PredictiveCompressed/hkaPredictiveCompressedAnimationUtil.inl
namespace hkaPredictiveCompressedAnimationUtil
{
inline void quaternionRecoverW(hkVector4& v)
{
	hkVector4 abs;
	abs.setAbs(v);
	hkSimdReal w; w.setClampedZeroOne(hkSimdReal::getConstant<HK_QUADREAL_1>() - abs.horizontalAdd<3>());
	v.setW(w);
}

inline void quaternionRecoverW4(hkVector4& a, hkVector4& b, hkVector4& c, hkVector4& d)
{
	hkVector4 zero; zero.setZero();
	hkVector4 one = hkVector4::getConstant<HK_QUADREAL_1>();

	hkVector4Util::transpose(a, b, c, d);

	hkVector4 manhattanNorm, tmp;
	manhattanNorm.setAbs(a);
	tmp.setAbs(b); manhattanNorm.add(tmp);
	tmp.setAbs(c); manhattanNorm.add(tmp);
	d.setSub(one, manhattanNorm);
	d.setClamped(d, zero, one);

	hkVector4Util::transpose(a, b, c, d);
}
}

using namespace hkaPredictiveBlockCompression;
using namespace hkaPredictiveCompressedAnimationUtil;

// src: PDB 1.10.155 (name and parameters)
// All ones for a set bit, zero for a cleared one.
static inline hkUint8 weightFromBit(int b)
{
	return hkUint8(-b);
}

// src: PDB 1.10.155 (name and parameters)
static inline void normalize4IfManhattan(hkVector4& q)
{
	q.normalize<4>();
}

// src: PC_PDB_2019 0x142019a80
// Clears the weights of the tracks that the bitmap marks as not animated and moves the bitmap past them.
static inline void applyWeights(const hkUint16*& bitmap, hkUint8* weights, int n)
{
	if (weights)
	{
		for (int first = 0; first < n; first += Block::CHANNELS)
		{
			int animatedBits = *bitmap++;
			int numTracks = hkMath::min2<int, int>(n - first, Block::CHANNELS);
			for (int track = 0; track < numTracks; track++)
			{
				weights[first + track] &= weightFromBit(animatedBits & 1);
				animatedBits >>= 1;
			}
		}
	}
}

// src: PDB 1.10.155 (name and parameters)
static inline void dequantize8(const hkInt16* quant, const hkVector4& f_leftscale, const hkVector4& f_rightscale, const hkVector4& f_leftoff, const hkVector4& f_rightoff, hkVector4& out_left, hkVector4& out_right)
{
	hkIntVector quantized;
	quantized.load<4>(reinterpret_cast<const hkUint32*>(quant));

	hkIntVector firstFour, lastFour;
	firstFour.setConvertHeadS16ToS32(quantized);
	lastFour.setConvertTailS16ToS32(quantized);

	hkVector4 firstValues, lastValues;
	firstFour.convertS32ToF32(firstValues);
	lastFour.convertS32ToF32(lastValues);

	out_left.setAddMul(f_leftoff, f_leftscale, firstValues);
	out_right.setAddMul(f_rightoff, f_rightscale, lastValues);
}

// src: PDB 1.10.155 (name and parameters)
static inline void lerp(hkVector4& a, hkSimdRealParameter aw, hkVector4& b, hkSimdRealParameter bw, hkVector4& out)
{
	out.setMul(a, aw);
	out.addMul(b, bw);
}

// src: PC_PDB_2019 0x142019bc0
// Reads the scales and offsets of four channels; the channels with a fixed range store none.
static inline void expandParams(hkUint16& fixed, hkVector4& scale, hkVector4& offset, const hkReal*& scalePtr, const hkReal*& offsetPtr, hkSimdRealParameter fixedScale, hkSimdRealParameter fixedOffset)
{
	// Q14: aligned for the vector loads below, kept for the bytes; 10249 B with the alignment (exact), 10249 B without it with 66 bytes differing.
	__declspec(align(16)) hkReal fscale[4];
	__declspec(align(16)) hkReal foffset[4];
	for (int channel = 0; channel < 4; channel++)
	{
		if (fixed & 1)
		{
			fixedScale.store<1>(&fscale[channel]);
			fixedOffset.store<1>(&foffset[channel]);
		}
		else
		{
			fscale[channel] = *scalePtr++;
			foffset[channel] = *offsetPtr++;
		}
		fixed >>= 1;
	}
	scale.load<4>(fscale);
	offset.load<4>(foffset);
}

// src: PC_PDB_2019 0x142019c80
// Decompresses one block of sixteen channels: the left frame, the right frame and the blend of both, sixteen values each.
// Q14: forced inline, kept for the bytes; 10249 B with it (exact), 6315 B with plain inline with 6040 bytes differing.
static __forceinline void loadDynamicData(const hkUint8*& compressedData, const int frame, const bool singleFrame, const hkReal*& scalePtr, const hkReal*& offsetPtr, const hkUint16*& isFixedRange, hkInt16* scratchSpace, hkReal* dequantPtr, hkSimdRealParameter leftAlpha, hkSimdRealParameter rightAlpha)
{
	HK_TIMER_BEGIN_LIST("loadDynamic", "Decompress");
	const hkInt16* quantized = scratchSpace;
	if (singleFrame)
	{
		compressedData = hkaPredictiveBlockCompression_decodeSingleFrame(compressedData, frame, scratchSpace);
	}
	else
	{
		compressedData = decodeAdjacentFrames(compressedData, frame, scratchSpace);
	}

	HK_TIMER_SPLIT_LIST("Dequantize");

	hkSimdReal fixedScale, fixedOffset;
	fixedScale.setFromFloat(hkReal(1) / hkReal(Block::MAX_CODEABLE));
	fixedOffset.setZero();

	hkVector4 scale0, scale1, scale2, scale3;
	hkVector4 offset0, offset1, offset2, offset3;

	hkUint16 fixed = *isFixedRange++;

	expandParams(fixed, scale0, offset0, scalePtr, offsetPtr, fixedScale, fixedOffset);
	expandParams(fixed, scale1, offset1, scalePtr, offsetPtr, fixedScale, fixedOffset);
	expandParams(fixed, scale2, offset2, scalePtr, offsetPtr, fixedScale, fixedOffset);
	expandParams(fixed, scale3, offset3, scalePtr, offsetPtr, fixedScale, fixedOffset);

	hkVector4 left0, left1, left2, left3;
	dequantize8(quantized, scale0, scale1, offset0, offset1, left0, left1); quantized += 8;
	dequantize8(quantized, scale2, scale3, offset2, offset3, left2, left3); quantized += 8;

	if (!singleFrame)
	{
		left0.store<4>(dequantPtr); dequantPtr += 4;
		left1.store<4>(dequantPtr); dequantPtr += 4;
		left2.store<4>(dequantPtr); dequantPtr += 4;
		left3.store<4>(dequantPtr); dequantPtr += 4;

		hkVector4 right0, right1, right2, right3;
		dequantize8(quantized, scale0, scale1, offset0, offset1, right0, right1); quantized += 8;
		dequantize8(quantized, scale2, scale3, offset2, offset3, right2, right3); quantized += 8;
		right0.store<4>(dequantPtr); dequantPtr += 4;
		right1.store<4>(dequantPtr); dequantPtr += 4;
		right2.store<4>(dequantPtr); dequantPtr += 4;
		right3.store<4>(dequantPtr); dequantPtr += 4;

		hkVector4 blend0, blend1, blend2, blend3;
		lerp(left0, leftAlpha, right0, rightAlpha, blend0);
		lerp(left1, leftAlpha, right1, rightAlpha, blend1);
		lerp(left2, leftAlpha, right2, rightAlpha, blend2);
		lerp(left3, leftAlpha, right3, rightAlpha, blend3);
		blend0.store<4>(dequantPtr); dequantPtr += 4;
		blend1.store<4>(dequantPtr); dequantPtr += 4;
		blend2.store<4>(dequantPtr); dequantPtr += 4;
		blend3.store<4>(dequantPtr); dequantPtr += 4;
	}
	else
	{
		dequantPtr += 32;
		left0.store<4>(dequantPtr); dequantPtr += 4;
		left1.store<4>(dequantPtr); dequantPtr += 4;
		left2.store<4>(dequantPtr); dequantPtr += 4;
		left3.store<4>(dequantPtr); dequantPtr += 4;
	}
	HK_TIMER_END_LIST();
}

// src: PC_PDB_2019 0x142019980
void hkaPredictiveCompressedAnimation::getCompressedDataOffset(hkUint32 frame, hkUint32& start, hkUint32& end) const
{
	int blockColumn = frame / (Block::FRAMES - Block::FRAME_OVERLAP);
	start = 0;
	if (blockColumn != 0)
	{
		start = getBlockOffset<BLOCK_OFFSETS>(blockColumn - 1);
	}
	end = getBlockOffset<BLOCK_OFFSETS>(blockColumn);
}

inline hkUint32 hkaPredictiveCompressedAnimation::getCompressedDataOffsetForFirstFloatBlock(hkUint32 frame) const
{
	int blockColumn = frame / (Block::FRAMES - Block::FRAME_OVERLAP);
	return getBlockOffset<FIRST_FLOAT_BLOCK_OFFSETS>(blockColumn);
}

// src: PC_PDB_2019 0x142016d10
void hkaPredictiveCompressedAnimation::sampleFullPose(hkUint32 frameIndex, hkReal frameDelta, const hkUint8* compressedData, const hkQsTransform* refBones, const hkReal* refFloats, int numBones, int numFloats, hkQsTransform* bonesOut, hkReal* floatsOut, hkUint8* boneWeightsInOut, hkUint8* floatWeightsInOut) const
{
	HK_TIMER_BEGIN_LIST("PredictiveSample", "Setup");

	if (!compressedData)
	{
		hkUint32 start, end;
		getCompressedDataOffset(frameIndex, start, end);
		compressedData = m_compressedData.begin() + start;
	}

	const hkUint8* firstFloatBlock = compressedData + getCompressedDataOffsetForFirstFloatBlock(frameIndex);
	const hkUint8* lastBlock = compressedData;   // the block that was decompressed last

	frameIndex %= (Block::FRAMES - Block::FRAME_OVERLAP);

	bool singleFrame;
	if (frameDelta < 0.001f)
	{
		singleFrame = true;
	}
	else if (frameDelta > 0.999f)
	{
		singleFrame = true;
		frameIndex++;
	}
	else
	{
		singleFrame = false;
	}

	hkSimdReal rightAlpha = hkSimdReal::fromFloat(frameDelta);
	hkSimdReal leftAlpha = singleFrame ? hkSimdReal::getConstant<HK_QUADREAL_1>() : hkSimdReal::getConstant<HK_QUADREAL_1>() - rightAlpha;
	hkVector4 rightAlphas; rightAlphas.setAll(rightAlpha);

	const hkReal* scalePtr = getArray(DYNAMIC_SCALES);
	const hkReal* offsetPtr = getArray(DYNAMIC_OFFSETS);
	const hkReal* staticValues = getArray(STATIC_VALUES);
	const hkUint16* animatedBits = getArray(IS_ANIMATED_BITMAP);
	const hkUint16* isFixedRange = getArray(IS_FIXED_RANGE_BITMAP);

	hkInt16* quantizedValues = hkAllocateStack<hkInt16>(Block::CHANNELS * 2);
	hkReal* channelValues = hkAllocateStack<hkReal>(Block::CHANNELS * 3);

	applyWeights(animatedBits, boneWeightsInOut, numBones);
	applyWeights(animatedBits, floatWeightsInOut, numFloats);

	if (numBones > 0)
	{
		// Three vectors of four values each: translation, rotation and scale.
		const int numBoneChannels = numBones * 3 * 4;
		int numPaddedBones = HK_NEXT_MULTIPLE_OF(4, numBones);
		hkQsTransform* leftBones = hkAllocateStack<hkQsTransform>(numPaddedBones);
		hkQsTransform* rightBones = hkAllocateStack<hkQsTransform>(numPaddedBones);

		const hkUint16* dynamicTracks = getArray(DYNAMIC_BONE_TRACK_INDEX);
		const hkUint16* staticTracks = getArray(STATIC_BONE_TRACK_INDEX);
		const hkUint16* rotationBones = getArray(RENORM_QUATERNION_INDEX);

		hkVector4 translation, rotation, scale;

		hkReal* outValues = reinterpret_cast<hkReal*>(bonesOut);
		hkReal* leftValues = reinterpret_cast<hkReal*>(leftBones);
		hkReal* rightValues = reinterpret_cast<hkReal*>(rightBones);

		HK_TIMER_SPLIT_LIST("CopyReferencePose");

		for (int i = 0; i < numBones; i++)
		{
			translation = refBones[i].m_translation;
			rotation = refBones[i].m_rotation.m_vec;
			scale = refBones[i].m_scale;

			bonesOut[i].m_translation = translation;
			bonesOut[i].m_rotation.m_vec = rotation;
			bonesOut[i].m_scale = scale;
			leftBones[i].m_translation = translation;
			leftBones[i].m_rotation.m_vec = rotation;
			leftBones[i].m_scale = scale;
			rightBones[i].m_translation = translation;
			rightBones[i].m_rotation.m_vec = rotation;
			rightBones[i].m_scale = scale;
		}

		HK_TIMER_SPLIT_LIST("CopyStaticTracks");

		int numStatic = getArrayLength(STATIC_BONE_TRACK_INDEX);
		if (numStatic > 0)
		{
			const hkReal* firstStaticValue = staticValues;
			int track = staticTracks[0];
			for (int i = 0; i < numStatic - 1 && track < numBoneChannels;)
			{
				hkReal value = *staticValues++;
				outValues[track] = value;
				leftValues[track] = value;
				rightValues[track] = value;

				i++;
				track = staticTracks[i];
			}

			if (track < numBoneChannels)
			{
				hkReal value = *staticValues++;
				outValues[track] = value;
				leftValues[track] = value;
				rightValues[track] = value;
			}

			// The float tracks follow the values of every bone track, the skipped ones included.
			staticValues = firstStaticValue + numStatic;
		}

		HK_TIMER_SPLIT_LIST("CopyDynamicTracks");

		int numDynamic = getArrayLength(DYNAMIC_BONE_TRACK_INDEX);
		for (int i = 0; i < numDynamic;)
		{
			hkUint16 track = dynamicTracks[i];
			if (track >= numBoneChannels)
			{
				break;
			}

			lastBlock = compressedData;

			loadDynamicData(compressedData, frameIndex, singleFrame, scalePtr, offsetPtr, isFixedRange, quantizedValues, channelValues, leftAlpha, rightAlpha);
			int blockEnd = hkMath::min2(i + Block::CHANNELS, numDynamic);

			int channel;
			for (channel = 0; i < blockEnd - 1 && track < numBoneChannels; channel++)
			{
				hkReal left = channelValues[channel], right = channelValues[channel + Block::CHANNELS], blend = channelValues[channel + 2 * Block::CHANNELS];
				outValues[track] = blend;
				leftValues[track] = left;
				rightValues[track] = right;

				i++;
				track = dynamicTracks[i];
			}

			if (track < numBoneChannels)
			{
				hkReal left = channelValues[channel], right = channelValues[channel + Block::CHANNELS], blend = channelValues[channel + 2 * Block::CHANNELS];
				outValues[track] = blend;
				leftValues[track] = left;
				rightValues[track] = right;
				i++;
			}
		}

		HK_TIMER_SPLIT_LIST("InterpolateQuaternions");

		int numRotations = getArrayLength(RENORM_QUATERNION_INDEX);
		if (numRotations > 0)
		{
			if (singleFrame)
			{
				int i = 0;

				// The rotations are rebuilt in groups of four, all but the last group.
				int numGrouped = (numRotations & ~3) - 4;
				if (numGrouped > 0)
				{
					int bone3 = rotationBones[3];
					while (i < numGrouped && bone3 < numBoneChannels)
					{
						int bone0 = rotationBones[i];
						int bone1 = rotationBones[i + 1];
						int bone2 = rotationBones[i + 2];

						hkVector4 rotation0 = bonesOut[bone0].m_rotation.m_vec;
						hkVector4 rotation1 = bonesOut[bone1].m_rotation.m_vec;
						hkVector4 rotation2 = bonesOut[bone2].m_rotation.m_vec;
						hkVector4 rotation3 = bonesOut[bone3].m_rotation.m_vec;

						quaternionRecoverW4(rotation0, rotation1, rotation2, rotation3);

						normalize4IfManhattan(rotation0);
						normalize4IfManhattan(rotation1);
						normalize4IfManhattan(rotation2);
						normalize4IfManhattan(rotation3);

						bonesOut[bone0].m_rotation.m_vec = rotation0;
						bonesOut[bone1].m_rotation.m_vec = rotation1;
						bonesOut[bone2].m_rotation.m_vec = rotation2;
						bonesOut[bone3].m_rotation.m_vec = rotation3;

						i += 4;
						bone3 = rotationBones[i + 3];
					}
				}

				int bone = rotationBones[i];
				while (i < numRotations - 1 && bone < numBoneChannels)
				{
					hkVector4 rotation = bonesOut[bone].m_rotation.m_vec;
					quaternionRecoverW(rotation);
					normalize4IfManhattan(rotation);
					bonesOut[bone].m_rotation.m_vec = rotation;

					i++;
					bone = rotationBones[i];
				}

				if (bone < numBoneChannels)
				{
					hkVector4 rotation = bonesOut[bone].m_rotation.m_vec;
					quaternionRecoverW(rotation);
					normalize4IfManhattan(rotation);
					bonesOut[bone].m_rotation.m_vec = rotation;
				}
			}
			else
			{
				int i = 0;

				// The rotations are rebuilt in groups of four, all but the last group.
				int numGrouped = (numRotations & ~3) - 4;
				if (numGrouped > 0)
				{
					int bone3 = rotationBones[3];
					while (i < numGrouped && bone3 < numBoneChannels)
					{
						int bone0 = rotationBones[i];
						int bone1 = rotationBones[i + 1];
						int bone2 = rotationBones[i + 2];

						hkVector4 left0 = leftBones[bone0].m_rotation.m_vec;
						hkVector4 left1 = leftBones[bone1].m_rotation.m_vec;
						hkVector4 left2 = leftBones[bone2].m_rotation.m_vec;
						hkVector4 left3 = leftBones[bone3].m_rotation.m_vec;

						hkVector4 right0 = rightBones[bone0].m_rotation.m_vec;
						hkVector4 right1 = rightBones[bone1].m_rotation.m_vec;
						hkVector4 right2 = rightBones[bone2].m_rotation.m_vec;
						hkVector4 right3 = rightBones[bone3].m_rotation.m_vec;

						quaternionRecoverW4(left0, left1, left2, left3);
						quaternionRecoverW4(right0, right1, right2, right3);

						// Blend along the shorter arc.
						hkVector4 dots;
						hkVector4Util::dot4_4vs4(left0, right0, left1, right1, left2, right2, left3, right3, dots);
						hkVector4Comparison isNegative = dots.lessZero();
						hkVector4 signedRightAlphas;
						signedRightAlphas.setFlipSign(rightAlphas, isNegative);

						left0.mul(leftAlpha);
						left0.addMul(signedRightAlphas.getComponent<0>(), right0);
						left0.normalize<4>();
						left1.mul(leftAlpha);
						left1.addMul(signedRightAlphas.getComponent<1>(), right1);
						left1.normalize<4>();
						left2.mul(leftAlpha);
						left2.addMul(signedRightAlphas.getComponent<2>(), right2);
						left2.normalize<4>();
						left3.mul(leftAlpha);
						left3.addMul(signedRightAlphas.getComponent<3>(), right3);
						left3.normalize<4>();

						bonesOut[bone0].m_rotation.m_vec = left0;
						bonesOut[bone1].m_rotation.m_vec = left1;
						bonesOut[bone2].m_rotation.m_vec = left2;
						bonesOut[bone3].m_rotation.m_vec = left3;

						i += 4;
						bone3 = rotationBones[i + 3];
					}
				}

				int bone = rotationBones[i];
				while (i < numRotations - 1 && bone < numBoneChannels)
				{
					hkVector4 left = leftBones[bone].m_rotation.m_vec;
					hkVector4 right = rightBones[bone].m_rotation.m_vec;
					quaternionRecoverW(left);
					quaternionRecoverW(right);

					hkSimdReal signedRightAlpha;
					signedRightAlpha.setFlipSign(rightAlpha, left.dot<4>(right).lessZero());
					left.mul(leftAlpha);
					left.addMul(signedRightAlpha, right);
					left.normalize<4>();

					bonesOut[bone].m_rotation.m_vec = left;

					i++;
					bone = rotationBones[i];
				}

				if (bone < numBoneChannels)
				{
					hkVector4 left = leftBones[bone].m_rotation.m_vec;
					hkVector4 right = rightBones[bone].m_rotation.m_vec;
					quaternionRecoverW(left);
					quaternionRecoverW(right);

					hkSimdReal signedRightAlpha;
					signedRightAlpha.setFlipSign(rightAlpha, left.dot<4>(right).lessZero());
					left.mul(leftAlpha);
					left.addMul(signedRightAlpha, right);
					left.normalize<4>();

					bonesOut[bone].m_rotation.m_vec = left;
				}
			}
		}

		hkDeallocateStack<hkQsTransform>(rightBones, numPaddedBones);
		hkDeallocateStack<hkQsTransform>(leftBones, numPaddedBones);
	}

	HK_TIMER_SPLIT_LIST("CopyReferencePoseF");
	hkString::memCpy4(floatsOut, refFloats, numFloats);

	HK_TIMER_SPLIT_LIST("CopyStaticTracksF");

	const hkUint16* dynamicTracks = getArray(DYNAMIC_FLOAT_TRACK_INDEX);
	const hkUint16* staticTracks = getArray(STATIC_FLOAT_TRACK_INDEX);

	int numStatic = getArrayLength(STATIC_FLOAT_TRACK_INDEX);
	if (numStatic > 0)
	{
		int track = staticTracks[0];
		for (int i = 0; i < numStatic - 1 && track < numFloats;)
		{
			floatsOut[track] = *staticValues++;

			i++;
			track = staticTracks[i];
		}

		if (track < numFloats)
		{
			floatsOut[track] = *staticValues++;
		}
	}

	HK_TIMER_SPLIT_LIST("CopyDynamicTracksF");

	// With fewer bones than the animation has, skip to the first block that holds float tracks.
	if (lastBlock != firstFloatBlock)
	{
		compressedData = firstFloatBlock;
		scalePtr = getArray(DYNAMIC_SCALES) + m_firstFloatBlockScaleAndOffsetIndex;
		offsetPtr = getArray(DYNAMIC_OFFSETS) + m_firstFloatBlockScaleAndOffsetIndex;
		isFixedRange = getArray(IS_FIXED_RANGE_BITMAP) + (getArrayLength(DYNAMIC_BONE_TRACK_INDEX) >> 4);
	}

	int numDynamic = getArrayLength(DYNAMIC_FLOAT_TRACK_INDEX);

	// The first float tracks can share a block with the last bone tracks.
	int numBoneChannelsInBlock = getArrayLength(DYNAMIC_BONE_TRACK_INDEX) % Block::CHANNELS;
	int numShared = hkMath::min2(Block::CHANNELS - numBoneChannelsInBlock, numDynamic);
	if (numShared > 0)
	{
		if (lastBlock != firstFloatBlock)
		{
			loadDynamicData(compressedData, frameIndex, singleFrame, scalePtr, offsetPtr, isFixedRange, quantizedValues, channelValues, leftAlpha, rightAlpha);
		}

		int track = dynamicTracks[0];
		int i = 0;
		while (i < numShared - 1 && track < numFloats)
		{
			hkReal blend = channelValues[i + numBoneChannelsInBlock + 2 * Block::CHANNELS];
			floatsOut[track] = blend;

			i++;
			track = dynamicTracks[i];
		}

		if (track < numFloats)
		{
			hkReal blend = channelValues[i + numBoneChannelsInBlock + 2 * Block::CHANNELS];
			floatsOut[track] = blend;
		}
	}

	if (numShared < numDynamic)
	{
		for (int i = numShared; i < numDynamic;)
		{
			int track = dynamicTracks[i];
			if (track >= numFloats)
			{
				break;
			}

			loadDynamicData(compressedData, frameIndex, singleFrame, scalePtr, offsetPtr, isFixedRange, quantizedValues, channelValues, leftAlpha, rightAlpha);
			int blockEnd = hkMath::min2(i + Block::CHANNELS, numDynamic);

			int channel;
			for (channel = 0; i < blockEnd - 1 && track < numFloats; channel++)
			{
				hkReal blend = channelValues[channel + 2 * Block::CHANNELS];
				floatsOut[track] = blend;

				i++;
				track = dynamicTracks[i];
			}

			if (track < numFloats)
			{
				hkReal blend = channelValues[channel + 2 * Block::CHANNELS];
				floatsOut[track] = blend;
				i++;
			}
		}
	}

	hkDeallocateStack<hkReal>(channelValues, Block::CHANNELS * 3);
	hkDeallocateStack<hkInt16>(quantizedValues, Block::CHANNELS * 2);

	HK_TIMER_END_LIST();
}
}   // namespace ns_hkaPredictiveCompressedAnimation_sampleFullPose_uint
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_TIMER_BEGIN_LIST")
#pragma pop_macro("HK_TIMER_END_LIST")
#pragma pop_macro("HK_TIMER_INTERN")
#pragma pop_macro("HK_TIMER_INTERN_LIST")
#pragma pop_macro("HK_TIMER_SPLIT_LIST")
