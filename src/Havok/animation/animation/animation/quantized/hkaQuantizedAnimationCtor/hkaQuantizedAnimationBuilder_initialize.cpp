#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkaAnimatedReferenceFrame.h"

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/Quantized/hkaQuantizedAnimation.h,
// Animation/Animation/Animation/hkaAnimation.h, Animation/Animation/Animation/Interleaved/hkaInterleavedUncompressedAnimation.h,
// Animation/Animation/Rig/hkaSkeleton.h, Animation/Animation/Animation/hkaAnimationBinding.h
// src: PC_PDB_2019 0x141fa89e0

class hkaSkeleton;
class hkaAnimation;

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

	virtual void sampleTracks(hkReal time, hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const = 0;
	virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const = 0;
	virtual void sampleIndividualTransformTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks, hkQsTransformf* transformOut) const = 0;
	virtual void sampleIndividualFloatTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks, hkReal* out) const = 0;
	virtual int getSizeInBytes() const = 0;
	virtual int getNumOriginalFrames() const = 0;

	hkEnum<AnimationType, hkInt32> m_type;
	hkReal m_duration;
	int m_numberOfTransformTracks;
	int m_numberOfFloatTracks;
	hkaAnimatedReferenceFrame* m_extractedMotion;
	hkArray<void*> m_annotationTracks;
};

class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
public:
	virtual int getSizeInBytes() const;
	virtual int getNumOriginalFrames() const;

	hkArray<hkQsTransformf> m_transforms;
	hkArray<float> m_floats;
};

class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr m_name;
	hkArray<short> m_parentIndices;
	hkArray<void*> m_bones;
	hkArray<hkQsTransformf> m_referencePose;
	hkArray<float> m_referenceFloats;
	hkArray<hkStringPtr> m_floatSlots;
	hkArray<void*> m_localFrames;
	hkArray<void*> m_partitions;
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
	enum BlendHint
	{
		HK_NORMAL = 0,
		HK_ADDITIVE_DEPRECATED = 1,
		HK_ADDITIVE = 2,
	};

	hkStringPtr m_originalSkeletonName;
	hkRefPtr<hkaAnimation> m_animation;
	hkArray<short> m_transformTrackToBoneIndices;
	hkArray<short> m_floatTrackToFloatSlotIndices;
	hkArray<short> m_partitionIndices;
	hkEnum<BlendHint, signed char> m_blendHint;
};

class hkaQuantizedAnimation : public hkaAnimation
{
public:
	class TrackCompressionParams
	{
	public:
		float m_rotationTolerance;
		float m_translationTolerance;
		float m_scaleTolerance;
		float m_floatingTolerance;
	};

	struct QuantizedAnimationHeader
	{
		hkUint16 m_headerSize;
		hkUint16 m_numBones;
		hkUint16 m_numFloats;
		hkUint16 m_numFrames;
		hkFloat32 m_duration;
		hkUint16 m_numStaticTranslations;
		hkUint16 m_numStaticRotations;
		hkUint16 m_numStaticScales;
		hkUint16 m_numStaticFloats;
		hkUint16 m_numDynamicTranslations;
		hkUint16 m_numDynamicRotations;
		hkUint16 m_numDynamicScales;
		hkUint16 m_numDynamicFloats;
		hkUint16 m_frameSize;
		hkUint16 m_staticElementsOffset;
		hkUint16 m_dynamicElementsOffset;
		hkUint16 m_staticValuesOffset;
		hkUint16 m_dynamicRangeMinimumsOffset;
		hkUint16 m_dynamicRangeSpansOffset;
	};

	hkArray<unsigned char> m_data;
	hkUint32 m_endian;
	const hkaSkeleton* m_skeleton;
};

extern hkError* hkSingleton_hkError_s_instance;

class hkaQuantizedAnimationBuilder
{
public:
	struct Range
	{
		hkSimdFloat32 m_minimum;
		hkSimdFloat32 m_span;
	};

	struct StaticScalar
	{
		hkSimdFloat32 m_value;
		hkUint16 m_boneElement;
	};

	struct DynamicScalar
	{
		Range m_range;
		hkUint16 m_trackElement;
		hkUint16 m_boneElement;
	};

	struct StaticRotation
	{
		hkQuaternionf m_value;
		hkUint16 m_boneElement;
	};

	struct DynamicRotation
	{
		hkUint16 m_trackElement;
		hkUint16 m_boneElement;
	};

	void initialize(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton, const hkArray<hkaQuantizedAnimation::TrackCompressionParams>& transformParamsPerTrack, const hkArray<hkaQuantizedAnimation::TrackCompressionParams>& floatParamsPerTrack);

	static void getRange(Range& rangeOut, const float* base, int stride, int n);
	static void identifyScalarElements(unsigned short trackElement, unsigned short boneElement, const Range* rangeBase, const float* referenceBase, float tolerance, hkArray<StaticScalar>& staticElementsOut, hkArray<DynamicScalar>& dynamicElementsOut);
	static void identifyRotations(unsigned short track, unsigned short bone, const Range* rangeBase, const float* referenceBase, float tolerance, hkArray<StaticRotation>& staticElementsOut, hkArray<DynamicRotation>& dynamicElementsOut);
	static void align(unsigned int& numInOut, int size);
	void align(int size);
	void appendData(const void* data, int size);
	void appendData(const unsigned short& data);
	void appendData(const float& data);
	void appendData(const hkArray<unsigned char>& data);
	void appendElements(const hkArray<StaticScalar>& data);
	void appendElements(const hkArray<StaticRotation>& data);
	void appendElements(const hkArray<DynamicScalar>& data);
	void appendElements(const hkArray<DynamicRotation>& data);
	void appendValues(const hkArray<StaticScalar>& data);
	void appendValues(const hkArray<StaticRotation>& data);
	void appendRangeMinimums(const hkArray<DynamicScalar>& data);
	void appendRangeSpans(const hkArray<DynamicScalar>& data);
	void appendValues(const hkArray<DynamicScalar>& data, const float* base);
	void appendValues(const hkArray<DynamicRotation>& data, const hkQuaternionf* base);
	static unsigned short quantize16(float value, const Range& range);
	static void quantizeQuaternion(unsigned short* out, const hkQuaternionf& q);

	hkArray<unsigned char>& m_data;
	unsigned int& m_endian;
	const hkaSkeleton*& m_skeleton;
	hkEnum<hkaAnimation::AnimationType, int>& m_type;
};

void hkaQuantizedAnimationBuilder::initialize(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton, const hkArray<hkaQuantizedAnimation::TrackCompressionParams>& transformParamsPerTrack, const hkArray<hkaQuantizedAnimation::TrackCompressionParams>& floatParamsPerTrack)
{
	m_endian = 0;
	m_type = hkaAnimation::HK_QUANTIZED_COMPRESSED_ANIMATION;
	m_skeleton = &skeleton;

	const hkaInterleavedUncompressedAnimation* animation = static_cast<const hkaInterleavedUncompressedAnimation*>(binding.m_animation.val());
	const int numFrames = animation->getNumOriginalFrames();
	const hkUint32 numBones = skeleton.m_bones.getSize();
	const hkUint32 numFloats = skeleton.m_floatSlots.getSize();

	hkArray<StaticScalar> staticTranslations;
	hkArray<StaticScalar> staticScales;
	hkArray<StaticRotation> staticRotations;
	hkArray<StaticScalar> staticFloats;

	hkArray<DynamicScalar> dynamicTranslations;
	hkArray<DynamicScalar> dynamicScales;
	hkArray<DynamicRotation> dynamicRotations;
	hkArray<DynamicScalar> dynamicFloats;

	{
		hkArray<Range> transformRanges(12 * animation->m_numberOfTransformTracks);
		hkArray<Range> floatRanges(animation->m_numberOfFloatTracks);

		const float* transformsBase = reinterpret_cast<const float*>(animation->m_transforms.begin());
		const float* floatsBase = animation->m_floats.begin();
		const float* referencePose = reinterpret_cast<const float*>(skeleton.m_referencePose.begin());

		const int numTransformElements = 12 * animation->m_numberOfTransformTracks;
		for (int i = 0; i < numTransformElements; ++i)
		{
			getRange(transformRanges[i], transformsBase + i, numTransformElements, numFrames);
		}

		const int numFloatElements = animation->m_numberOfFloatTracks;
		for (int i = 0; i < numFloatElements; ++i)
		{
			getRange(floatRanges[i], floatsBase + i, animation->m_numberOfFloatTracks, numFrames);
		}

		for (hkUint16 track = 0; track < animation->m_numberOfTransformTracks; ++track)
		{
			const hkUint16 bone = binding.m_transformTrackToBoneIndices.getSize() > 0 ? (hkUint16)binding.m_transformTrackToBoneIndices[track] : track;
			const hkaQuantizedAnimation::TrackCompressionParams& params = transformParamsPerTrack[track];

			for (hkUint16 i = 0; i < 3; ++i)
			{
				identifyScalarElements(track * 12 + i, bone * 12 + i, transformRanges.begin(), referencePose, params.m_translationTolerance, staticTranslations, dynamicTranslations);
			}
			for (hkUint16 i = 0; i < 3; ++i)
			{
				identifyScalarElements(track * 12 + 8 + i, bone * 12 + 8 + i, transformRanges.begin(), referencePose, params.m_scaleTolerance, staticTranslations, dynamicTranslations);
			}
			identifyRotations(track, bone, transformRanges.begin(), referencePose, params.m_rotationTolerance, staticRotations, dynamicRotations);
		}

		for (hkUint16 i = 0; i < animation->m_numberOfFloatTracks; ++i)
		{
			const hkUint16 slot = (hkUint16)binding.m_floatTrackToFloatSlotIndices[i];
			identifyScalarElements(i, slot, floatRanges.begin(), 0, floatParamsPerTrack[i].m_floatingTolerance, staticFloats, dynamicFloats);
		}
	}

	hkArray<unsigned char> weights(numBones + numFloats, 0);
	for (int i = 0; i < animation->m_numberOfTransformTracks; ++i)
	{
		const int bone = binding.m_transformTrackToBoneIndices.getSize() ? binding.m_transformTrackToBoneIndices[i] : i;
		weights[bone] = 0xff;
	}
	for (int i = 0; i < animation->m_numberOfFloatTracks; ++i)
	{
		const int slot = binding.m_floatTrackToFloatSlotIndices.getSize() > 0 ? binding.m_floatTrackToFloatSlotIndices[i] : i;
		weights[numBones + slot] = 0xff;
	}

	hkaQuantizedAnimation::QuantizedAnimationHeader header;
	header.m_numBones = (hkUint16)numBones;
	header.m_numFloats = (hkUint16)numFloats;
	header.m_numFrames = (hkUint16)numFrames;
	header.m_duration = animation->m_duration;

	header.m_numStaticTranslations = (hkUint16)staticTranslations.getSize();
	header.m_numStaticRotations = (hkUint16)staticRotations.getSize();
	header.m_numStaticScales = (hkUint16)staticScales.getSize();
	header.m_numStaticFloats = (hkUint16)staticFloats.getSize();

	header.m_numDynamicTranslations = (hkUint16)dynamicTranslations.getSize();
	header.m_numDynamicRotations = (hkUint16)dynamicRotations.getSize();
	header.m_numDynamicScales = (hkUint16)dynamicScales.getSize();
	header.m_numDynamicFloats = (hkUint16)dynamicFloats.getSize();

	unsigned int headerSize = sizeof(header) + numBones + numFloats;
	align(headerSize, 2);
	header.m_staticElementsOffset = (hkUint16)headerSize;
	headerSize += (staticTranslations.getSize() + staticScales.getSize() + staticRotations.getSize() + staticFloats.getSize()) * 2;
	align(headerSize, 2);
	header.m_dynamicElementsOffset = (hkUint16)headerSize;
	headerSize += (dynamicTranslations.getSize() + dynamicScales.getSize() + dynamicRotations.getSize() + dynamicFloats.getSize()) * 2;
	align(headerSize, 16);
	header.m_staticValuesOffset = (hkUint16)headerSize;
	headerSize += staticTranslations.getSize() * 4 + staticScales.getSize() * 4 + staticRotations.getSize() * 6;
	align(headerSize, 16);
	headerSize += staticFloats.getSize() * 4;
	align(headerSize, 16);
	header.m_dynamicRangeMinimumsOffset = (hkUint16)headerSize;
	headerSize += dynamicTranslations.getSize() * 4 + dynamicScales.getSize() * 4;
	align(headerSize, 16);
	headerSize += dynamicFloats.getSize() * 4;
	align(headerSize, 16);
	header.m_dynamicRangeSpansOffset = (hkUint16)headerSize;
	headerSize += dynamicTranslations.getSize() * 4 + dynamicScales.getSize() * 4;
	align(headerSize, 16);
	headerSize += dynamicFloats.getSize() * 4;
	align(headerSize, 16);
	header.m_headerSize = (hkUint16)headerSize;
	header.m_frameSize = (hkUint16)(((header.m_numDynamicTranslations + header.m_numDynamicScales + header.m_numDynamicFloats + header.m_numDynamicRotations * 3) * 2 + 15) & ~15);

	m_data.reserve(header.m_headerSize + header.m_frameSize * header.m_numFrames);

	appendData(&header, sizeof(header));
	appendData(weights);
	appendElements(staticTranslations);
	appendElements(staticScales);
	appendElements(staticRotations);
	appendElements(staticFloats);
	appendElements(dynamicTranslations);
	appendElements(dynamicScales);
	appendElements(dynamicRotations);
	appendElements(dynamicFloats);
	align(16);
	appendValues(staticTranslations);
	appendValues(staticScales);
	appendValues(staticRotations);
	align(16);
	appendValues(staticFloats);
	align(16);
	appendRangeMinimums(dynamicTranslations);
	appendRangeMinimums(dynamicScales);
	align(16);
	appendRangeMinimums(dynamicFloats);
	align(16);
	appendRangeSpans(dynamicTranslations);
	appendRangeSpans(dynamicScales);
	align(16);
	appendRangeSpans(dynamicFloats);
	align(16);

	const float* transforms = reinterpret_cast<const float*>(animation->m_transforms.begin());
	const hkQuaternionf* rotations = reinterpret_cast<const hkQuaternionf*>(animation->m_transforms.begin());
	const float* floats = animation->m_floats.begin();

	hkUint32 rotationStride = animation->m_numberOfTransformTracks * 3;
	hkUint32 scalarStride = animation->m_numberOfTransformTracks * 12;
	hkUint32 floatStride = animation->m_numberOfFloatTracks;

	for (hkUint32 frame = 0; frame < (hkUint32)numFrames; ++frame)
	{
		align(16);
		appendValues(dynamicTranslations, transforms + frame * scalarStride);
		appendValues(dynamicScales, transforms + frame * scalarStride);
		appendValues(dynamicRotations, rotations + frame * rotationStride);
		appendValues(dynamicFloats, floats + frame * floatStride);
		align(16);
	}

	align(16);
	align(64);
	int originalSize = animation->getSizeInBytes();
	int compressedSize = m_data.getSize() + sizeof(hkaQuantizedAnimation);
	hkSingleton_hkError_s_instance->sectionBegin(0x1e663ab1, "Compression");

	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, 512);
		ostr << "Original Size " << originalSize;
		hkError::messageReport(-1, reportBuf, "Animation\\Quantized\\hkaQuantizedAnimationCtor.cpp", 396);
	}
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, 512);
		ostr << " Compressed Size " << compressedSize;
		hkError::messageReport(-1, reportBuf, "Animation\\Quantized\\hkaQuantizedAnimationCtor.cpp", 397);
	}
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, 512);
		ostr << "Compression Ratio: " << (float)originalSize / (float)compressedSize << ":1";
		hkError::messageReport(-1, reportBuf, "Animation\\Quantized\\hkaQuantizedAnimationCtor.cpp", 398);
	}
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, 512);
		ostr << "Reference Translations: " << animation->m_transforms.getSize() * 3 - staticTranslations.getSize() - dynamicTranslations.getSize();
		hkError::messageReport(-1, reportBuf, "Animation\\Quantized\\hkaQuantizedAnimationCtor.cpp", 400);
	}
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, 512);
		ostr << "Reference Rotations:    " << animation->m_transforms.getSize() * 3 - dynamicRotations.getSize() - staticRotations.getSize();
		hkError::messageReport(-1, reportBuf, "Animation\\Quantized\\hkaQuantizedAnimationCtor.cpp", 401);
	}
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, 512);
		ostr << "Reference Scales:       " << animation->m_transforms.getSize() * 3 - staticScales.getSize() - dynamicScales.getSize();
		hkError::messageReport(-1, reportBuf, "Animation\\Quantized\\hkaQuantizedAnimationCtor.cpp", 402);
	}
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, 512);
		ostr << "Reference Floats:       " << animation->m_floats.getSize() - dynamicFloats.getSize() - staticFloats.getSize();
		hkError::messageReport(-1, reportBuf, "Animation\\Quantized\\hkaQuantizedAnimationCtor.cpp", 403);
	}
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, 512);
		ostr << "Static Translations:   " << staticTranslations.getSize();
		hkError::messageReport(-1, reportBuf, "Animation\\Quantized\\hkaQuantizedAnimationCtor.cpp", 405);
	}
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, 512);
		ostr << "Static Rotations:      " << staticRotations.getSize();
		hkError::messageReport(-1, reportBuf, "Animation\\Quantized\\hkaQuantizedAnimationCtor.cpp", 406);
	}
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, 512);
		ostr << "Static Scales:         " << staticScales.getSize();
		hkError::messageReport(-1, reportBuf, "Animation\\Quantized\\hkaQuantizedAnimationCtor.cpp", 407);
	}
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, 512);
		ostr << "Static Floats:         " << staticFloats.getSize();
		hkError::messageReport(-1, reportBuf, "Animation\\Quantized\\hkaQuantizedAnimationCtor.cpp", 408);
	}
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, 512);
		ostr << "Dynamic Translations:  " << dynamicTranslations.getSize();
		hkError::messageReport(-1, reportBuf, "Animation\\Quantized\\hkaQuantizedAnimationCtor.cpp", 410);
	}
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, 512);
		ostr << "Dynamic Rotations:     " << dynamicRotations.getSize();
		hkError::messageReport(-1, reportBuf, "Animation\\Quantized\\hkaQuantizedAnimationCtor.cpp", 411);
	}
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, 512);
		ostr << "Dynamic Scales:        " << dynamicScales.getSize();
		hkError::messageReport(-1, reportBuf, "Animation\\Quantized\\hkaQuantizedAnimationCtor.cpp", 412);
	}
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, 512);
		ostr << "Dynamic Floats:        " << dynamicFloats.getSize();
		hkError::messageReport(-1, reportBuf, "Animation\\Quantized\\hkaQuantizedAnimationCtor.cpp", 413);
	}

	hkSingleton_hkError_s_instance->sectionEnd();
}

// @f4-second-body 0x1416550a0
void __cdecl hkString::memCpy(void* dst, const void* src, int n)
{
	memcpy(dst, src, static_cast<unsigned int>(n));
}

// @f4-second-body 0x141fa9ef0
void hkaQuantizedAnimationBuilder::align(unsigned int& numInOut, int size)
{
	numInOut = (numInOut + (size - 1)) & ~(size - 1);
}

// @f4-second-body 0x141fa9fa0
void hkaQuantizedAnimationBuilder::appendData(const void* data, int size)
{
	align(size);
	m_data.setSize(m_data.getSize() + size);
	hkString::memCpy(m_data.end() - size, data, size);
}

// @f4-second-body 0x141faa0c0
void hkaQuantizedAnimationBuilder::appendData(const hkArray<unsigned char>& data)
{
	for (int i = 0; i < data.getSize(); ++i)
	{
		m_data.pushBack(data[i]);
	}
}

// @f4-second-body 0x141faa160
void hkaQuantizedAnimationBuilder::appendElements(const hkArray<StaticScalar>& data)
{
	align(2);
	for (int i = 0; i < data.getSize(); ++i)
	{
		appendData(data[i].m_boneElement);
	}
}

// @f4-second-body 0x141faa240
void hkaQuantizedAnimationBuilder::appendElements(const hkArray<DynamicScalar>& data)
{
	align(2);
	for (int i = 0; i < data.getSize(); ++i)
	{
		appendData(data[i].m_boneElement);
	}
}

// @f4-second-body 0x141faa320
void hkaQuantizedAnimationBuilder::appendValues(const hkArray<StaticScalar>& data)
{
	align(4);
	for (int i = 0; i < data.getSize(); ++i)
	{
		float val = data[i].m_value.getReal();
		appendData(val);
	}
}

// @f4-second-body 0x141faa410
void hkaQuantizedAnimationBuilder::appendRangeMinimums(const hkArray<DynamicScalar>& data)
{
	align(4);
	for (int i = 0; i < data.getSize(); ++i)
	{
		float val = data[i].m_range.m_minimum.getReal();
		appendData(val);
	}
}

// @f4-second-body 0x141faa480
void hkaQuantizedAnimationBuilder::appendRangeSpans(const hkArray<DynamicScalar>& data)
{
	align(4);
	hkSimdFloat32 invMax = hkSimdFloat32::fromFloat(1.0f / 65535.0f);
	for (int i = 0; i < data.getSize(); ++i)
	{
		hkSimdFloat32 span = data[i].m_range.m_span * invMax;
		float val = span.getReal();
		appendData(val);
	}
}

// @f4-second-body 0x141faa520
void hkaQuantizedAnimationBuilder::appendValues(const hkArray<DynamicScalar>& data, const float* base)
{
	for (int i = 0; i < data.getSize(); ++i)
	{
		const DynamicScalar& element = data[i];
		unsigned short q = quantize16(base[element.m_trackElement], element.m_range);
		appendData(q);
	}
}
