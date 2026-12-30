// Functions of Havok/animation/animation/playback/control/hkaAnimationControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"

// @f4 0x1419ab950  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:156
namespace ns_hkaAnimationControl_sampleTracks {
class hkQsTransformf;
struct hkaAnimationControl;
struct hkaAnimationBinding;
struct hkaAnimation;

struct hkaAnimationControl
{
    uint8_t pad0[0x10];
    float m_localTime; // +0x10
    uint8_t pad14[0x24];
    hkaAnimationBinding* m_binding; // +0x38
};

struct hkaAnimationBinding
{
    uint8_t pad0[0x18];
    hkaAnimation* m_animation; // +0x18
};

struct hkaAnimation
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void sampleTracks(float, void*, void*);
};


void hkaAnimationControl_sampleTracks(const hkaAnimationControl* apArg1, hkQsTransformf* transformTracksOut, void* floatTracksOut)
{
    apArg1->m_binding->m_animation->sampleTracks(apArg1->m_localTime, transformTracksOut, floatTracksOut);
}
}   // namespace ns_hkaAnimationControl_sampleTracks

// @f4 0x1419ab980  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:166
namespace ns_hkaAnimationControl_samplePartialTracks {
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

void hkaAnimationControl_samplePartialTracks(const hkaDefaultAnimationControl* object, unsigned int maxNumTransformTracks, hkQsTransformf* transformTracksOut, unsigned int maxNumFloatTracks, float* floatTracksOut)
{
    hkaAnimation* dispatcher = object->m_binding_m_pntr->m_animation;
    dispatcher->samplePartialTracks(object->m_localTime, maxNumTransformTracks, transformTracksOut, maxNumFloatTracks, floatTracksOut);
}
}   // namespace ns_hkaAnimationControl_samplePartialTracks

// @f4 0x1419ab9c0  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:49
namespace ns_hkaAnimationControl_setAnimationBinding {
struct hkaAnimationControl;

class hkaAnimationBinding;
struct hkaAnimationControl
{
    char pad0[0x38];
    void* m_binding; // +0x38
    void setAnimationBinding(void* apArg2);
};


void hkaAnimationControl_initWeights(void*);

struct hkReferencedObject
{
    virtual void vf1();
    virtual void vf0();
    virtual void getClassType() throw();
    virtual void deleteThisReferencedObject();
    int m_memSizeAndRefCount; // +0x8
};

static inline void HkAddReference(void* p)
{
    hkReferencedObject* o = (hkReferencedObject*)p;
    if (((o->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m_memSizeAndRefCount;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (0xffff0000 & oldVal) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    hkReferencedObject* __restrict o = (hkReferencedObject*)p;
    if (((o->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long oldVal, newVal;
        long* word = (long*)&o->m_memSizeAndRefCount;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((0xffff & newVal) == 0)
        {
            o->deleteThisReferencedObject();
        }
    }
}

void hkaAnimationControl::setAnimationBinding(void* binding)
{
    if (binding != 0)
    {
        HkAddReference(binding);
    }
    if ((&m_binding)[0] != 0)
    {
        HkRemoveReference((m_binding));
    }
    m_binding = binding;
    hkaAnimationControl_initWeights(this);
}
}   // namespace ns_hkaAnimationControl_setAnimationBinding

// @f4 0x1419aba60  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:55
namespace ns_hkaAnimationControl_addAnimationControlListener {
class hkaAnimationControlListener;
// src: PC_PDB_2019 0x1419aba60

extern char hkContainerHeapAllocator_s_alloc;
extern void hkArrayUtil_reserveMore(void*, void*, int);

// A Havok array of pointers: data, size, and the capacity with its flag bits.
struct Array
{
    void* m_data;
    int m_size;
    int m_capacity;
};

// The listener owner: its listener array at +0x40.
class hkaAnimationBinding;
struct hkaAnimationControl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* m_transformTrackWeights_m_data;
    void* unk20;
    void* m_floatTrackWeights_m_data;
    void* unk30;
    hkaAnimationBinding* m_binding;
    Array m_listeners;  // 40
    float m_motionTrackWeight;    // 50
    void addAnimationControlListener(hkaAnimationControlListener* listener);
};

// Appends a listener pointer to the owner's array, growing it by one step first when it is full.
void hkaAnimationControl::addAnimationControlListener(hkaAnimationControlListener* listener)
{
    Array& a = m_listeners;
    int n = a.m_capacity & 0x3fffffff;
    if (a.m_size == n)
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, &a, 8);
    ((void**)a.m_data)[a.m_size] = listener;
    ++a.m_size;
}
}   // namespace ns_hkaAnimationControl_addAnimationControlListener

// @f4 0x1419abb20  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:68
namespace ns_hkaAnimationControl_hasExtractedMotion {
// src: PC_PDB_2019 0x1419abb20
class hkaAnimationControl {
public:
    bool hasExtractedMotion() const;
};

bool hkaAnimationControl::hasExtractedMotion() const
{
    void* binding = *(void**)(this + 0x38);
    return binding != 0 &&
        *(void**)((char*)(*(void**)((char*)binding + 0x18)) + 0x20) != 0;
}
}   // namespace ns_hkaAnimationControl_hasExtractedMotion

// @f4 0x1419abb40  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:73
namespace ns_hkaAnimationControl_getExtractedMotionDeltaReferenceFrame {
// src: PC_PDB_2019 0x1419abb40

class hkQsTransformf;

class hkaAnimationControl
{
public:
    virtual void getExtractedMotionDeltaReferenceFrame(
        float deltaTime, hkQsTransformf& deltaMotionOut) const;

protected:
    void getExtractedMotionDeltaReferenceFrameInternal(
        float deltaTime, hkQsTransformf& deltaMotionOut, float fromTime, float toTime) const;
};

void hkaAnimationControl::getExtractedMotionDeltaReferenceFrame(
    float deltaTime, hkQsTransformf& deltaMotionOut) const
{
    getExtractedMotionDeltaReferenceFrameInternal(deltaTime, deltaMotionOut, 0.0f, 0.0f);
}
}   // namespace ns_hkaAnimationControl_getExtractedMotionDeltaReferenceFrame

// @f4 0x1419abb60  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:99
namespace ns_hkaAnimationControl_getNumberOfTransformTracks {
struct hkaAnimationControl;
struct hkaAnimationBinding;
struct hkaAnimation;

struct hkaAnimationControl
{
    uint8_t pad0[0x38];
    hkaAnimationBinding* m_binding_m_pntr; // +0x38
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


int hkaAnimationControl_getNumberOfTransformTracks(const hkaAnimationControl* apArg1)
{
    return apArg1->m_binding_m_pntr->m_animation->m_numberOfTransformTracks;
}
}   // namespace ns_hkaAnimationControl_getNumberOfTransformTracks

// @f4 0x1419abb80  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:107
namespace ns_hkaAnimationControl_getNumberOfFloatTracks {
struct hkaAnimationControl;
struct hkaAnimationBinding;
struct hkaAnimation;

struct hkaAnimationControl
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


int hkaAnimationControl_getNumberOfFloatTracks(const hkaAnimationControl* apArg1)
{
    return apArg1->m_binding->m_animation->m_numberOfFloatTracks;
}
}   // namespace ns_hkaAnimationControl_getNumberOfFloatTracks

// @f4 0x1419abba0  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:114
namespace ns_hkaAnimationControl_getNumTransformTrackToBoneIndices {
struct hkaAnimationControl;
struct hkaAnimationBinding;

struct hkaAnimationControl
{
    uint8_t pad0[0x38];
    hkaAnimationBinding* m_binding; // +0x38
};

struct hkaAnimationBinding
{
    uint8_t pad0[0x28];
    int m_transformTrackToBoneIndices_m_size; // +0x28
};


int hkaAnimationControl_getNumTransformTrackToBoneIndices(const hkaAnimationControl* apArg1)
{
    return apArg1->m_binding->m_transformTrackToBoneIndices_m_size;
}
}   // namespace ns_hkaAnimationControl_getNumTransformTrackToBoneIndices

// @f4 0x1419abbb0  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:121
namespace ns_hkaAnimationControl_getTransformTrackToBoneIndices {
struct hkaAnimationControl;
struct hkaAnimationBinding;

struct hkaAnimationControl
{
    uint8_t pad0[0x38];
    hkaAnimationBinding* m_binding; // +0x38
};

struct hkaAnimationBinding
{
    uint8_t pad0[0x20];
    void* m_transformTrackToBoneIndices_m_data; // +0x20
};


void* hkaAnimationControl_getTransformTrackToBoneIndices(const hkaAnimationControl* apArg1)
{
    return apArg1->m_binding->m_transformTrackToBoneIndices_m_data;
}
}   // namespace ns_hkaAnimationControl_getTransformTrackToBoneIndices

// @f4 0x1419abbc0  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:128
namespace ns_hkaAnimationControl_getNumFloatTrackToFloatSlotIndices {
struct hkaAnimationControl;
struct hkaAnimationBinding;

struct hkaAnimationControl
{
    uint8_t pad0[0x38];
    hkaAnimationBinding* m_binding_m_pntr; // +0x38
};

struct hkaAnimationBinding
{
    uint8_t pad0[0x38];
    int m_floatTrackToFloatSlotIndices_m_size; // +0x38
};


int hkaAnimationControl_getNumFloatTrackToFloatSlotIndices(const hkaAnimationControl* apArg1)
{
    return apArg1->m_binding_m_pntr->m_floatTrackToFloatSlotIndices_m_size;
}
}   // namespace ns_hkaAnimationControl_getNumFloatTrackToFloatSlotIndices

// @f4 0x1419abbd0  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:135
namespace ns_hkaAnimationControl_getFloatTrackToFloatSlotIndices {
struct hkaAnimationControl;
struct hkaAnimationBinding;

struct hkaAnimationControl
{
    uint8_t pad0[0x38];
    hkaAnimationBinding* m_binding; // +0x38
};

struct hkaAnimationBinding
{
    uint8_t pad0[0x30];
    void* m_floatTrackToFloatSlotIndices_m_data; // +0x30
};


void* hkaAnimationControl_getFloatTrackToFloatSlotIndices(const hkaAnimationControl* apArg1)
{
    return apArg1->m_binding->m_floatTrackToFloatSlotIndices_m_data;
}
}   // namespace ns_hkaAnimationControl_getFloatTrackToFloatSlotIndices

// @f4 0x1419abbe0  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:142
namespace ns_hkaAnimationControl_getNumPartitionIndices {
struct hkaAnimationControl;
struct hkaAnimationBinding;

struct hkaAnimationControl
{
    uint8_t pad0[0x38];
    hkaAnimationBinding* m_binding; // +0x38
};

struct hkaAnimationBinding
{
    uint8_t pad0[0x48];
    int m_partitionIndices_m_size; // +0x48
};


int hkaAnimationControl_getNumPartitionIndices(const hkaAnimationControl* apArg1)
{
    return apArg1->m_binding->m_partitionIndices_m_size;
}
}   // namespace ns_hkaAnimationControl_getNumPartitionIndices

// @f4 0x1419abbf0  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:149
namespace ns_hkaAnimationControl_getPartitionIndices {
struct hkaAnimationControl;
struct hkaAnimationBinding;

struct hkaAnimationControl
{
    uint8_t pad0[0x38];
    hkaAnimationBinding* m_binding; // +0x38
};

struct hkaAnimationBinding
{
    uint8_t pad0[0x40];
    void* m_partitionIndices_m_data; // +0x40
};


void* hkaAnimationControl_getPartitionIndices(const hkaAnimationControl* apArg1)
{
    return apArg1->m_binding->m_partitionIndices_m_data;
}
}   // namespace ns_hkaAnimationControl_getPartitionIndices

// @f4 0x1419abc00  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:175
namespace ns_hkaAnimationControl_getSkeletonMapper {
// src: PC_PDB_2019 0x1419abc00

// hkaAnimationControl::getSkeletonMapper - virtual slot 17.
// The control has no skeleton mapper to hand out here, so it returns null.

class hkaSkeletonMapper;

class hkaAnimationControl
{
public:
    virtual const hkaSkeletonMapper* getSkeletonMapper() const;
};

const hkaSkeletonMapper* hkaAnimationControl::getSkeletonMapper() const
{
    return 0;
}
}   // namespace ns_hkaAnimationControl_getSkeletonMapper

// @f4 0x1419abc10  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:78
namespace ns_hkaAnimationControl_getExtractedMotionDeltaReferenceFrameInternal {
// src: PC_PDB_2019 0x1419abc10

extern __m128 g_vectorfConstants_3_m128_f32_0;    // the unit scale triple
extern __m128 g_vectorfConstants_32_m128_f32_0;    // the identity rotation




class hkaAnimation;

// An animation samples the motion delta between two times.
class hkaAnimation
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void getExtractedMotionDelta( float localTime, float futureLocalTime, int loops,
                                          hkQsTransformf& deltaMotionOut, float cropStartAmount,
                                          float cropEndAmount ) const;
};

class hkaAnimationBinding
{
public:
    void* m_vtable;                     // 0x00
    int m_referenceCount;               // 0x08
    int m_pad0c;                        // 0x0c
    void* m_pad10;                      // 0x10
    const hkaAnimation* m_animation;    // 0x18
};

struct hkArrayStub
{
    void* m_data;       // 0x00
    int m_size;         // 0x08
    int m_capacity;     // 0x0c
};

class hkaAnimationControl
{
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void getFutureLocalTimeAndNumLoops( float deltaTime, float& futureLocalTime, int& loops ) const;

    void getExtractedMotionDeltaReferenceFrameInternal( float deltaTime, hkQsTransformf& deltaMotionOut,
                                                        float cropStartAmount, float cropEndAmount ) const;

    int m_referenceCount;                    // 0x08
    float m_pad0c;                           // 0x0c
    float m_localTime;                       // 0x10
    float m_weight;                          // 0x14
    hkArrayStub m_transformTrackWeights;     // 0x18
    hkArrayStub m_floatTrackWeights;         // 0x28
    const hkaAnimationBinding* m_binding;    // 0x38
    hkArrayStub m_listeners;                 // 0x40
    float m_motionTrackWeight;               // 0x50
};

bool hkaAnimationControl_hasExtractedMotion( const hkaAnimationControl* pControl );  // hkaAnimationControl::hasExtractedMotion

void hkaAnimationControl::getExtractedMotionDeltaReferenceFrameInternal(
    float deltaTime, hkQsTransformf& deltaMotionOut, float cropStartAmount, float cropEndAmount ) const
{
    if ( !hkaAnimationControl_hasExtractedMotion( this ) )
    {
        deltaMotionOut.setIdentity();
        return;
    }

    float futureLocalTime;
    int loops;
    getFutureLocalTimeAndNumLoops( deltaTime, futureLocalTime, loops );

    const hkaAnimation* animation = m_binding->m_animation;
    animation->getExtractedMotionDelta( m_localTime, futureLocalTime, loops, deltaMotionOut,
                                        cropStartAmount, cropEndAmount );
}
}   // namespace ns_hkaAnimationControl_getExtractedMotionDeltaReferenceFrameInternal

// @f4 0x1419abcd0  Havok/animation/animation/playback/control/hkaAnimationControl.cpp:34
// src: PC_PDB_2019 0x1419abcd0

class hkaAnimationBinding;
class hkaAnimationControl;

class hkaAnimation
{
public:
    virtual ~hkaAnimation() {}
    int m_reserved08[4];                 // 0x08 .. 0x18
    int m_numTransformTracks;            // 0x18
    int m_numFloatTracks;                // 0x1c
};

class hkaAnimationBinding
{
public:
    virtual ~hkaAnimationBinding() {}
    char m_reserved08[0x10];             // 0x08 .. 0x18
    hkaAnimation const* m_animation;     // 0x18
};

class hkaAnimationControl : public hkReferencedObject
{
public:
    float m_localTime;                                              // 0x10
    float m_weight;                                                 // 0x14
    hkArray<unsigned char, hkContainerHeapAllocator> m_transformTrackWeights; // 0x18
    hkArray<unsigned char, hkContainerHeapAllocator> m_floatTrackWeights;     // 0x28
    hkaAnimationBinding const* m_binding;                           // 0x38
    hkArray<hkaAnimationControl*, hkContainerHeapAllocator> m_listeners;      // 0x40
    float m_motionTrackWeight;                                      // 0x50

protected:
    void initWeights();
};

void hkaAnimationControl::initWeights()
{
    if (m_binding)
    {
        m_transformTrackWeights.reserve(16);
        m_transformTrackWeights.setSize(m_binding->m_animation->m_numTransformTracks, (unsigned char)0xff);
        m_floatTrackWeights.reserve(16);
        m_floatTrackWeights.setSize(m_binding->m_animation->m_numFloatTracks, (unsigned char)0xff);
    }
}

// @f4 0x1419abf20  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkaAnimationControlListener_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419abf20)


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
}   // namespace ns_hkArray_hkaAnimationControlListener_hkContainerHeapAllocator_dtor

// @f4 0x1419abf90  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkaAnimationBinding_dtor_hkaAnimationControl {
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

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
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
}   // namespace ns_hkRefPtr_hkaAnimationBinding_dtor_hkaAnimationControl

// @f4 0x1419abff0  Havok/animation/animation/playback/control/hkaAnimationControl.h:23
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaAnimationControl_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419ac050
namespace ns_hkaAnimationControl_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaAnimationControl_dtor(void* self);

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
    hkaAnimationControl_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkaAnimationControl_scalar_deleting_dtor

// @f4 0x1419ac0b0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkaAnimationControlListener_clearAndDeallocate {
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

void hkArrayBase_hkaAnimationControlListener_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkaAnimationControlListener_clearAndDeallocate

// @f4 0x1419ac110  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkaAnimationControlListener_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkaAnimationControlListener;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1419ac110
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkaAnimationControlListener*>::_pushBack(hkMemoryAllocator& alloc, hkaAnimationControlListener* const& t);
}   // namespace ns_hkArrayBase_hkaAnimationControlListener_pushBack

// @f4 0x1419ac170  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkaAnimationControlListener {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ac170)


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
}   // namespace ns_hkArray_clearAndDeallocate_hkaAnimationControlListener

// @f4 0x1419ac230  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkaAnimationControlListener_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkaAnimationControlListener_hkContainerHeapAllocator_pushBack
