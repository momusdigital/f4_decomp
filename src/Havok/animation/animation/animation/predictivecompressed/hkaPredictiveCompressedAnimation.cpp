// Functions of Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <Windows.h>
#include <windows.h>
#include "shared/hkFixedArray.h"
#include "types/hkaAnimatedReferenceFrame.h"
#include "types/hkaAnimation.h"

// @f4 0x142016290  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:25
struct FloatData
{
    float f00;
    float f04;
    float f08;
    float f0c;
    uint64_t f10;
    float f18;
    float f1c;
};

FloatData* hkaPredictiveCompressedAnimation_TrackCompressionParams_ctor(FloatData* data)
{
    data->f00 = 0.0001f;
    data->f04 = 0.0001f;
    data->f08 = 0.0001f;
    data->f0c = 0.0001f;
    *&data->f10 = 0x38d1b717;
    data->f18 = 0.0001f;
    data->f1c = 0.0001f;
    return data;
}

// @f4 0x1420162d0  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:29
namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_ctor {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};
template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    __forceinline void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        new (m_data + m_size) T(t);
        m_size++;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkaPredictiveCompressedAnimation {
public:
    struct TrackCompressionParams {
        TrackCompressionParams();
        float m_staticTranslationTolerance;
        float m_staticRotationTolerance;
        float m_staticScaleTolerance;
        float m_staticFloatTolerance;
        float m_dynamicTranslationTolerance;
        float m_dynamicRotationTolerance;
        float m_dynamicScaleTolerance;
        float m_dynamicFloatTolerance;
    };
    struct CompressionParams {
        CompressionParams();
        hkArray<TrackCompressionParams> m_parameterPalette;     // 00
        hkArray<unsigned int> m_trackIndexToPaletteIndex;       // 10
        hkArray<unsigned int> m_floatTrackIndexToPaletteIndex;  // 20
    };
};

// src: PC_PDB_2019 0x1420162d0
hkaPredictiveCompressedAnimation::CompressionParams::CompressionParams() {
    m_parameterPalette.pushBack(TrackCompressionParams());
}
}   // namespace ns_hkaPredictiveCompressedAnimation_CompressionParams_ctor

// @f4 0x142016990  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:1023
// Empty stub: returns immediately without touching any state.
void hkaPredictiveCompressedAnimation_sampleIndividualTransformTracks() {
}

// @f4 0x1420169a0  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:1019
// Empty stub: returns immediately without touching any state.
void hkaPredictiveCompressedAnimation_sampleIndividualFloatTracks() {
}

// @f4 0x1420169b0  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:1027
namespace ns_hkaPredictiveCompressedAnimation_getNumOriginalFrames {
// hkaPredictiveCompressedAnimation::getNumOriginalFrames - returns the number
// of original frames stored in m_numFrames at offset 0xa4.
// src: PC_PDB_2019 0x1420169b0
struct hkaPredictiveCompressedAnimation {
    char m_padding[0xa4];
    int m_numFrames;
};

int hkaPredictiveCompressedAnimation_getNumOriginalFrames(const hkaPredictiveCompressedAnimation* anim)
{
    return anim->m_numFrames;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_getNumOriginalFrames

// @f4 0x1420169c0  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:849
// Fixed result: always reports four.
int hkaPredictiveCompressedAnimation_getNumDataChunks()
{
    return 4;
}

// @f4 0x1420169d0  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:863
namespace ns_hkaPredictiveCompressedAnimation_getDataChunks {
struct Object;
struct hkaPredictiveCompressedAnimation;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    int m38; // +0x38
};

struct hkaPredictiveCompressedAnimation
{
    uint8_t pad0[0x38];
    void* m_compressedData_m_data; // +0x38
    uint8_t pad40[0x8];
    void* m_intData_m_data; // +0x48
    int m_intData_m_size; // +0x50
    uint8_t pad54[0x2c];
    void* m_floatData_m_data; // +0x80
    int m_floatData_m_size; // +0x88
};

void hkaPredictiveCompressedAnimation_getCompressedDataOffset(void*, void*, void*, void*);

int hkaPredictiveCompressedAnimation_getDataChunks(hkaPredictiveCompressedAnimation* apArg1, void* frame, void* delta, Object* apArg4)
{
    int tmp;
    int tmp2;
    apArg4->m0 = apArg1;
    apArg4->m8 = 0xc0;
    hkaPredictiveCompressedAnimation_getCompressedDataOffset(apArg1, frame, &tmp2, &tmp);
    apArg4->m10 = ((uint8_t*)apArg1->m_compressedData_m_data + ((unsigned __int64)(unsigned int)tmp2));
    apArg4->m18 = tmp - tmp2;
    void* value = 0;
    if (apArg1->m_intData_m_size != 0)
    {
        value = apArg1->m_intData_m_data;
    }
    int value2 = apArg1->m_intData_m_size;
    apArg4->m20 = value;
    apArg4->m28 = value2 + value2;
    void* value3 = 0;
    if (apArg1->m_floatData_m_size != 0)
    {
        value3 = apArg1->m_floatData_m_data;
    }
    int value4 = apArg1->m_floatData_m_size * 4;
    apArg4->m30 = value3;
    apArg4->m38 = value4;
    return value4;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_getDataChunks

// @f4 0x142016a60  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:874
namespace ns_hkaPredictiveCompressedAnimation_getMaxSizeOfCombinedDataChunks {
// Havok's dynamic array: a block, its element count and its capacity.
template <class T>
struct hkArray
{
    T* m_pData;                      // 0x00
    int m_iSize;                     // 0x08
    int m_iCapacity;                 // 0x0c
};

// src: PC_PDB_2019 0x142016a60 (Havok/Animation/Animation/Animation/Compressed/hkaPredictiveCompressedAnimation.cpp)
class hkaSkeleton;
class hkaPredictiveCompressedAnimation
{
public:
    virtual int getMaxSizeOfCombinedDataChunks() const;

    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    uint64_t m_extractedMotion_m_pntr;                  // 0x20
    uint64_t m_annotationTracks_m_data;                  // 0x28
    uint64_t unk30;                  // 0x30
    hkArray<uint8_t> m_compressedData;   // 0x38
    hkArray<uint16_t> m_intData;         // 0x48
    int m_intArrayOffsets[9];            // 0x58
    int unk7C;                           // 0x7c
    hkArray<float> m_floatData;          // 0x80
    int m_floatArrayOffsets[3];          // 0x90
    int m_numBones;                      // 0x9c
    int m_numFloatSlots;                 // 0xa0
    int m_numFrames;                     // 0xa4
    int m_firstFloatBlockScaleAndOffsetIndex;   // 0xa8
    int unkAC;                           // 0xac
    const hkaSkeleton* m_pSkeleton;             // 0xb0
    int m_maxCompressedBytesPerFrame;    // 0xb8
};

// Every block of the combined chunk data is padded to sixteen bytes; the fixed
// header comes on top.
int hkaPredictiveCompressedAnimation::getMaxSizeOfCombinedDataChunks() const
{
    size_t uiSize = (m_maxCompressedBytesPerFrame + 0x1F) & ~(size_t)0xF;
    uiSize += (m_floatData.m_iSize * sizeof(float) + 0xF) & ~(size_t)0xF;
    uiSize += (m_intData.m_iSize * sizeof(uint16_t) + 0xF) & ~(size_t)0xF;
    return (int)(uiSize + 0xC0);
}
}   // namespace ns_hkaPredictiveCompressedAnimation_getMaxSizeOfCombinedDataChunks

// @f4 0x142016ab0  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:884
namespace ns_hkaPredictiveCompressedAnimation_getMaxDecompressionTempBytes {
struct hkaSkeleton {
    char m_padding0[0x30];
    int m_boneCount;
    char m_padding1[0x2c];
    int m_floatSlotCount;
};

struct hkQsTransform {
    float m_translation[4];
    float m_rotation[4];
    float m_scale[4];
};

class hkaPredictiveCompressedAnimation {
public:
    virtual int getMaxDecompressionTempBytes() const;

    char m_padding[0xa8];
    const hkaSkeleton* m_skeleton;
    int m_maxCompressedBytesPerFrame;
};

// src: PC_PDB_2019 0x142016ab0
int hkaPredictiveCompressedAnimation::getMaxDecompressionTempBytes() const
{
    const int boneCount = (m_skeleton->m_boneCount + 3) & ~3;
    const int floatSlotCount = (m_skeleton->m_floatSlotCount + 3) & ~3;

    const int scales = boneCount + (boneCount + 8) * 2;
    const int transforms = floatSlotCount + scales * 4;
    const int tempBytes = ((floatSlotCount + 15) & ~15) + transforms * 4 + ((boneCount + 15) & ~15);
    return static_cast<int>(tempBytes + 2 * boneCount * sizeof(hkQsTransform));
}
}   // namespace ns_hkaPredictiveCompressedAnimation_getMaxDecompressionTempBytes

// @f4 0x142016b10  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:1051
// Constant affirmative answer for the interior-cell world location query.
bool hkaPredictiveCompressedAnimation_requiresSkeleton()
{
    return true;
}

// @f4 0x142016b20  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:1056
namespace ns_hkaPredictiveCompressedAnimation_getSkeleton {
struct hkaPredictiveCompressedAnimation;

class hkaSkeleton;
struct hkaPredictiveCompressedAnimation
{
    uint8_t pad0[0xb0];
    hkaSkeleton* m_skeleton; // +0xb0
};


const hkaSkeleton* hkaPredictiveCompressedAnimation_getSkeleton(const hkaPredictiveCompressedAnimation* apArg1)
{
    return apArg1->m_skeleton;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_getSkeleton

// @f4 0x142016b30  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:1061
namespace ns_hkaPredictiveCompressedAnimation_setSkeleton {
struct hkaPredictiveCompressedAnimation;

class hkaSkeleton;
struct hkaPredictiveCompressedAnimation
{
    uint8_t pad0[0xb0];
    void* m_skeleton; // +0xb0
};


void hkaPredictiveCompressedAnimation_setSkeleton(hkaPredictiveCompressedAnimation* apArg1, void* skeleton)
{
    apArg1->m_skeleton = skeleton;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_setSkeleton

// @f4 0x142016b40  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:854
namespace ns_hkaPredictiveCompressedAnimation_recoverChunkData {
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;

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
			template <class T>
			inline void getArray(hkArray<T>& a) const
			{
				a.setDataUserFree((T*)(m_data), m_size / sizeof(T), m_size / sizeof(T));
			}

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
		void recoverChunkData(const DataChunk* chunks, int numChunks);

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
		const class hkaSkeleton* m_skeleton;
		hkInt32 m_maxCompressedBytesPerFrame;
};

// src: PC_PDB_2019 0x142016b40
void hkaPredictiveCompressedAnimation::recoverChunkData(const DataChunk* ch, int numChunks)
{
	ch[1].getArray(m_compressedData);
	ch[2].getArray(m_intData);
	ch[3].getArray(m_floatData);
}
}   // namespace ns_hkaPredictiveCompressedAnimation_recoverChunkData

// @f4 0x142016bb0  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:1032
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaPredictiveCompressedAnimation_sampleFullPose {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkaAnnotationTrack;
class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
	const char* m_name;                                        // 10 (hkStringPtr)
	hkArray<hkInt16, hkContainerHeapAllocator> m_parentIndices;  // 18
	hkArray<hkaBone, hkContainerHeapAllocator> m_bones;          // 28
	hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;  // 38
	hkArray<hkReal, hkContainerHeapAllocator> m_referenceFloats;       // 48
};

class hkaAnimation : public hkReferencedObject
{
public:
	virtual void sampleTracks(hkReal time, hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const = 0;  // 20
	virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut,
		hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const;   // 28
	virtual void sampleIndividualTransformTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks,
		hkQsTransformf* transformOut) const;   // 30
	virtual void sampleIndividualFloatTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks,
		hkReal* out) const;   // 38
	virtual int getSizeInBytes() const = 0;         // 40
	virtual int getNumOriginalFrames() const = 0;   // 48

	// The SDK declares this HK_FORCE_INLINE; the game inlines it here (an out-of-line copy exists in another unit).
	__forceinline void getFrameAndDelta(hkReal time, hkUint32& frameOut, hkReal& deltaOut) const;

	enum AnimationType { HK_UNKNOWN_ANIMATION = 0 };
	hkEnum<AnimationType, hkInt32> m_type;   // 10
	hkReal m_duration;                  // 14
	int m_numberOfTransformTracks;      // 18
	int m_numberOfFloatTracks;          // 1C
	hkRefPtr<hkaAnimatedReferenceFrame> m_extractedMotion;   // 20
	hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;   // 28
};

__forceinline void hkaAnimation::getFrameAndDelta(hkReal time, hkUint32& frameOut, hkReal& deltaOut) const
{
	const hkUint32 maxFrameIndex = getNumOriginalFrames() - 1;

	const hkSimdReal t = hkSimdReal::fromFloat(time);
	const hkSimdReal duration = hkSimdReal::fromFloat(m_duration);
	hkSimdReal maxFrame; maxFrame.setFromInt32(maxFrameIndex);
	hkSimdReal frameFloat = (t / duration) * maxFrame;
	frameFloat.zeroIfFalse(duration.greaterZero());
	hkSimdReal frameFloor; frameFloor.setFloor(frameFloat);
	hkInt32 frame; frameFloor.storeSaturateInt32(&frame);
	frameOut = frame;

	if (frameOut > maxFrameIndex - 1)
	{
		frameOut = maxFrameIndex - 1;
		deltaOut = 1.0f;
	}
	else
	{
		hkSimdReal delta; delta.setClampedZeroOne(frameFloat - frameFloor);
		deltaOut = delta.getReal();
	}
}

class hkaPredictiveCompressedAnimation : public hkaAnimation
{
public:
	void sampleFullPose(hkQsTransformf* bonesOut, hkReal* floatsOut, hkReal time) const;
	void sampleFullPose(hkUint32 frameIndex, hkReal frameDelta, const hkUint8* compressedData,
		const hkQsTransformf* refBones, const hkReal* refFloats, int numBones, int numFloats,
		hkQsTransformf* bonesOut, hkReal* floatsOut, hkUint8* boneWeightsInOut, hkUint8* floatWeightsInOut) const;

	hkArray<hkUint8, hkContainerHeapAllocator> m_compressedData;   // 38
	hkArray<hkUint16, hkContainerHeapAllocator> m_intData;         // 48
	int m_intArrayOffsets[9];                                      // 58
	hkArray<hkReal, hkContainerHeapAllocator> m_floatData;         // 80
	int m_floatArrayOffsets[3];                                    // 90
	int m_numBones;                                                // 9C
	int m_numFloatSlots;                                           // A0
	int m_numFrames;                                               // A4
	int m_firstFloatBlockScaleAndOffsetIndex;                      // A8
	const hkaSkeleton* m_skeleton;                                 // B0
	int m_maxCompressedBytesPerFrame;                              // B8
};

// src: PC_PDB_2019 0x142016bb0
void hkaPredictiveCompressedAnimation::sampleFullPose(hkQsTransformf* bonesOut, hkReal* floatsOut, hkReal time) const
{
	hkUint32 frameIndex;
	hkReal frameDelta;
	getFrameAndDelta(time, frameIndex, frameDelta);

	sampleFullPose(frameIndex, frameDelta, 0, m_skeleton->m_referencePose.begin(),
		m_skeleton->m_referenceFloats.begin(), m_numBones, m_numFloatSlots, bonesOut, floatsOut, 0, 0);
}
}   // namespace ns_hkaPredictiveCompressedAnimation_sampleFullPose
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x142019520  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:1046
struct Layout {
    uint8_t unk00[0x40];
    uint32_t field40;
    uint8_t unk44[0x0c];
    uint32_t field50;
    uint8_t unk54[0x34];
    uint32_t field88;
};

uint32_t hkaPredictiveCompressedAnimation_getSizeInBytes(const Layout* self)
{
    uint32_t a = self->field50;
    uint32_t b = self->field88;
    uint64_t r8 = (uint64_t)b + 0x30;
    r8 = a + r8 * 2;
    uint32_t d = self->field40;
    return (uint32_t)(d + r8 * 2);
}

// @f4 0x142019980  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:291
namespace ns_hkaPredictiveCompressedAnimation_getCompressedDataOffset {
struct OffsetPair { unsigned short low,high; };
class hkaPredictiveCompressedAnimation:public hkaAnimation {
public:
 hkArray<unsigned char,hkContainerHeapAllocator> m_compressedData;
 hkArray<unsigned short,hkContainerHeapAllocator> m_intData;
 int m_intArrayOffsets[9];
 void getCompressedDataOffset(unsigned int frame,unsigned int& start,unsigned int& end) const;
 template<class Index> unsigned int readOffset(Index index) const {
  const OffsetPair* pairs=reinterpret_cast<const OffsetPair*>(m_intData.begin()+m_intArrayOffsets[0]);
  return (static_cast<unsigned int>(pairs[index].high)<<16) | pairs[index].low;
 }
};
// src: PC_PDB_2019 0x142019980
void hkaPredictiveCompressedAnimation::getCompressedDataOffset(unsigned int frame,unsigned int& start,unsigned int& end) const {
 start=0;
 unsigned int block=frame/15;
 if(block) start=readOffset(static_cast<int>(block-1));
 end=readOffset(block);
}
}   // namespace ns_hkaPredictiveCompressedAnimation_getCompressedDataOffset

// @f4 0x142019a80  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:70
// src: PC_PDB_2019 0x142019a80
void applyWeights(uint16_t** bitmap, uint8_t* weights, int n)
{
    if (!weights)
        return;

    int remaining = n;
    uint8_t* w = weights;
    uint16_t** bp = bitmap;
    int64_t offset = 0;
    int64_t total = n;

    if (n <= 0)
        return;

    while (true) {
        uint16_t* bitsPtr = *bp;
        int bits = *bitsPtr;
        *bp = bitsPtr + 1;

        int count = (remaining < 16) ? remaining : 16;

        uint8_t* p = w + offset;
        for (int i = 0; i < count; i++) {
            uint8_t bit = static_cast<uint8_t>(bits & 1);
            bits >>= 1;
            p[i] &= static_cast<uint8_t>(-(int8_t)bit);
        }

        offset += 16;
        remaining -= 16;
        if (offset >= total)
            break;
    }
}

// @f4 0x142019bc0  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:168
namespace ns_expandParams {
// src: Havok (hkSimdFloat32)
class hkSimdFloat32
{
public:
    void store1(float* p) const { _mm_store_ss(p, m_real); }

    __m128 m_real;
};


// src: PC_PDB_2019 0x142019bc0 (hkaPredictiveCompressedAnimation.cpp)
void expandParams(unsigned short& fixed, hkVector4f& scale, hkVector4f& offset, const float*& scalePtr, const float*& offsetPtr,
                  const hkSimdFloat32& fixedScale, const hkSimdFloat32& fixedOffset)
{
    __declspec(align(16)) float fscale[4];
    __declspec(align(16)) float foffset[4];
    for (int i = 0; i < 4; i++)
    {
        if (fixed & 1)
        {
            fixedScale.store1(&fscale[i]);
            fixedOffset.store1(&foffset[i]);
        }
        else
        {
            fscale[i] = *scalePtr++;
            foffset[i] = *offsetPtr++;
        }
        fixed >>= 1;
    }
    scale.load4(fscale);
    offset.load4(foffset);
}
}   // namespace ns_expandParams

// @f4 0x142019c80  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimation.cpp:212
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_loadDynamicData {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance() { return *hkMonitorStream__m_instance.getData(); }

    void addTimerCommand(const char* name)
    {
        if (m_end < m_timerLimit) {
            TimerCommand* cmd = reinterpret_cast<TimerCommand*>(m_end);
            cmd->m_command = name;
            cmd->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(cmd + 1);
        }
    }

    void addTimerListCommand(const char* name, const char* first)
    {
        if (m_end < m_timerLimit) {
            TimerListCommand* cmd = reinterpret_cast<TimerListCommand*>(m_end);
            cmd->m_command = name;
            cmd->m_firstSplit = first;
            cmd->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(cmd + 1);
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    struct TimerListCommand : TimerCommand
    {
        const char* m_firstSplit;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_timerLimit;
};

namespace hkaPredictiveBlockCompression
{
    // src: forwards to ScalarDecoder::decodeSingleFrame (PC_PDB_2019 0x142014200)
    const hkUint8* decodeSingleFrame(const hkUint8* data, int frame, hkInt16* values);
    // src: forwards to ScalarDecoder::decodeAdjacentFrames (PC_PDB_2019 0x142014960)
    const hkUint8* decodeAdjacentFrames(const hkUint8* data, int frame, hkInt16* values);
}

// src: PC_PDB_2019 0x142019bc0
__forceinline void expandParams(hkUint16& mask, hkVector4f& scale, hkVector4f& bias,
                                const hkReal*& scales, const hkReal*& biases,
                                const hkSimdFloat32& defaultScale, const hkSimdFloat32& defaultBias)
{
    __declspec(align(16)) hkReal multiplier[4];
    __declspec(align(16)) hkReal offset[4];
    for (int i = 0; i < 4; ++i) {
        if (mask & 1) {
            defaultScale.store<1>(&multiplier[i]);
            defaultBias.store<1>(&offset[i]);
        } else {
            multiplier[i] = *scales++;
            offset[i] = *biases++;
        }
        mask >>= 1;
    }
    scale.load<4>(multiplier);
    bias.load<4>(offset);
}

// src: inferred from the paired groups of four signed samples
static __forceinline void dequantizePair(const hkInt16* values,
                                          const hkVector4f& scale0, const hkVector4f& bias0,
                                          const hkVector4f& scale1, const hkVector4f& bias1,
                                          hkVector4f& first, hkVector4f& second)
{
    hkIntVector packed, lo, hi;
    packed.load<4>(reinterpret_cast<const hkUint32*>(values));
    lo.setConvertHeadS16ToS32(packed);
    hi.setConvertTailS16ToS32(packed);
    hkVector4f x, y;
    lo.convertS32ToF32(x);
    hi.convertS32ToF32(y);
    first.setAddMul(bias0, scale0, x);
    second.setAddMul(bias1, scale1, y);
}

// src: PC_PDB_2019 0x142019c80
void loadDynamicData(const hkUint8*& compressedData, int frame, bool singleFrame,
                     const hkReal*& scalePtr, const hkReal*& offsetPtr,
                     const hkUint16*& isFixedRange, hkInt16* scratchSpace,
                     hkVector4f* dequantPtr, const hkSimdFloat32& leftAlpha,
                     const hkSimdFloat32& rightAlpha)
{
    hkMonitorStream::getInstance().addTimerListCommand("LtloadDynamic", "StDecompress");
    if (singleFrame)
        compressedData = hkaPredictiveBlockCompression::decodeSingleFrame(compressedData, frame, scratchSpace);
    else
        compressedData = hkaPredictiveBlockCompression::decodeAdjacentFrames(compressedData, frame, scratchSpace);

    hkMonitorStream::getInstance().addTimerCommand("StDequantize");
    const hkSimdFloat32 defaultScale = hkSimdFloat32::fromFloat(1.0f / 8191.0f);
    hkSimdFloat32 defaultBias;
    defaultBias.setZero();
    // Set bits select the default range and consume no stored scale or bias.
    hkUint16 mask = *isFixedRange++;
    hkVector4f scale0, scale1, scale2, scale3;
    hkVector4f bias0, bias1, bias2, bias3;
    expandParams(mask, scale0, bias0, scalePtr, offsetPtr, defaultScale, defaultBias);
    expandParams(mask, scale1, bias1, scalePtr, offsetPtr, defaultScale, defaultBias);
    expandParams(mask, scale2, bias2, scalePtr, offsetPtr, defaultScale, defaultBias);
    expandParams(mask, scale3, bias3, scalePtr, offsetPtr, defaultScale, defaultBias);

    hkVector4f a0, a1, a2, a3;
    dequantizePair(scratchSpace, scale0, bias0, scale1, bias1, a0, a1);
    dequantizePair(scratchSpace + 8, scale2, bias2, scale3, bias3, a2, a3);
    if (!singleFrame) {
        dequantPtr[0] = a0;
        dequantPtr[1] = a1;
        dequantPtr[2] = a2;
        dequantPtr[3] = a3;

        hkVector4f b0, b1, b2, b3;
        dequantizePair(scratchSpace + 16, scale0, bias0, scale1, bias1, b0, b1);
        dequantizePair(scratchSpace + 24, scale2, bias2, scale3, bias3, b2, b3);
        dequantPtr[4] = b0;
        dequantPtr[5] = b1;
        dequantPtr[6] = b2;
        dequantPtr[7] = b3;

        // Q14: Stage all four blends in an array before storing the sampled frame.
        hkVector4f mixed[4];
        hkVector4f w0, w1;
        w0.setAll(leftAlpha);
        w1.setAll(rightAlpha);
        a0.mul(w0);
        b0.mul(w1);
        mixed[0].setAdd(a0, b0);
        a1.mul(w0);
        b1.mul(w1);
        mixed[1].setAdd(a1, b1);
        a2.mul(w0);
        b2.mul(w1);
        mixed[2].setAdd(a2, b2);
        a3.mul(w0);
        b3.mul(w1);
        mixed[3].setAdd(a3, b3);

        dequantPtr[8] = mixed[0];
        dequantPtr[9] = mixed[1];
        dequantPtr[10] = mixed[2];
        dequantPtr[11] = mixed[3];
    } else {
        dequantPtr[8] = a0;
        dequantPtr[9] = a1;
        dequantPtr[10] = a2;
        dequantPtr[11] = a3;
    }
    hkMonitorStream::getInstance().addTimerCommand("lt");
}
}   // namespace ns_loadDynamicData
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14201a2c0  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_unsigned_char_ctor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};
// src: PC_PDB_2019 0x14201a2c0
template <>
hkLocalBuffer<unsigned char>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(unsigned char)) + 127) & ~127;
    m_data = reinterpret_cast<unsigned char*>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_unsigned_char_ctor

// @f4 0x14201a320  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_unsigned_char_dtor {
// Release the buffer held by a hkLocalBuffer back to the per-thread LIFO allocator. The
// allocator's fast path is inlined here: a block that exactly completes the region already
// marked as freed, and that is not the block still handed out, simply becomes the new tail of
// the freed region; every other block goes to the out-of-line slow path.
// src: PC_PDB_2019 0x14201a320

template<class T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

class hkLifoAllocator {
public:
    void* vtbl;
    void* m_impl;
    int m_maxSize;
    void* m_lastFreedBlock;
    void* m_end;
    void* m_lastAllocedBlock;
};

// hkLifoAllocator::slowBlockFree is protected, so this toolchain mangles it under a name the
// symbol map does not bind; it is called through its placeholder name.
extern void hkLifoAllocator_slowBlockFree(hkLifoAllocator* pAllocator, void* pBlock, unsigned int iSize);

extern unsigned int hkMemoryRouter_s_memoryRouter;

template<class T>
class hkLocalBuffer : public hkFixedArray<T> {
};

extern "C" void hkLocalBuffer_unsigned_char_dtor(hkLocalBuffer<unsigned char>* pBuffer) {
    unsigned char* pData = pBuffer->m_data;
    const int iSize = (pBuffer->m_size + 0x7F) & ~0x7F;
    hkLifoAllocator* pAllocator = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int iAligned = (iSize + 0x0F) & ~0x0F;

    if (iSize <= pAllocator->m_maxSize &&
        pData + iAligned == pAllocator->m_lastFreedBlock &&
        pAllocator->m_lastAllocedBlock != pData) {
        pAllocator->m_lastFreedBlock = pData;
    } else {
        hkLifoAllocator_slowBlockFree(pAllocator, pData, iAligned);
    }
}
}   // namespace ns_hkLocalBuffer_unsigned_char_dtor

// @f4 0x14201a3a0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_pushBack_hkaPredictiveCompressedAnimation {
struct Object;
struct TrackCompressionParams;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct TrackCompressionParams
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

struct Object3
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_pushBack_hkaPredictiveCompressedAnimation(Object* apArg1, void* alloc, TrackCompressionParams* t)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, apArg1, 0x20);
    }
    if (((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x20)) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x20));
        sub->m0 = t->m0;
        sub->m4 = t->m4;
        sub->m8 = t->m8;
        sub->mc = t->mc;
        sub->m10 = t->m10;
        sub->m14 = t->m14;
        sub->m18 = t->m18;
        sub->m1c = t->m1c;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArrayBase_pushBack_hkaPredictiveCompressedAnimation

// @f4 0x14201a490  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkaPredictiveCompressedAnimation {
struct Object;
struct TrackCompressionParams;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct TrackCompressionParams
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

struct Object3
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArray_pushBack_hkaPredictiveCompressedAnimation(Object* apArg1, TrackCompressionParams* e)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x20);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 32) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 32);
        sub->m0 = e->m0;
        sub->m4 = e->m4;
        sub->m8 = e->m8;
        sub->mc = e->mc;
        sub->m10 = e->m10;
        sub->m14 = e->m14;
        sub->m18 = e->m18;
        sub->m1c = e->m1c;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArray_pushBack_hkaPredictiveCompressedAnimation
