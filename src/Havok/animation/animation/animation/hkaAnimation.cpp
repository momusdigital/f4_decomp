// Functions of Havok/animation/animation/animation/hkaAnimation in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include "shared/HashSlot.h"
#include "havok_base.h"
#include "types/hkaAnimatedReferenceFrame.h"

// @f4 0x141a61300  Havok/animation/animation/animation/hkaAnimation.cpp:136
namespace ns_hkaAnimation_getNumDataChunks {
struct hkaAnimation
{
    int hkaAnimation_getNumDataChunks();
};

int hkaAnimation::hkaAnimation_getNumDataChunks()
{
    return 0;
}
}   // namespace ns_hkaAnimation_getNumDataChunks

// @f4 0x141a61310  Havok/animation/animation/animation/hkaAnimation.cpp:141
extern char str_getDataChunks_not_implemented_for_this_t;
extern const char str_Animation_hkaAnimation_cpp[];

void hkErrStream_ctor(void* out, void* buffer, int size);
void hkOstream_operator_shl_char_2(void* str, const char* format);
int hkError_messageError(uint32_t id, void* buffer, const char* file, int line);
void hkErrStream_dtor(void* str);

void hkaAnimation_getDataChunks()
{
    char buffer[0x200];
    char message[0x20];

    hkErrStream_ctor(message, buffer, 0x200);
    hkOstream_operator_shl_char_2(message, &str_getDataChunks_not_implemented_for_this_t);

    if (hkError_messageError(0x54e32124, buffer, str_Animation_hkaAnimation_cpp, 0x90))
        __debugbreak();

    hkErrStream_dtor(message);
}

// @f4 0x141a61380  Havok/animation/animation/animation/hkaAnimation.cpp:149
// hkaAnimation_getMaxSizeOfCombinedDataChunks: reports the maximum temporary buffer needed for decompression.
int hkaAnimation_getMaxSizeOfCombinedDataChunks()
{
    return 0;
}

// @f4 0x141a61390  Havok/animation/animation/animation/hkaAnimation.cpp:154
namespace ns_hkaAnimation_getMaxDecompressionTempBytes {
struct hkaAnimation
{
    int hkaAnimation_getMaxDecompressionTempBytes();
};

int hkaAnimation::hkaAnimation_getMaxDecompressionTempBytes()
{
    return 0;
}
}   // namespace ns_hkaAnimation_getMaxDecompressionTempBytes

// @f4 0x141a613a0  Havok/animation/animation/animation/hkaAnimation.cpp:24
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaAnimation_getNumAnnotations {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkaAnimation;
class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};   // enumerators are not in the PDB facts
    virtual unsigned int getNumAnnotations(float startTimeR, float deltaTime) const;   // the target
    hkEnum<hkaAnimation::AnimationType,int> m_type;   // 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;   // 0x20
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;   // 0x28
};
class hkaAnnotationTrack
{
public:
    struct Annotation;
    // havok/source/animation/animation/animation/hkaannotationtrack.h:32  (size 0x10)
    struct Annotation
    {
        float m_time;   // 0x0
        hkStringPtr m_text;   // 0x8
    };
    hkStringPtr m_trackName;   // 0x0
    hkArray<hkaAnnotationTrack::Annotation,hkContainerHeapAllocator> m_annotations;   // 0x8
};

typedef hkaAnimation hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 56 ? 1 : -1];
typedef char hkl_off0_m_type[offsetof(hkl_t0, m_type) == 16 ? 1 : -1];
typedef char hkl_off0_m_duration[offsetof(hkl_t0, m_duration) == 20 ? 1 : -1];
typedef char hkl_off0_m_numberOfTransformTracks[offsetof(hkl_t0, m_numberOfTransformTracks) == 24 ? 1 : -1];
typedef char hkl_off0_m_numberOfFloatTracks[offsetof(hkl_t0, m_numberOfFloatTracks) == 28 ? 1 : -1];
typedef char hkl_off0_m_extractedMotion[offsetof(hkl_t0, m_extractedMotion) == 32 ? 1 : -1];
typedef char hkl_off0_m_annotationTracks[offsetof(hkl_t0, m_annotationTracks) == 40 ? 1 : -1];
typedef hkaAnimatedReferenceFrame hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 24 ? 1 : -1];
typedef char hkl_off1_m_frameType[offsetof(hkl_t1, m_frameType) == 16 ? 1 : -1];
typedef hkaAnnotationTrack hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 24 ? 1 : -1];
typedef char hkl_off2_m_trackName[offsetof(hkl_t2, m_trackName) == 0 ? 1 : -1];
typedef char hkl_off2_m_annotations[offsetof(hkl_t2, m_annotations) == 8 ? 1 : -1];
typedef hkaAnnotationTrack::Annotation hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 16 ? 1 : -1];
typedef char hkl_off3_m_time[offsetof(hkl_t3, m_time) == 0 ? 1 : -1];
typedef char hkl_off3_m_text[offsetof(hkl_t3, m_text) == 8 ? 1 : -1];
unsigned int hkaAnimation::getNumAnnotations(float startTimeR, float deltaTime) const
{
	hkSimdReal startTime = hkSimdReal::fromFloat(startTimeR);
	hkSimdReal endTime = startTime + hkSimdReal::fromFloat(deltaTime);
	hkSimdReal duration = hkSimdReal::fromFloat(m_duration);
	hkSimdReal wrapEnd;
	wrapEnd.setSelect(duration.less(endTime), endTime - duration, hkSimdReal::getConstant<HK_QUADREAL_MINUS_MAX>());
	unsigned int numAnnotations = 0;
	for (int t = 0; t < m_annotationTracks.getSize(); t++)
	{
		const hkaAnnotationTrack& track = m_annotationTracks[t];
		for (int a = 0; a < track.m_annotations.getSize(); a++)
		{
			hkSimdReal time = hkSimdReal::fromFloat(track.m_annotations[a].m_time);
			hkVector4fComparison c0 = startTime.lessEqual(time);
			c0.setAnd(c0, time.less(endTime));
			c0.setOr(c0, time.less(wrapEnd));
			if (c0.anyIsSet())
			{
				numAnnotations++;
			}
		}
	}
	return numAnnotations;
}
}   // namespace ns_hkaAnimation_getNumAnnotations
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a61460  Havok/animation/animation/animation/hkaAnimation.cpp:68
namespace ns_hkaAnimation_getAnnotations {

class hkaAnnotationTrack
{
public:
    struct Annotation
    {
        hkReal m_time;
        hkStringPtr m_text;
    };

    hkStringPtr m_trackName;
    hkArray<Annotation, hkContainerHeapAllocator> m_annotations;
};

class hkaAnimation : public hkReferencedObject
{
public:
    struct TrackAnnotation
    {
        hkUint16 m_trackID;
        hkaAnnotationTrack::Annotation m_annotation;
    };

    enum AnimationType : int;

    virtual hkUint32 getAnnotations(hkReal startTimeR, hkReal deltaTime, TrackAnnotation* annotations, hkUint32 maxNumAnnotations) const;

    hkEnum<AnimationType, int> m_type;
    hkReal m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

// src: PC_PDB_2019 0x141a61460
hkUint32 hkaAnimation::getAnnotations(hkReal startTimeR, hkReal deltaTime, TrackAnnotation* annotations, hkUint32 maxNumAnnotations) const
{
    if (maxNumAnnotations == 0)
    {
        return 0;
    }

    hkSimdFloat32 startTime;
    startTime.setFromFloat(startTimeR);
    hkSimdFloat32 delta;
    delta.setFromFloat(deltaTime);
    hkSimdFloat32 endTime;
    endTime.setAdd(startTime, delta);
    hkSimdFloat32 duration;
    duration.setFromFloat(m_duration);

    hkSimdFloat32 wrappedEnd;
    wrappedEnd.setSelect(duration.less(endTime), endTime - duration, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());

    hkUint32 numAnnotations = 0;
    // Q14: local reference to m_annotationTracks preserves the original r14/r15 register assignment
    const hkArray<hkaAnnotationTrack, hkContainerHeapAllocator>& tracks = m_annotationTracks;
    const int numTracks = tracks.getSize();
    for (hkUint16 t = 0; t < numTracks; ++t)
    {
        const hkaAnnotationTrack& track = tracks[t];
        const int numTrackAnnotations = track.m_annotations.getSize();
        for (int a = 0; a < numTrackAnnotations; ++a)
        {
            hkSimdFloat32 annotationTime;
            annotationTime.setFromFloat(track.m_annotations[a].m_time);
            hkVector4fComparison inRange;
            inRange.setAnd(annotationTime.less(endTime), annotationTime.greaterEqual(startTime));
            inRange.setOr(inRange, annotationTime.less(wrappedEnd));
            if (inRange.anyIsSet())
            {
                TrackAnnotation& out = annotations[numAnnotations];
                out.m_trackID = t;
                out.m_annotation = track.m_annotations[a];
                // Q14: post-increment in comparison matches original ebp/esi allocation for numAnnotations and a
                if (numAnnotations++ + 1 == maxNumAnnotations)
                {
                    return numAnnotations;
                }
            }
        }
    }
    return numAnnotations;
}
}   // namespace ns_hkaAnimation_getAnnotations

// @f4 0x141a61650  Havok/animation/animation/animation/hkaAnimation.cpp:159
bool hkaAnimation_requiresSkeleton()
{
    return false;
}

// @f4 0x141a61660  Havok/animation/animation/animation/hkaAnimation.cpp:164
namespace ns_hkaAnimation_getSkeleton {
class hkaSkeleton;
struct hkaAnimation
{
    const hkaSkeleton* hkaAnimation_getSkeleton();
};

const hkaSkeleton* hkaAnimation::hkaAnimation_getSkeleton()
{
    return 0;
}
}   // namespace ns_hkaAnimation_getSkeleton

// @f4 0x141a61670  Havok/animation/animation/animation/hkaAnimation.cpp:169
namespace ns_hkaAnimation_setSkeleton {
struct hkaAnimation
{
    void hkaAnimation_setSkeleton();
};

void hkaAnimation::hkaAnimation_setSkeleton()
{
}
}   // namespace ns_hkaAnimation_setSkeleton

// @f4 0x141a618c0  Havok/common/base/container/array/hkArrayUtil.inl:52
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void hkaAnnotationTrack_ctor_2(unsigned __int64, unsigned __int64);

// hkArrayUtil::constructWithArray<hkaAnnotationTrack> in the 2019 PC symbols; placeholder name kept (template: hkArrayUtil::constructWithArray<hkaAnnotationTrack>)
void hkArrayUtil_constructWithArray_hkaAnnotationTrack(unsigned __int64 apArg1, int apArg2, unsigned __int64 apArg3)
{
    if (apArg2 > 0)
    {
        unsigned __int64 cur = apArg1;
        unsigned __int64 cur2 = (unsigned int)apArg2;
        do
        {
            if (cur != 0)
            {
                hkaAnnotationTrack_ctor_2(cur, (apArg3 - apArg1) + cur);
            }
            cur = cur + 0x18;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
}

// @f4 0x141a61920
namespace ns_hkaAnnotationTrack_Annotation_ctor_hkaAnimation {
struct Annotation;
struct Object2;

struct Annotation
{
    int m_time; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor_2(void*, void*);

void* hkaAnnotationTrack_Annotation_ctor_hkaAnimation(Object2* apArg1, Annotation* apArg2)
{
    apArg1->m0 = apArg2->m_time;
    hkStringPtr_ctor_2(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace ns_hkaAnnotationTrack_Annotation_ctor_hkaAnimation

// @f4 0x141a61bc0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkaAnimatedReferenceFrame_operator_assign_hkaAnimation {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141a61bc0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkaAnimatedReferenceFrame_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkaAnimatedReferenceFrame_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkaAnimatedReferenceFrame_operator_assign_hkaAnimation

// @f4 0x141a61c60
namespace ns_hkaAnnotationTrack_Annotation_operator_assign {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void hkStringPtr_operator_assign(void*, void*);

void* hkaAnnotationTrack_Annotation_operator_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    hkStringPtr_operator_assign(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace ns_hkaAnnotationTrack_Annotation_operator_assign

// @f4 0x141a61dc0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a61dc0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_reserve

// @f4 0x141a61e10  Havok/common/base/container/array/hkarray.inl:76
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkaAnnotationTrack_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141a61e60  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_copy {

struct Annotation {
    float m_time;          // 00
    hkStringPtr m_text;    // 08
};

// src: PC_PDB_2019 0x141a61e60 (hkArrayBase<hkaAnnotationTrack::Annotation>::copy)
// Assigns n annotations from src to dst.
void hkArrayBase_hkaAnnotationTrack_Annotation_copy(Annotation* dst, const Annotation* src, int n)
{
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}
}   // namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_copy
