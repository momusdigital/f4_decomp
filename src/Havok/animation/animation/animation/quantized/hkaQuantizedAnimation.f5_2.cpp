// Functions of Havok/animation/animation/animation/quantized/hkaQuantizedAnimation in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaQuantizedAnimation
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141fac8b0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:219
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
// hkaQuantizedAnimation::sampleFullPose  // src: PC_PDB_2019 0x141fac8b0
// Written after the Havok 2014.1.0 SDK: the declaration, the private helpers and the header struct are in
// Animation/Animation/Animation/Quantized/hkaQuantizedAnimation.h (and .inl); the file that holds the body is not
// shipped, so the body follows the SDK's own compiled hkaAnimation.lib (statement order, calls and variable names of
// its debug build).
// Samples one pose of a quantized animation from the frame data of two neighbouring frames: for each of the two frames
// that the interpolation delta needs, it picks the output (or scratch) buffers, fills them with the reference pose,
// and overwrites it with the animation's static and dynamic translations, scales, rotations and floats; when delta lies
// strictly between the two frames it blends the two scratch poses into the output. It finally writes the per-bone and
// per-float weights (1 where the header's weight byte is non-zero, else 0).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaQuantizedAnimation   // this unit's float comparison mask table, as the shared header asks
#define HKMASKALIGN_SPECIAL_MEMBERS   // the table is 16-byte aligned, as the SDK declares it

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h and .inl, Common/Base/Thread/Thread/hkThreadLocalData.h
// (Win32); a private stand-in of the monitor stream until include/ has the class (the shared header has the
// thread-local slot class). The thread-local slot of the monitor stream is a placeholder global.
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;   // hkMonitorStream__m_instance

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h (the members used)
class hkMonitorStream
{
	public:

		static hkMonitorStream* getInstancePtr()
		{
			return hkMonitorStream_m_instance.getData();
		}

		__forceinline char* getEnd() { return m_end; }
		__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
		__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
		__forceinline void setEnd(char* ptr) { m_end = ptr; }

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct TimerCommand : public Command
		{
			__forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }

			hkUint32 m_time0;
			hkUint32 m_time1;
		};

		char* m_start;
		char* m_end;
		char* m_capacity;
		char* m_capacityMinus16;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl (HK_TIMER_INTERN, a macro there, written as a function)
// HK_TIMER_INTERN: appends a timer command (command letter, then name) stamped with the time stamp counter, when the
// stream has room for it.
inline void hkTimerIntern(hkMonitorStream& stream, const char* commandAndName)
{
	if (stream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
		h->m_commandAndMonitor = commandAndName;
		h->setTime();
		stream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl (hkTimeFunctionHelper)
// Ends the timer of a HK_TIME_CODE_BLOCK when it goes out of scope.
class hkTimeFunctionHelper
{
	public:

		__forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
		__forceinline ~hkTimeFunctionHelper() { hkTimerIntern(*m_streamPtr, "Et"); }

		hkMonitorStream* m_streamPtr;
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Playback/Utilities/hkaBlender.h (the two overloads used)
namespace hkaBlender
{
	enum BLEND_MODE
	{
		NORMAL = 0,
		ADDITIVE = 1,
		SUBTRACTIVE = -1
	};

	enum ROTATION_MODE
	{
		LERP = 0,
		SLERP = 1
	};

	void blend(hkReal* __restrict dstOut, const hkReal* __restrict srcL, const hkReal* __restrict srcR, const hkSimdReal& alpha, int n, BLEND_MODE blendMode);
	void blend(hkQsTransform* __restrict dstOut, const hkQsTransform* __restrict srcL, const hkQsTransform* __restrict srcR, const hkSimdReal& alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode);
}

// src: Havok 2014.1.0 SDK, Animation/Animation/Playback/Utilities/hkaSampleAndCombineUtils.h (the one function used)
class hkaSampleAndCombineUtils
{
	public:

		static void copyReferencePose(hkQsTransform* transformsOut, hkReal* floatsOut, const hkQsTransform* referenceTransforms, hkUint32 numTransforms, const hkReal* referenceFloats, hkUint32 numFloats);
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/Quantized/hkaQuantizedAnimation.h (the static members used,
// and the private header struct); a private stand-in until include/ has the class (the PDB's layout is not needed:
// only static members are used)
class hkaQuantizedAnimation
{
	public:

		static void sampleFullPose(const hkUint8* headerData, const hkUint8* frameData0, const hkUint8* frameData1,
									int numBones, int numFloats,
									hkQsTransform* bonesOut, hkReal* floatsOut,
									hkReal* boneWeightsOut, hkReal* floatWeightsOut,
									const hkQsTransform* referencePose, const hkReal* referenceFloats,
									hkQsTransform* bonesScratch0, hkQsTransform* bonesScratch1,
									hkReal* floatsScratch0, hkReal* floatsScratch1,
									hkReal delta, bool useSlerp = true, hkReal frameSteppingTolerance = 1.0e-3f);

	private:

		static void sampleStaticScalars(hkReal* poseOut, int numPoseOut, const hkUint16* elements, const hkFloat32* values, int n);
		static void sampleDynamicScalars(hkReal* poseOut, int numPoseOut, const hkUint16* elements, const hkFloat32* minimums, const hkFloat32* spans, const hkUint16* values, int n);
		static void sampleRotations(hkQuaternion* poseOut, int numPoseOut, const hkUint16* elements, const hkUint16* values, int n);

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
};

void hkaQuantizedAnimation::sampleFullPose(const hkUint8* headerData, const hkUint8* frameData0, const hkUint8* frameData1,
											int numBones, int numFloats,
											hkQsTransform* bonesOut, hkReal* floatsOut,
											hkReal* boneWeightsOut, hkReal* floatWeightsOut,
											const hkQsTransform* referencePose, const hkReal* referenceFloats,
											hkQsTransform* bonesScratch0, hkQsTransform* bonesScratch1,
											hkReal* floatsScratch0, hkReal* floatsScratch1,
											hkReal delta, bool useSlerp, hkReal frameSteppingTolerance)
{
	// HK_TIME_CODE_BLOCK("TtQuantizedSampleFullPose", HK_NULL)
	hkMonitorStream* timerStreamPtr = hkMonitorStream::getInstancePtr();
	hkTimerIntern(*timerStreamPtr, "TtQuantizedSampleFullPose");
	hkTimeFunctionHelper timerHelper(timerStreamPtr);

	const hkReal deltaSmall = frameSteppingTolerance;
	const hkReal deltaBig = 1.0f - frameSteppingTolerance;

	const hkUint8* frameData[2] = { frameData0, frameData1 };

	const QuantizedAnimationHeader* header = reinterpret_cast<const QuantizedAnimationHeader*>(headerData);

	for (int whichFrame = 0; whichFrame < 2; whichFrame++)
	{
		hkUint32 currentFrame;
		hkReal* scalarBase;
		hkQuaternion* quaternionBase;
		hkReal* floatBase;

		if (whichFrame == 0)
		{
			if (delta <= deltaSmall)
			{
				hkaSampleAndCombineUtils::copyReferencePose(bonesOut, floatsOut, referencePose, numBones, referenceFloats, numFloats);
				currentFrame = 0;
				scalarBase = &bonesOut->m_translation(0);
				quaternionBase = reinterpret_cast<hkQuaternion*>(bonesOut);
				floatBase = floatsOut;
			}
			else if (delta >= deltaBig)
			{
				continue;
			}
			else
			{
				hkaSampleAndCombineUtils::copyReferencePose(bonesScratch0, floatsScratch0, referencePose, numBones, referenceFloats, numFloats);
				currentFrame = 0;
				scalarBase = &bonesScratch0->m_translation(0);
				quaternionBase = reinterpret_cast<hkQuaternion*>(bonesScratch0);
				floatBase = floatsScratch0;
			}
		}
		else
		{
			if (delta <= deltaSmall)
			{
				continue;
			}
			else if (delta >= deltaBig)
			{
				hkaSampleAndCombineUtils::copyReferencePose(bonesOut, floatsOut, referencePose, numBones, referenceFloats, numFloats);
				currentFrame = 1;
				scalarBase = &bonesOut->m_translation(0);
				quaternionBase = reinterpret_cast<hkQuaternion*>(bonesOut);
				floatBase = floatsOut;
			}
			else
			{
				hkaSampleAndCombineUtils::copyReferencePose(bonesScratch1, floatsScratch1, referencePose, numBones, referenceFloats, numFloats);
				currentFrame = 1;
				scalarBase = &bonesScratch1->m_translation(0);
				quaternionBase = reinterpret_cast<hkQuaternion*>(bonesScratch1);
				floatBase = floatsScratch1;
			}
		}

		const int numBoneScalars = numBones * 12;
		const int numBoneRealsPerRotation = numBones * 3;

		// Static elements
		int elementsOffset = header->m_staticElementsOffset;
		int valuesOffset = header->m_staticValuesOffset;

		const hkUint16* elements = reinterpret_cast<const hkUint16*>(headerData + elementsOffset);

		const int numStaticScalars = header->m_numStaticTranslations + header->m_numStaticScales;
		sampleStaticScalars(scalarBase, numBoneScalars, elements, reinterpret_cast<const hkFloat32*>(headerData + valuesOffset), numStaticScalars);

		elementsOffset += numStaticScalars * sizeof(hkUint16);
		valuesOffset += numStaticScalars * sizeof(hkFloat32);

		elements = reinterpret_cast<const hkUint16*>(headerData + elementsOffset);

		sampleRotations(quaternionBase, numBoneRealsPerRotation, elements, reinterpret_cast<const hkUint16*>(headerData + valuesOffset), header->m_numStaticRotations);

		elementsOffset += header->m_numStaticRotations * sizeof(hkUint16);
		valuesOffset += header->m_numStaticRotations * 3 * sizeof(hkUint16);

		valuesOffset = HK_NEXT_MULTIPLE_OF(16, valuesOffset);

		elements = reinterpret_cast<const hkUint16*>(headerData + elementsOffset);

		sampleStaticScalars(floatBase, numFloats, elements, reinterpret_cast<const hkFloat32*>(headerData + valuesOffset), header->m_numStaticFloats);

		// Dynamic elements
		elementsOffset = header->m_dynamicElementsOffset;
		valuesOffset = 0;
		int minimumsOffset = header->m_dynamicRangeMinimumsOffset;
		int spansOffset = header->m_dynamicRangeSpansOffset;

		elements = reinterpret_cast<const hkUint16*>(headerData + elementsOffset);
		const hkUint16* values = reinterpret_cast<const hkUint16*>(frameData[currentFrame] + valuesOffset);
		const hkFloat32* minimums = reinterpret_cast<const hkFloat32*>(headerData + minimumsOffset);
		const hkFloat32* spans = reinterpret_cast<const hkFloat32*>(headerData + spansOffset);

		const int numDynamicScalars = header->m_numDynamicTranslations + header->m_numDynamicScales;
		sampleDynamicScalars(scalarBase, numBoneScalars, elements, minimums, spans, values, numDynamicScalars);

		const int offsetShort = numDynamicScalars * sizeof(hkUint16);
		const int offsetReal = numDynamicScalars * sizeof(hkFloat32);

		elementsOffset += offsetShort;
		valuesOffset += offsetShort;
		minimumsOffset += offsetReal;
		spansOffset += offsetReal;

		elements = reinterpret_cast<const hkUint16*>(headerData + elementsOffset);
		values = reinterpret_cast<const hkUint16*>(frameData[currentFrame] + valuesOffset);

		sampleRotations(quaternionBase, numBoneRealsPerRotation, elements, values, header->m_numDynamicRotations);

		const int rotationOffsetShort = header->m_numDynamicRotations * sizeof(hkUint16);
		elementsOffset += rotationOffsetShort;
		valuesOffset += rotationOffsetShort * 3;

		minimumsOffset = HK_NEXT_MULTIPLE_OF(16, minimumsOffset);
		spansOffset = HK_NEXT_MULTIPLE_OF(16, spansOffset);

		minimums = reinterpret_cast<const hkFloat32*>(headerData + minimumsOffset);
		spans = reinterpret_cast<const hkFloat32*>(headerData + spansOffset);

		elements = reinterpret_cast<const hkUint16*>(headerData + elementsOffset);
		values = reinterpret_cast<const hkUint16*>(frameData[currentFrame] + valuesOffset);

		sampleDynamicScalars(floatBase, numFloats, elements, minimums, spans, values, header->m_numDynamicFloats);
	}

	// Blend the two frames when delta lies strictly between them
	if (delta > deltaSmall && delta < deltaBig)
	{
		const hkSimdReal deltaSr = hkSimdReal::fromFloat(delta);

		hkaBlender::blend(bonesOut, bonesScratch0, bonesScratch1, deltaSr, numBones, hkaBlender::NORMAL, useSlerp ? hkaBlender::SLERP : hkaBlender::LERP);
		hkaBlender::blend(floatsOut, floatsScratch0, floatsScratch1, deltaSr, numFloats, hkaBlender::NORMAL);
	}

	// The weights: one where the header's weight byte is non-zero, else zero
	const hkUint8* boneWeight = headerData + sizeof(QuantizedAnimationHeader);

	const hkVector4 one = hkVector4::getConstant<HK_QUADREAL_1>();
	hkVector4 zero;
	zero.setZero();

	int i = 0;
	for (i = 0; i < numBones - 4; i += 4)
	{
		hkIntVector iv;
		iv.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(boneWeight + i));
		iv.setSplit8To32(iv);
		hkVector4 fv;
		fv.setSelect(iv.equalZeroS32(), zero, one);
		fv.store<4, HK_IO_NATIVE_ALIGNED>(&boneWeightsOut[i]);
	}
	{
		hkIntVector iv;
		iv.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(boneWeight + i));
		iv.setSplit8To32(iv);
		hkVector4 fv;
		fv.setSelect(iv.equalZeroS32(), zero, one);
		for (int c = 0; i < numBones; c++, i++)
		{
			fv.getComponent(c).store<1, HK_IO_NATIVE_ALIGNED>(&boneWeightsOut[i]);
		}
	}

	boneWeight = boneWeight + numBones;

	for (i = 0; i < numFloats - 4; i += 4)
	{
		hkIntVector iv;
		iv.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(boneWeight + i));
		iv.setSplit8To32(iv);
		hkVector4 fv;
		fv.setSelect(iv.equalZeroS32(), zero, one);
		fv.store<4, HK_IO_NATIVE_ALIGNED>(&floatWeightsOut[i]);
	}
	{
		hkIntVector iv;
		iv.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(boneWeight + i));
		iv.setSplit8To32(iv);
		hkVector4 fv;
		fv.setSelect(iv.equalZeroS32(), zero, one);
		for (int c = 0; i < numFloats; c++, i++)
		{
			fv.getComponent(c).store<1, HK_IO_NATIVE_ALIGNED>(&floatWeightsOut[i]);
		}
	}
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
