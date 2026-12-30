// Functions of Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"

// @f4 0x1418df940  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.cpp:72
namespace ns_hkaDefaultAnimationControl_dtor {
struct hkaDefaultAnimationControl;
struct hkMemoryAllocator;

class hkaDefaultAnimationControlMapperData;
struct hkaDefaultAnimationControl
{
    void* m0; // +0x0
    uint8_t pad8[0xa0];
    void* m_defaultListeners_m_data; // +0xa8
    int m_defaultListeners_m_size; // +0xb0
    int m_defaultListeners_m_capacityAndFlags; // +0xb4
    hkaDefaultAnimationControlMapperData* m_mapper; // +0xb8
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkaDefaultAnimationControl_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkaAnimationControl_dtor(hkaDefaultAnimationControl*);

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

void hkaDefaultAnimationControl_dtor(hkaDefaultAnimationControl* apArg1)
{
    void* value = apArg1->m_mapper;
    apArg1->m0 = hkaDefaultAnimationControl_vftable;
    if (value != 0)
    {
        HkRemoveReference(value);
    }
    int value2 = apArg1->m_defaultListeners_m_capacityAndFlags;
    apArg1->m_defaultListeners_m_size = 0;
    if (value2 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_defaultListeners_m_data, (value2 & 0x3fffffff) * 8);
    }
    apArg1->m_defaultListeners_m_data = 0;
    apArg1->m_defaultListeners_m_capacityAndFlags = 0x80000000;
    hkaAnimationControl_dtor(apArg1);
}
}   // namespace ns_hkaDefaultAnimationControl_dtor

// @f4 0x1418dfee0  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.cpp:293
struct Node {
    char pad00[0xb8];
    Node* unkB8;
};

struct Inner {
    char pad00[0x10];
    void* unk10;
};

void* hkaDefaultAnimationControl_getSkeletonMapper(Node* node)
{
    Node* inner = node->unkB8;
    if (inner == 0)
        return 0;
    return ((Inner*)inner)->unk10;
}

// @f4 0x1418dffc0  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.cpp:337
namespace ns_hkaDefaultAnimationControl_getNumberOfTransformTracks {
struct hkaDefaultAnimationControl;
struct hkaAnimationBinding;
struct hkaAnimation;
struct hkaDefaultAnimationControlMapperData;

struct hkaDefaultAnimationControl
{
    uint8_t pad0[0x38];
    hkaAnimationBinding* m_binding_m_pntr; // +0x38
    uint8_t pad40[0x78];
    hkaDefaultAnimationControlMapperData* m_mapper; // +0xb8
};

struct hkaAnimationBinding
{
    uint8_t pad0[0x18];
    hkaAnimation* m_animation; // +0x18
};

struct hkaAnimation
{
    uint8_t pad0[0x18];
    int m_numberOfTransformTracks; // +0x18
};

struct hkaDefaultAnimationControlMapperData
{
    uint8_t pad0[0x40];
    int m_dstTrackToBoneIndices_m_size; // +0x40
};


int hkaDefaultAnimationControl_getNumberOfTransformTracks(const hkaDefaultAnimationControl* apArg1)
{
    if (apArg1->m_mapper == 0)
    {
        return apArg1->m_binding_m_pntr->m_animation->m_numberOfTransformTracks;
    }
    return apArg1->m_mapper->m_dstTrackToBoneIndices_m_size;
}
}   // namespace ns_hkaDefaultAnimationControl_getNumberOfTransformTracks

// @f4 0x1418dfff0  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.cpp:342
namespace ns_hkaDefaultAnimationControl_getNumberOfFloatTracks {
struct hkaDefaultAnimationControl;
struct hkaAnimationBinding;
struct hkaAnimation;

struct hkaDefaultAnimationControl
{
    uint8_t pad0[0x38];
    hkaAnimationBinding* m_binding; // +0x38
};

struct hkaAnimationBinding
{
    uint8_t pad0[0x18];
    hkaAnimation* m_animation; // +0x18
};

struct hkaAnimation
{
    uint8_t pad0[0x1c];
    int m_numberOfFloatTracks; // +0x1c
};


int hkaDefaultAnimationControl_getNumberOfFloatTracks(const hkaDefaultAnimationControl* apArg1)
{
    return apArg1->m_binding->m_animation->m_numberOfFloatTracks;
}
}   // namespace ns_hkaDefaultAnimationControl_getNumberOfFloatTracks

// @f4 0x1418e0010  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.cpp:347
namespace ns_hkaDefaultAnimationControl_getNumTransformTrackToBoneIndices {
struct hkaDefaultAnimationControl;
struct hkaAnimationBinding;
struct hkaDefaultAnimationControlMapperData;

struct hkaDefaultAnimationControl
{
    uint8_t pad0[0x38];
    hkaAnimationBinding* m_binding; // +0x38
    uint8_t pad40[0x78];
    hkaDefaultAnimationControlMapperData* m_mapper; // +0xb8
};

struct hkaAnimationBinding
{
    uint8_t pad0[0x28];
    int m_transformTrackToBoneIndices_m_size; // +0x28
};

struct hkaDefaultAnimationControlMapperData
{
    uint8_t pad0[0x40];
    int m_dstTrackToBoneIndices_m_size; // +0x40
};


int hkaDefaultAnimationControl_getNumTransformTrackToBoneIndices(const hkaDefaultAnimationControl* apArg1)
{
    if (apArg1->m_mapper == 0)
    {
        return apArg1->m_binding->m_transformTrackToBoneIndices_m_size;
    }
    return apArg1->m_mapper->m_dstTrackToBoneIndices_m_size;
}
}   // namespace ns_hkaDefaultAnimationControl_getNumTransformTrackToBoneIndices

// @f4 0x1418e0030  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.cpp:352
namespace ns_hkaDefaultAnimationControl_getTransformTrackToBoneIndices {
struct hkaDefaultAnimationControl;
struct hkaAnimationBinding;
struct hkaDefaultAnimationControlMapperData;

struct hkaDefaultAnimationControl
{
    uint8_t pad0[0x38];
    hkaAnimationBinding* m_binding; // +0x38
    uint8_t pad40[0x78];
    hkaDefaultAnimationControlMapperData* m_mapper; // +0xb8
};

struct hkaAnimationBinding
{
    uint8_t pad0[0x20];
    void* m_transformTrackToBoneIndices_m_data; // +0x20
};

struct hkaDefaultAnimationControlMapperData
{
    uint8_t pad0[0x38];
    void* m_dstTrackToBoneIndices_m_data; // +0x38
};


void* hkaDefaultAnimationControl_getTransformTrackToBoneIndices(const hkaDefaultAnimationControl* apArg1)
{
    if (apArg1->m_mapper == 0)
    {
        return apArg1->m_binding->m_transformTrackToBoneIndices_m_data;
    }
    return apArg1->m_mapper->m_dstTrackToBoneIndices_m_data;
}
}   // namespace ns_hkaDefaultAnimationControl_getTransformTrackToBoneIndices

// @f4 0x1418e0220  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.cpp:399
namespace ns_hkaDefaultAnimationControl_samplePartialTracks {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkQsTransformf;

struct hkaAnimation {
    virtual void unknown000();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void sampleTracks();
    virtual void samplePartialTracks(float reference, unsigned int trackCount, hkQsTransformf* transforms, unsigned int count, float* weights);
};

struct hkaAnimationBinding {
    uint8_t unknown000[0x18];
    hkaAnimation* m_animation;
};

struct hkaDefaultAnimationControl {
    uint8_t unknown000[0x10];
    float m_localTime;
    uint8_t unknown014[0x24];
    hkaAnimationBinding* m_binding_m_pntr;
};

void hkaDefaultAnimationControl_samplePartialTracks(const hkaDefaultAnimationControl* object, unsigned int maxNumTransformTracks, hkQsTransformf* transformTracksOut, unsigned int maxNumFloatTracks, float* floatTracksOut)
{
    hkaAnimation* dispatcher = object->m_binding_m_pntr->m_animation;
    dispatcher->samplePartialTracks(object->m_localTime, maxNumTransformTracks, transformTracksOut, maxNumFloatTracks, floatTracksOut);
}
}   // namespace ns_hkaDefaultAnimationControl_samplePartialTracks

// @f4 0x1418e0260  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.cpp:410
namespace ns_hkaDefaultAnimationControl_getExtractedMotionDeltaReferenceFrame {
typedef int8_t hkInt8;
typedef uint8_t hkUint8;
typedef int16_t hkInt16;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

class hkBool
{
public:
    char m_bool;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

template<typename T>
class hkRefPtr
{
public:
    T* m_pntr;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbVariableBindingSet;
class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbEventPayload;
class hkbCustomIdSelector;
class hkbTransitionEffect;
class hkbCondition;
class hkbStateListener;
class hkbStateMachineEventPropertyArray;
enum hkbNodeType {};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    enum CloneState {};

    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGeneratorPartitionInfo
{
public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4]; // the Havok header's own member
};

class hkbClipTriggerArray;
class hkaDefaultAnimationControlListener;
class hkaDefaultAnimationControlMapperData;
class hkaAnimationBinding;
class hkaAnimationControlListener;

class hkVector4f
{
public:
    hkVector4f& operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
        return *this;
    }

    __m128 m_quad;
};

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline float max2(float x, float y) { return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&y))); }
    __forceinline int hkFloatToInt(const float& r) { return _mm_cvtt_ss2si(_mm_load_ss(&r)); }
}

class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};

    hkEnum<AnimationType, int> m_type;
    float m_duration;
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    void mapExtractedMotion(const hkQsTransformf& deltaMotionIn, hkQsTransformf& deltaMotionOut) const;
};

class hkaDefaultAnimationControlMapperData : public hkReferencedObject
{
public:
    hkaDefaultAnimationControlMapperData(const hkaSkeletonMapper* mapper, const hkaAnimationBinding* binding);

    static void* operator new(size_t nbytes) throw();
    static void operator delete(void* p, size_t nbytes);

    hkRefPtr<const hkaSkeletonMapper> m_mapper;
};

class hkaAnimationControl : public hkReferencedObject
{
public:
protected:
    void getExtractedMotionDeltaReferenceFrameInternal(float deltaTime, hkQsTransformf& deltaMotionOut, float cropStartAmountLocalTime, float cropEndAmountLocalTime) const;

public:
    float m_localTime;
    float m_weight;
    hkArray<hkUint8, hkContainerHeapAllocator> m_transformTrackWeights;
    hkArray<hkUint8, hkContainerHeapAllocator> m_floatTrackWeights;
    hkRefPtr<const hkaAnimationBinding> m_binding;
    hkArray<hkaAnimationControlListener*, hkContainerHeapAllocator> m_listeners;
    float m_motionTrackWeight;
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    enum EaseStatus {};

    virtual void getExtractedMotionDeltaReferenceFrame(float deltaTime, hkQsTransformf& deltaMotionOut) const;

    float m_masterWeight;
    float m_playbackSpeed;
    hkUint32 m_overflowCount;
    hkUint32 m_underflowCount;
    int m_maxCycles;
    hkVector4f m_easeInCurve;
    hkVector4f m_easeOutCurve;
    float m_easeInvDuration;
    float m_easeT;
    EaseStatus m_easeStatus;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    hkArray<hkaDefaultAnimationControlListener*, hkContainerHeapAllocator> m_defaultListeners;
    hkaDefaultAnimationControlMapperData* m_mapper;
};

// The extracted motion over deltaTime within the crop, mapped through the skeleton mapper when there is one.
// src: PC_PDB_2019 0x1418e0260
void hkaDefaultAnimationControl::getExtractedMotionDeltaReferenceFrame(float deltaTime, hkQsTransformf& deltaMotionOut) const
{
    hkQsTransformf deltaMotion;
    getExtractedMotionDeltaReferenceFrameInternal(deltaTime, deltaMotion, m_cropStartAmountLocalTime, m_cropEndAmountLocalTime);
    if (!m_mapper)
        deltaMotionOut = deltaMotion;
    else
        m_mapper->m_mapper.m_pntr->mapExtractedMotion(deltaMotion, deltaMotionOut);
}
}   // namespace ns_hkaDefaultAnimationControl_getExtractedMotionDeltaReferenceFrame

// @f4 0x1418e02f0  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.cpp:320
namespace ns_hkaDefaultAnimationControlMapperData_ctor {
extern "C" void* hkaDefaultAnimationControlMapperData_vftable;
extern "C" void hkaSkeletonMapper_initializeBindingMaps(const class hkaSkeletonMapper*, const class hkaAnimationBinding*,
                              struct hkArray&, struct hkArray&, struct hkArray&);

class hkaSkeletonMapper
{
public:
    unsigned __int64 m_data;
    unsigned short m_low;
    unsigned short m_state;
};

class hkaAnimationBinding
{
};

struct hkArray
{
    void* m_data;
    int m_size;
    int m_capacity;
};

class hkaDefaultAnimationControlMapperData
{
public:
    void* m_vtable;
    int m_flags;
    hkaSkeletonMapper* m_mapper;
    hkArray m_first;
    hkArray m_second;
    hkArray m_third;

    // src: PC_PDB_2019 0x1418e02f0
    hkaDefaultAnimationControlMapperData(const hkaSkeletonMapper* mapper, const hkaAnimationBinding* binding);
};

hkaDefaultAnimationControlMapperData::hkaDefaultAnimationControlMapperData(
    const hkaSkeletonMapper* mapper, const hkaAnimationBinding* binding)
{
    hkArray* third = &m_third;
    hkArray* second = &m_second;
    hkArray* first = &m_first;
    m_flags = 0xffff0001;
    m_vtable = &hkaDefaultAnimationControlMapperData_vftable;
    first->m_capacity = 0x80000000;
    first->m_data = 0;
    first->m_size = 0;
    second->m_data = 0;
    second->m_size = 0;
    second->m_capacity = 0x80000000;
    third->m_data = 0;
    third->m_size = 0;
    third->m_capacity = 0x80000000;
    m_mapper = (hkaSkeletonMapper*)mapper;
    if (mapper->m_state != 0)
    {
        long* counter = (long*)&mapper->m_low;
        unsigned long expected;
        unsigned long desired;
        do
        {
            expected = *(unsigned long*)counter;
            unsigned long mixed = (expected + 1) ^ expected;
            desired = (mixed & 0xffff) ^ expected;
        } while (_InterlockedCompareExchange(counter, (long)desired, (long)expected) != (long)expected);
    }
    hkaSkeletonMapper_initializeBindingMaps(mapper, binding, *first, *second, *third);
}
}   // namespace ns_hkaDefaultAnimationControlMapperData_ctor

// @f4 0x1418e0500  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkaDefaultAnimationControlListener_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e0500)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkaDefaultAnimationControlListener_hkContainerHeapAllocator_dtor

// @f4 0x1418e0570  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaDefaultAnimationControl_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418e05c0  Havok/animation/animation/playback/control/default/hkaDefaultAnimationControl.h:221
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaDefaultAnimationControlMapperData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418e0610  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkaAnimationBinding_operator_assign_hkaDefaultAnimationControl {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418e0610
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkaAnimationBinding_operator_assign_hkaDefaultAnimationControl

// @f4 0x1418e06b0
namespace ns_hkaDefaultAnimationControl_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaDefaultAnimationControl_dtor(void* self);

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
    hkaDefaultAnimationControl_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkaDefaultAnimationControl_scalar_deleting_dtor

// @f4 0x1418e0710
namespace ns_hkaDefaultAnimationControlMapperData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaDefaultAnimationControlMapperData_dtor(void* self);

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
    hkaDefaultAnimationControlMapperData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkaDefaultAnimationControlMapperData_scalar_deleting_dtor

// @f4 0x1418e0770  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkaDefaultAnimationControlListener_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkaDefaultAnimationControlListener_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkaDefaultAnimationControlListener_clearAndDeallocate

// @f4 0x1418e07e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkaDefaultAnimationControlListener {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e07e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkaDefaultAnimationControlListener
