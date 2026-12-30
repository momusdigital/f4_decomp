// Functions of Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkSignal.h"
#include "types/hkaAnimatedReferenceFrame.h"
#include "types/hkClass.h"

// @f4 0x1419ae590  Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation.cpp:42
namespace ns_hkaReferencePoseAnimation_sampleTracks {
class hkQsTransformf;
class hkaReferencePoseAnimation
{
public:
    virtual void hkaReferencePoseAnimation_sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const;
    virtual void vfunc1() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void vfunc4() = 0;
    virtual void sampleTracks(float time, int numTransformTracks, void* transformTracksOut, int numFloatTracks, float* floatTracksOut) const = 0;

    uint64_t unk8;
    uint64_t unk10;
    int m_numTransformTracks;
    int m_numFloatTracks;
};

void hkaReferencePoseAnimation::hkaReferencePoseAnimation_sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const
{
    sampleTracks(time, m_numTransformTracks, transformTracksOut, m_numFloatTracks, floatTracksOut);
}
}   // namespace ns_hkaReferencePoseAnimation_sampleTracks

// @f4 0x1419ae5c0  Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation.cpp:48
struct SubObject_1419ae5c0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
};

struct MainObject_1419ae5c0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    SubObject_1419ae5c0* unk38;
};

struct Context_1419ae5c0 {
    MainObject_1419ae5c0* object;
    uint32_t size;
};

void hkaReferencePoseAnimation_samplePartialWithDataChunks(uint32_t arg1, uint32_t arg2, void* arg3, void* arg4,
                   Context_1419ae5c0* context, uint32_t arg6, void* arg7, void* arg8);

void hkaReferencePoseAnimation_samplePartialTracks(MainObject_1419ae5c0* object, void* time, uint32_t maxNumTransformTracks,
                   void* transformTracksOut, uint32_t maxNumFloatTracks, void* floatTracksOut)
{
    SubObject_1419ae5c0* __restrict sub = object->unk38;
    Context_1419ae5c0 context;
    context.object = object;
    context.size = 0x40;
    hkaReferencePoseAnimation_samplePartialWithDataChunks(maxNumTransformTracks, maxNumFloatTracks, sub->unk38, sub->unk48, &context, 1, transformTracksOut, floatTracksOut);
}

// @f4 0x1419ae620  Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation.cpp:73
namespace ns_hkaReferencePoseAnimation_sampleIndividualTransformTracks {

class hkaSkeleton
{
public:
    char pad[0x38];
    hkQsTransformf* m_referencePose; // hkArray data, 0x38
};

class hkaReferencePoseAnimation
{
public:
    virtual void sampleIndividualTransformTracks(float time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformOut) const;
    char pad[0x10];
    int m_numberOfTransformTracks; // 0x18
    char pad1c[0x1c];
    const hkaSkeleton* m_skeleton; // hkRefPtr, 0x38
};

void hkaReferencePoseAnimation::sampleIndividualTransformTracks(float time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformOut) const
{
    for (unsigned int i = 0; i < numTracks; i++)
    {
        const short track = tracks[i];
        if (track >= 0 && track < m_numberOfTransformTracks)
        {
            const hkQsTransformf& src = m_skeleton->m_referencePose[track];
            transformOut[i].m_translation.m_quad = src.m_translation.m_quad;
            transformOut[i].m_rotation.m_vec = src.m_rotation.m_vec;
            transformOut[i].m_scale.m_quad = src.m_scale.m_quad;
        }
    }
}
}   // namespace ns_hkaReferencePoseAnimation_sampleIndividualTransformTracks

// @f4 0x1419ae690  Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation.cpp:57
namespace ns_hkaReferencePoseAnimation_sampleIndividualFloatTracks {
// Havok: samples the float tracks of a reference-pose animation, which are the skeleton's reference floats.

// src: Havok (class name)
template <class T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};



struct hkaBone;              // src: Havok
struct hkQsTransform;        // src: Havok
struct hkaAnnotationTrack;   // src: Havok

// src: Havok (class name)
class hkaSkeleton : public hkReferencedObject {
public:
    const char* m_name;               // src: Havok (hkStringPtr)
    hkArray<int16_t> m_parentIndices; // src: Havok
    hkArray<hkaBone> m_bones;         // src: Havok
    hkArray<hkQsTransform> m_referencePose;  // src: Havok
    hkArray<float> m_referenceFloats; // src: Havok
};

// src: Havok (class name)
class hkaAnimation : public hkReferencedObject {
public:
    int m_type;                     // src: Havok
    float m_duration;               // src: Havok
    int m_numberOfTransformTracks;  // src: Havok
    int m_numberOfFloatTracks;      // src: Havok
    hkaAnimatedReferenceFrame* m_extractedMotion;        // src: Havok
    hkArray<hkaAnnotationTrack> m_annotationTracks;  // src: Havok
};

// src: Havok (class name)
class hkaReferencePoseAnimation : public hkaAnimation {
public:
    virtual void sampleIndividualFloatTracks(float time, const int16_t* tracks, uint32_t numTracks, float* out) const;

    const hkaSkeleton* m_skeleton;  // src: Havok
};

// src: PC_PDB_2019 0x1419ae690
void hkaReferencePoseAnimation::sampleIndividualFloatTracks(float time, const int16_t* tracks, uint32_t numTracks, float* out) const
{
    for (uint32_t i = 0; i < numTracks; i++) {
        int16_t track = tracks[i];
        if (track >= 0 && track < m_numberOfFloatTracks) {
            out[i] = m_skeleton->m_referenceFloats.m_data[track];
        }
    }
}
}   // namespace ns_hkaReferencePoseAnimation_sampleIndividualFloatTracks

// @f4 0x1419ae7e0  Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation.cpp:90
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hkaReferencePoseAnimation_getNumDataChunks()
{
    return 1;
}

// @f4 0x1419ae7f0  Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation.cpp:102
namespace ns_hkaReferencePoseAnimation_getDataChunks {
struct DataChunk;

struct DataChunk
{
    void* m0; // +0x0
    int m8; // +0x8
};


void hkaReferencePoseAnimation_getDataChunks(void* apArg1, void* frame, void* delta, DataChunk* chunks)
{
    chunks->m0 = apArg1;
    chunks->m8 = 0x40;
}
}   // namespace ns_hkaReferencePoseAnimation_getDataChunks

// @f4 0x1419ae810  Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation.cpp:122
struct Obj_1419ae810
{
    int hkaReferencePoseAnimation_getMaxSizeOfCombinedDataChunks();
};

int Obj_1419ae810::hkaReferencePoseAnimation_getMaxSizeOfCombinedDataChunks()
{
    return 0x40;
}

// @f4 0x1419ae820  Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation.cpp:140
namespace ns_hkaReferencePoseAnimation_samplePartialWithDataChunks {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

struct hkaAnimation
{
    struct DataChunk
    {
        const uint8_t* m_data;
        uint32_t m_size;
    };

    void* m_vtable;
    uint32_t m_memSizeAndFlags;
    int32_t m_referenceCount;
    int32_t m_type;
    float m_duration;
    int32_t m_numberOfTransformTracks;
    int32_t m_numberOfFloatTracks;
};

struct hkMonitorStreamTimerCommand
{
    const char* m_commandAndMonitor;
    uint32_t m_time0;
    uint32_t m_time1;
};

struct hkMonitorStream
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hkaReferencePoseAnimation : hkaAnimation
{
    static void samplePartialWithDataChunks(
        int maxNumTransformTracks,
        int maxNumFloatTracks,
        hkQsTransformf const* referenceBones,
        float const* referenceFloats,
        hkaAnimation::DataChunk const* dataChunks,
        int numDataChunks,
        hkQsTransformf* transformTracksOut,
        float* floatTracksOut);
};

static inline void hkMemCpy16(void* dst, const void* src, uint32_t numQuadWords)
{
    const __m128* s = static_cast<const __m128*>(src);
    __m128* d = static_cast<__m128*>(dst);
    if (numQuadWords)
    {
        do
        {
            *d++ = *s++;
        } while (--numQuadWords);
    }
}

static inline void hkMemCpy4(void* dst, const void* src, int numWords)
{
    const uint32_t* s = static_cast<const uint32_t*>(src);
    uint32_t* d = static_cast<uint32_t*>(dst);
    for (int i = 0; i < numWords; ++i)
    {
        *d++ = *s++;
    }
}

// src: PC_PDB_2019 0x1419ae820
void hkaReferencePoseAnimation::samplePartialWithDataChunks(
    int maxNumTransformTracks,
    int maxNumFloatTracks,
    hkQsTransformf const* referenceBones,
    float const* referenceFloats,
    hkaAnimation::DataChunk const* dataChunks,
    int numDataChunks,
    hkQsTransformf* transformTracksOut,
    float* floatTracksOut)
{
    (void)numDataChunks;
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    if (stream->m_end < stream->m_capacityMinus16)
    {
        hkMonitorStreamTimerCommand* timer = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        timer->m_commandAndMonitor = "TtSampleRefPoseChunk";
        timer->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(timer + 1);
    }

    const hkaAnimation* anim = reinterpret_cast<const hkaAnimation*>(dataChunks->m_data);
    if (anim->m_numberOfTransformTracks > 0)
    {
        hkMemCpy16(transformTracksOut, referenceBones, static_cast<uint32_t>(static_cast<int64_t>(maxNumTransformTracks) * 3));
    }

    if (anim->m_numberOfFloatTracks > 0)
    {
        if (maxNumFloatTracks > 0)
            hkMemCpy4(floatTracksOut, referenceFloats, maxNumFloatTracks);
    }

    char* end2 = stream->m_end;
    if (end2 < stream->m_capacityMinus16)
    {
        hkMonitorStreamTimerCommand* timer = reinterpret_cast<hkMonitorStreamTimerCommand*>(end2);
        timer->m_commandAndMonitor = str_Et;
        timer->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(timer + 1);
    }
}
}   // namespace ns_hkaReferencePoseAnimation_samplePartialWithDataChunks

// @f4 0x1419ae940  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkaAnnotationTrack_Annotation {
void hkStringPtr_dtor(void* entry);

struct hkStringPtr {
    char unk00[0x10];
};

struct Annotation {
    uint64_t unk00;
    hkStringPtr entries[1];
};

void hkArrayUtil_destruct_hkaAnnotationTrack_Annotation(Annotation* t, int n)
{
    for (int index = n - 1; index >= 0; --index)
    {
        hkStringPtr_dtor(&t->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkaAnnotationTrack_Annotation

// @f4 0x1419ae980  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkaAnnotationTrack {
void hkaAnnotationTrack_dtor(void* entry);

struct hkStringPtr {
    char unk00[0x18];
};

struct hkaAnnotationTrack {
    hkStringPtr entries[1];
};

void hkArrayUtil_destruct_hkaAnnotationTrack(hkaAnnotationTrack* t, int n)
{
    for (int index = n - 1; index >= 0; --index)
    {
        hkaAnnotationTrack_dtor(&t->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkaAnnotationTrack

// @f4 0x1419aea40  Havok/animation/animation/animation/hkaAnimation.inl:10
namespace ns_hkaAnimation_ctor_hkaReferencePoseAnimation {
// src: PC_PDB_2019 0x1419aea40
class __declspec(novtable) hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() { m_countAndSize = (long)0xFFFF0001; }
    virtual void V1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject() const; // slot 3
    void addReference() const;
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

template <class T> class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}
    void operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* m_pntr;
};

template <class T> class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaAnimatedReferenceFrame : public hkReferencedObject {};
struct hkaAnnotationTrack;

class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType { HK_UNKNOWN_ANIMATION = 0 };
    hkaAnimation();
    virtual ~hkaAnimation();

    AnimationType m_type;                                // +0x10
    float m_duration;                                    // +0x14
    int m_numberOfTransformTracks;                       // +0x18
    int m_numberOfFloatTracks;                           // +0x1c
    hkRefPtr<hkaAnimatedReferenceFrame> m_extractedMotion; // +0x20
    hkArray<hkaAnnotationTrack> m_annotationTracks;      // +0x28
};

hkaAnimation::hkaAnimation() : m_type(HK_UNKNOWN_ANIMATION), m_duration(0.0f)
{
    m_numberOfTransformTracks = 0;
    m_numberOfFloatTracks = 0;
    m_extractedMotion = 0;
}
}   // namespace ns_hkaAnimation_ctor_hkaReferencePoseAnimation

// @f4 0x1419aeae0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkaAnnotationTrack_Annotation_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


struct hkaAnnotationTrack {
    struct Annotation {
        float m_time;
        hkStringPtr m_text;
    };
};

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get(const void*) {
        return hkContainerHeapAllocator_s_alloc;
    }
};


template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x1419aeae0
template <>
hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator>::~hkArray() {
    hkaAnnotationTrack::Annotation* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].m_text.~hkStringPtr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & static_cast<int>(DONT_DEALLOCATE_FLAG)) == 0) {
        int capacity = m_capacityAndFlags & CAPACITY_MASK;
        hkContainerHeapAllocator::get(this).bufFree(
            m_data, capacity * static_cast<int>(sizeof(hkaAnnotationTrack::Annotation)));
    }
    m_data = nullptr;
    m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
}
}   // namespace ns_hkArray_hkaAnnotationTrack_Annotation_hkContainerHeapAllocator_dtor

// @f4 0x1419aeb70  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkaAnnotationTrack_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1419aeb70
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


class hkaAnnotationTrack
{
public:
	~hkaAnnotationTrack();

	char m_pad[24];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1419aeb70
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkaAnnotationTrack, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkaAnnotationTrack_hkContainerHeapAllocator_dtor

// @f4 0x1419aec10  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkaAnimatedReferenceFrame_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1419aec10 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1419aec10();
};

hkRefPtr_1419aec10::~hkRefPtr_1419aec10() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkaAnimatedReferenceFrame_dtor

// @f4 0x1419aed50
namespace ns_hkaAnnotationTrack_dtor {
struct Annotation {
    uint64_t unk00;
    uint64_t unk08;
};

struct hkaAnnotationTrack {
    uint64_t m_trackName;
    Annotation* m_annotations_m_data;
    uint32_t m_annotations_m_size;
    uint32_t m_annotations_m_capacityAndFlags;
};

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

static inline hkMemoryAllocator* GlobalAllocator_1419aed50()
{
    return reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hkStringPtr_dtor(void* arg);

void hkaAnnotationTrack_dtor(hkaAnnotationTrack* array)
{
    Annotation* items = array->m_annotations_m_data;
    for (int index = (int)array->m_annotations_m_size - 1; index >= 0; --index)
        hkStringPtr_dtor(&items[index].unk08);

    uint32_t capacity = array->m_annotations_m_capacityAndFlags;
    array->m_annotations_m_size = 0;
    if ((int)capacity >= 0)
        GlobalAllocator_1419aed50()->bufFree(array->m_annotations_m_data, (capacity & 0x3fffffff) * 16);
    array->m_annotations_m_data = 0;
    array->m_annotations_m_capacityAndFlags = 0x80000000;

    hkStringPtr_dtor(array);
}
}   // namespace ns_hkaAnnotationTrack_dtor

// @f4 0x1419aede0
namespace ns_hkaReferencePoseAnimation_dtor {
struct hkaReferencePoseAnimation;

struct hkaReferencePoseAnimation
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

void hkaAnimation_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkaReferencePoseAnimation_dtor(hkaReferencePoseAnimation* apArg1)
{
    if (apArg1->m38 != 0)
    {
        HkRemoveReference(apArg1->m38);
    }
    apArg1->m38 = 0;
    hkaAnimation_dtor(apArg1);
}
}   // namespace ns_hkaReferencePoseAnimation_dtor

// @f4 0x1419aee40  Havok/animation/animation/animation/hkaAnnotationTrack.h:33
namespace ns_hkaAnnotationTrack_Annotation_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkaAnnotationTrack_Annotation_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkaAnnotationTrack_Annotation_operator_delete

// @f4 0x1419aee80  Havok/animation/animation/animation/hkaAnimation.h:28
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaAnimation_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419aeed0  Havok/animation/animation/animation/hkaAnnotationTrack.h:23
namespace ns_hkaAnnotationTrack_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkaAnnotationTrack_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkaAnnotationTrack_operator_delete

// @f4 0x1419aef10  Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation.h:20
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaReferencePoseAnimation_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419aef70  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkaAnimatedReferenceFrame_operator_assign_hkaReferencePoseAnimation {

class Obj_1419aef70 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1419aef70
template <>
void hkRefPtr<Obj_1419aef70>::operator=(Obj_1419aef70* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkaAnimatedReferenceFrame_operator_assign_hkaReferencePoseAnimation

// @f4 0x1419af010
namespace ns_hkaAnnotationTrack_Annotation_scalar_deleting_dtor {
struct Annotation;
struct Object2;
struct hkMemoryAllocator;

struct Annotation
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkaAnnotationTrack_Annotation_scalar_deleting_dtor(Annotation* apArg1, int apArg2)
{
    hkStringPtr_dtor(&apArg1->m8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->blockFree(apArg1, 0x10);
        }
    }
    return apArg1;
}
}   // namespace ns_hkaAnnotationTrack_Annotation_scalar_deleting_dtor

// @f4 0x1419af060
namespace ns_hkaAnimation_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaAnimation_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkaAnimation_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkaAnimation_scalar_deleting_dtor

// @f4 0x1419af0c0
namespace ns_hkaAnnotationTrack_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaAnnotationTrack_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkaAnnotationTrack_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkaAnnotationTrack_scalar_deleting_dtor

// @f4 0x1419af110
namespace ns_hkaReferencePoseAnimation_scalar_deleting_dtor {
// A Havok reference-counted object whose release runs the class's destroy slot.
// src: Havok SDK (hkReferencedObject shape); layout src: the release loop
struct SharedObject {
    void** methods;
    union {
        volatile long count;
        struct { uint16_t refs, allocationFlags; };
    };

    void Release() {
        if (!allocationFlags)
            return;
        long expected;
        long updated;
        do {
            expected = count;
            updated = expected ^ (((expected - 1) ^ expected) & 0xffff);
        } while (_InterlockedCompareExchange(&count, updated, expected) != expected);
        if ((updated & 0xffff) == 0) {
            typedef void (*Destroy)(SharedObject*);
            reinterpret_cast<Destroy>(methods[3])(this);
        }
    }
};

// The Havok animation base: a reference count and the size/flags its allocator recorded.
// src: Havok SDK (name); layout src: the deleting destructor
class hkaAnimation {
public:
    virtual ~hkaAnimation() throw();

    uint16_t m_referenceCount;      // 08
    uint16_t m_memSizeAndFlags;     // 0A
};

// The reference pose animation: releases its shared object, then tears itself down.
// src: Havok SDK (name)
class hkaReferencePoseAnimation : public hkaAnimation {
public:
    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        hkaReferencePoseAnimation* object = static_cast<hkaReferencePoseAnimation*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(
            p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* hkaReferencePoseAnimation_scalar_deleting_dtor(uint32_t flags);

    char pad10[0x38 - 0x10];
    SharedObject* member;     // 38
};

// src: PC_PDB_2019 0x1419af110
void* hkaReferencePoseAnimation::hkaReferencePoseAnimation_scalar_deleting_dtor(uint32_t flags)
{
    if (member)
        member->Release();
    member = 0;
    this->hkaAnimation::~hkaAnimation();
    if (flags & 1)
        operator delete(this, 0x40);
    return this;
}
}   // namespace ns_hkaReferencePoseAnimation_scalar_deleting_dtor

// @f4 0x1419af1c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_clearAndDeallocate {
// src: PC_PDB_2019 0x1419af1c0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};



namespace hkaAnnotationTrack
{
	struct Annotation
	{
	public:
		char m_head[8];
		hkStringPtr m_name;
		};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1419af1c0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkaAnnotationTrack::Annotation>;
}   // namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_clearAndDeallocate

// @f4 0x1419af250  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkaAnnotationTrack_clearAndDeallocate {
// src: PC_PDB_2019 0x1419af250
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};



class hkaAnnotationTrack
{
public:
	~hkaAnnotationTrack();

	char m_pad[24];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1419af250
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkaAnnotationTrack>;
}   // namespace ns_hkArrayBase_hkaAnnotationTrack_clearAndDeallocate

// @f4 0x1419af2e0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_clear {

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x1419af2e0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkaAnnotationTrack { struct Annotation
{
    uint64_t unk00;
    hkStringPtr m_string08;
};
}

template void hkArrayBase<hkaAnnotationTrack::Annotation>::clear();
}   // namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_clear

// @f4 0x1419af340  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkaAnnotationTrack_clear {

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x1419af340
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaAnnotationTrack
{
public:
    ~hkaAnnotationTrack();

    uint64_t m_trackName_m_stringAndFlag;
    uint64_t m_annotations_m_data;
    uint64_t unk10;
};


template void hkArrayBase<hkaAnnotationTrack>::clear();
}   // namespace ns_hkArrayBase_hkaAnnotationTrack_clear

// @f4 0x1419af390  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkaAnnotationTrack {
// src: PC_PDB_2019 0x1419af390
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


namespace hkaAnnotationTrack
{
	struct Annotation
	{
	public:
		char m_head[8];
		hkStringPtr m_member;

		~Annotation() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1419af390
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_hkaAnnotationTrack

// @f4 0x1419af420  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkaAnnotationTrack_hkContainerHeapAllocator_clearAndDeallocate {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = bufAlloc(numBytes);
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkaAnnotationTrack
{
public:
    ~hkaAnnotationTrack();

    void* m_trackName_m_stringAndFlag;
    void* m_annotations_m_data;
    void* unk10;
};

// src: PC_PDB_2019 0x1419af420
template <>
void hkArray<hkaAnnotationTrack, hkContainerHeapAllocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(hkContainerHeapAllocator::get());
}
}   // namespace ns_hkArray_hkaAnnotationTrack_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1419af4c0  Havok/animation/animation/animation/hkaAnimation.inl:83
// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/hkaAnimation.h and hkaAnimation.inl,
// Animation/Animation/Motion/hkaAnimatedReferenceFrame.h, Common/Base/Object/hkBaseObject.h,
// Common/Base/Object/hkReferencedObject.h, Common/Base/Types/hkRefPtr.h and hkRefPtr.inl,
// Common/Base/Math/Header/hkMathHeaderAliases1.h, Common/Base/Types/hkBaseTypes.h

typedef float hkFloat32;
typedef hkFloat32 hkReal;
typedef unsigned int hkUint32;

typedef hkQsTransformf hkQsTransform;





class hkaAnimation : public hkReferencedObject
{
public:
    // src: PC_PDB_2019 0x1419af4c0
    void getExtractedMotionDeltaReferenceFrame(hkReal time, hkReal nextTime, int loops, hkQsTransform& deltaMotionOut,
                                               hkReal cropStartAmount, hkReal cropEndAmount) const;

    uint8_t unknown010[0x10];
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;
};

// src: PC_PDB_2019 0x1419af4c0 (function name)
void hkaAnimation::getExtractedMotionDeltaReferenceFrame(hkReal time, hkReal nextTime, int loops,
                                                         hkQsTransform& deltaMotionOut, hkReal cropStartAmount,
                                                         hkReal cropEndAmount) const
{
    return m_extractedMotion->getDeltaReferenceFrame(time, nextTime, loops, deltaMotionOut, cropStartAmount,
                                                     cropEndAmount);
}

// @f4 0x1419af4d0  Havok/animation/animation/animation/hkaAnimation.inl:78
namespace ns_hkaAnimation_getExtractedMotionReferenceFrame {
struct hkaAnimation;
struct hkaAnimatedReferenceFrame;

struct hkaAnimation
{
    uint8_t pad0[0x20];
    hkaAnimatedReferenceFrame* m_extractedMotion; // +0x20
};

struct hkaAnimatedReferenceFrame
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getReferenceFrame();
};


void hkaAnimation_getExtractedMotionReferenceFrame(hkaAnimation* apArg1)
{
    apArg1->m_extractedMotion->getReferenceFrame();
}
}   // namespace ns_hkaAnimation_getExtractedMotionReferenceFrame

// @f4 0x1419af4e0  Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation.inl:25
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hkaReferencePoseAnimation_getNumOriginalFrames()
{
    return 1;
}

// @f4 0x1419af4f0  Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation.inl:20
namespace ns_hkaReferencePoseAnimation_getSizeInBytes {
class hkaAnimation
{
public:
    virtual ~hkaAnimation();
};

class hkaReferencePoseAnimation : public hkaAnimation
{
public:
    // src: PC_PDB_2019 0x1419af4f0
    virtual int getSizeInBytes() const;
};

int hkaReferencePoseAnimation::getSizeInBytes() const
{
    return 64;
}
}   // namespace ns_hkaReferencePoseAnimation_getSizeInBytes

// @f4 0x1419af500  Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation.inl:36
class hkaSkeleton;

class hkaReferencePoseAnimation
{
public:
    // src: PC_PDB_2019 0x1419af500
    virtual hkaSkeleton const* getSkeleton() const;
private:
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    hkaSkeleton const* m_skeleton;
};

hkaSkeleton const* hkaReferencePoseAnimation::getSkeleton() const
{
    return m_skeleton;
}

// @f4 0x1419af510  Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation.inl:31
struct Obj
{
    bool hkaReferencePoseAnimation_requiresSkeleton();
};

bool Obj::hkaReferencePoseAnimation_requiresSkeleton()
{
    return true;
}

// @f4 0x1419af520  Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation.inl:41
namespace ns_hkaReferencePoseAnimation_setSkeleton {
struct hkaReferencePoseAnimation;

class hkaSkeleton;
struct hkaReferencePoseAnimation
{
    uint8_t pad0[0x38];
    void* m_skeleton; // +0x38
};

struct hkReferencedObject
{
    virtual void vf0() throw();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    int m_memSizeAndRefCount; // +0x8
};

static inline void HkAddReference(void* p)
{
    hkReferencedObject* o = (hkReferencedObject*)p;
    if (((o->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word;
        word = (long*)&o->m_memSizeAndRefCount;
        int oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (0xffff & (oldVal + 1)) | (oldVal & 0xffff0000);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    hkReferencedObject* o = (hkReferencedObject*)p;
    if (((o->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m_memSizeAndRefCount;
        int32_t oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->deleteThisReferencedObject();
        }
    }
}

void hkaReferencePoseAnimation_setSkeleton(hkaReferencePoseAnimation* apArg1, void* skeleton)
{
    if (skeleton != 0)
    {
        HkAddReference(skeleton);
    }
    if ((&apArg1->m_skeleton)[0])
    {
        HkRemoveReference((&apArg1->m_skeleton)[0]);
    }
    (&apArg1->m_skeleton)[0] = skeleton;
}
}   // namespace ns_hkaReferencePoseAnimation_setSkeleton
