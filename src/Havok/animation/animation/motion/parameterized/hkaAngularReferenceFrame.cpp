// Functions of Havok/animation/animation/motion/parameterized/hkaAngularReferenceFrame in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include "havok_base.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "types/hkaAnimatedReferenceFrame.h"

// @f4 0x141f9dc90  Havok/animation/animation/motion/parameterized/hkaAngularReferenceFrame.cpp:28
namespace ns_hkaAngularReferenceFrame_ctor_hkaDefaultAnimatedReferenceFrame {
class hkaDefaultAnimatedReferenceFrame;
struct hkaAngularReferenceFrame;

class hkVector4f;
struct hkaAngularReferenceFrame
{
    void* m0;
    uint32_t m_memSizeAndRefCount;
    uint8_t padc[0x4];
    unsigned char m_frameType;
    int8_t pad11[0x37];
    hkVector4f* m_referenceFrameSamples_m_data;
    uint32_t m_referenceFrameSamples_m_size;
    unsigned int m_referenceFrameSamples_m_capacityAndFlags;
};

extern uint8_t hkaParameterizedReferenceFrame_vftable[];
extern unsigned char hkaAngularReferenceFrame_vftable[];
void hkaAngularReferenceFrame_initialize(hkaAngularReferenceFrame*, void*);
void hkaDefaultAnimatedReferenceFrame_operator_assign(hkaAngularReferenceFrame*, void*);

hkaAngularReferenceFrame* hkaAngularReferenceFrame_ctor_hkaDefaultAnimatedReferenceFrame(hkaAngularReferenceFrame* apArg1, void* baseReferenceFrame)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m_frameType = 1;
    (&apArg1->m_referenceFrameSamples_m_data)[0] = 0;
    (&apArg1->m_referenceFrameSamples_m_size)[0] = 0;
    (&apArg1->m_referenceFrameSamples_m_capacityAndFlags)[0] = 0x80000000;
    void* vft = hkaParameterizedReferenceFrame_vftable;
    hkaAngularReferenceFrame* self = apArg1;
    (&self->m0)[0] = vft;
    void* base;
    base = baseReferenceFrame;
    hkaDefaultAnimatedReferenceFrame_operator_assign(self, base);
    self->m0 = hkaAngularReferenceFrame_vftable;
    self->m_frameType = 2;
    hkaAngularReferenceFrame_initialize(self, base);
    return self;
}
}   // namespace ns_hkaAngularReferenceFrame_ctor_hkaDefaultAnimatedReferenceFrame

// @f4 0x141f9dd00  Havok/animation/animation/motion/parameterized/hkaAngularReferenceFrame.cpp:53
namespace ns_hkaAngularReferenceFrame_ctor_hkFinishLoadedObjectFlag {
struct hkaAngularReferenceFrame;

struct hkaAngularReferenceFrame
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m_frameType; // +0x10
};

extern unsigned char hkaAngularReferenceFrame_vftable[];

hkaAngularReferenceFrame* hkaAngularReferenceFrame_ctor_hkFinishLoadedObjectFlag(hkaAngularReferenceFrame* apArg1)
{
    apArg1->m_frameType = 2;
    apArg1->m0 = hkaAngularReferenceFrame_vftable;
    return apArg1;
}
}   // namespace ns_hkaAngularReferenceFrame_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f9dd20  Havok/animation/animation/motion/parameterized/hkaAngularReferenceFrame.cpp:57
class hkaDefaultAnimatedReferenceFrame:public hkaAnimatedReferenceFrame {
 hkVector4f m_up,m_forward;float m_duration;hkArray<hkVector4f,hkContainerHeapAllocator> m_referenceFrameSamples;
public:virtual float getDuration()const;
};
class hkaParameterizedReferenceFrame:public hkaDefaultAnimatedReferenceFrame {};
class hkaAngularReferenceFrame:public hkaParameterizedReferenceFrame {
 float m_topAngle,m_radius;
public:virtual void getParameters(hkVector4f&)const;
};
// src: PC_PDB_2019 0x141f9dd20
void hkaAngularReferenceFrame::getParameters(hkVector4f& outParamVec)const {
 float durationValue=getDuration(); hkSimdFloat32 radius;radius.setFromFloat(m_radius); hkSimdFloat32 duration;duration.setFromFloat(durationValue); hkSimdFloat32 invDuration;invDuration.setReciprocal<HK_ACC_23_BIT,HK_DIV_IGNORE>(duration);
 hkSimdFloat32 angle;angle.setFromFloat(m_topAngle);
 hkSimdFloat32 absAngle;absAngle.setAbs(angle);
 if(absAngle.isGreaterEqual(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {absAngle.mul(radius);angle.mul(invDuration);absAngle.mul(invDuration);} else {absAngle=invDuration;angle.setZero();absAngle.mul(radius);} outParamVec.set(angle,absAngle,hkSimdFloat32::getConstant<HK_QUADREAL_0>(),hkSimdFloat32::getConstant<HK_QUADREAL_0>());
}

// @f4 0x141f9ddc0  Havok/animation/animation/motion/parameterized/hkaAngularReferenceFrame.cpp:80
namespace ns_hkaAngularReferenceFrame_getDistanceCovered {
// src: PC_PDB_2019 0x141f9ddc0

extern "C" const __m128 g_vectorfConstants_3_m128_f32_0;

// Stand-in for hkaAngularReferenceFrame (112 bytes): only the two fields
// this function reads.
class hkaAngularReferenceFrame
{
public:
    virtual float getDistanceCovered() const;

    char m_lead[0x58];
    float m_topAngle;   // +0x60
    float m_radius;     // +0x64
};

float hkaAngularReferenceFrame::getDistanceCovered() const
{
    __m128 k = g_vectorfConstants_3_m128_f32_0;
    __m128 a = _mm_load_ss(&m_topAngle);
    __m128 r = _mm_load_ss(&m_radius);
    a = _mm_shuffle_ps(a, a, 0);
    r = _mm_shuffle_ps(r, r, 0);
    r = _mm_add_ps(r, k);
    a = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(a), 1), 1));
    a = _mm_add_ps(a, k);
    a = _mm_mul_ps(a, r);
    return _mm_cvtss_f32(a);
}
}   // namespace ns_hkaAngularReferenceFrame_getDistanceCovered

// @f4 0x141f9de00  Havok/animation/animation/motion/parameterized/hkaAngularReferenceFrame.cpp:33
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkaAngularReferenceFrame_initialize {
// Bind the stock Havok square-root constants used in this unit.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const = 0;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
                                        float cropStart, float cropEnd) const = 0;
    virtual float getDuration() const = 0;

protected:
    hkUint8 m_frameType;
};

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
public:
    const hkVector4f& getUp() const { return m_up; }
    const hkVector4f& getForward() const { return m_forward; }
    int getNumSamples() const { return m_referenceFrameSamples.getSize(); }

protected:
    hkVector4f m_up;
    hkVector4f m_forward;
    float m_duration;
    hkArray<hkVector4f> m_referenceFrameSamples;
};

class hkaParameterizedReferenceFrame : public hkaDefaultAnimatedReferenceFrame
{
public:
    virtual void getParameters(hkVector4f& parameters) const = 0;
    virtual float getDistanceCovered() const = 0;
};

class hkaAngularReferenceFrame : public hkaParameterizedReferenceFrame
{
    void initialize(const hkaDefaultAnimatedReferenceFrame* frame);

    float m_angle;
    float m_radius;
};

class hkaParameterizeAnimationUtil
{
public:
    static hkBool computeTurnParameters(const hkaAnimatedReferenceFrame* frame, float sampleInterval,
                                        const hkVector4f& right, const hkVector4f& forward,
                                        const hkVector4f& up, float& angle, float& radius,
                                        hkVector4f& turnCenter);
    static void computeMovementDisplacement(const hkaAnimatedReferenceFrame* frame,
                                            const hkVector4f& up, hkVector4f& displacement);
};

extern "C" const float real_3db2b8c3;

// src: PC_PDB_2019 0x141f9de00
void hkaAngularReferenceFrame::initialize(const hkaDefaultAnimatedReferenceFrame* baseReferenceFrame)
{
    const int sampleCount = baseReferenceFrame->getNumSamples();
    const float sampleInterval = baseReferenceFrame->getDuration() / static_cast<float>(sampleCount);
    const hkVector4f& forward = baseReferenceFrame->getForward();
    const hkVector4f& up = baseReferenceFrame->getUp();
    hkVector4f side;
    const __m128 forwardDirection = forward.getQuad();
    const __m128 upDirection = up.getQuad();
    const int cycle = _MM_SHUFFLE(3, 0, 2, 1);
    const __m128 crossA = _mm_mul_ps(_mm_shuffle_ps(upDirection, upDirection, cycle), forwardDirection);
    const __m128 crossB = _mm_mul_ps(_mm_shuffle_ps(forwardDirection, forwardDirection, cycle), upDirection);
    const __m128 difference = _mm_sub_ps(crossA, crossB);
    side.m_quad = _mm_shuffle_ps(difference, difference, cycle);
    hkVector4f radiusDir;
    const hkBool wasCircleComputed = hkaParameterizeAnimationUtil::computeTurnParameters(
        baseReferenceFrame, sampleInterval, side, forward, up, m_angle, m_radius, radiusDir);
    if (wasCircleComputed && hkMath::fabs(m_angle) >= real_3db2b8c3)
        return;

    hkVector4f movementDir;
    hkaParameterizeAnimationUtil::computeMovementDisplacement(baseReferenceFrame, up, movementDir);
    movementDir.length<3>().store<1>(&m_radius);
    m_angle = 0.0f;
}
}   // namespace ns_hkaAngularReferenceFrame_initialize
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f9dfa0  Havok/animation/animation/motion/parameterized/hkaParameterizedReferenceFrame.h:26
namespace ns_hkaParameterizedReferenceFrame_ctor_MotionExtractionOptions {
struct hkaParameterizedReferenceFrame;

struct hkaParameterizedReferenceFrame
{
    void* m0; // +0x0
};

extern unsigned char hkaParameterizedReferenceFrame_vftable[];
void hkaDefaultAnimatedReferenceFrame_ctor_MotionExtractionOptions(void*, void*, int);

void* hkaParameterizedReferenceFrame_ctor(hkaParameterizedReferenceFrame* apArg1, void* options)
{
    hkaDefaultAnimatedReferenceFrame_ctor_MotionExtractionOptions(apArg1, options, hkaAnimatedReferenceFrame::REFERENCE_FRAME_PARAMETRIC);
    apArg1->m0 = hkaParameterizedReferenceFrame_vftable;
    return apArg1;
}
}   // namespace ns_hkaParameterizedReferenceFrame_ctor_MotionExtractionOptions

// @f4 0x141f9e030
namespace ns_hkaAngularReferenceFrame_dtor {
struct hkaAngularReferenceFrame;
struct hkMemoryAllocator;

class hkVector4f;
struct hkaAngularReferenceFrame
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    hkVector4f* m_referenceFrameSamples_m_data; // +0x48
    int m_referenceFrameSamples_m_size; // +0x50
    int m_referenceFrameSamples_m_capacityAndFlags; // +0x54
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkaParameterizedReferenceFrame_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkaAngularReferenceFrame_dtor(hkaAngularReferenceFrame* apArg1)
{
    apArg1->m0 = hkaParameterizedReferenceFrame_vftable;
    int value = (&apArg1->m_referenceFrameSamples_m_capacityAndFlags)[0];
    apArg1->m_referenceFrameSamples_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_referenceFrameSamples_m_data, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m_referenceFrameSamples_m_data = 0;
    apArg1->m_referenceFrameSamples_m_capacityAndFlags = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkaAngularReferenceFrame_dtor

// @f4 0x141f9e110  Havok/animation/animation/motion/default/hkaDefaultAnimatedReferenceFrame.h:27
namespace ns_hkaDefaultAnimatedReferenceFrame_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkaDefaultAnimatedReferenceFrame_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkaDefaultAnimatedReferenceFrame_operator_new

// @f4 0x141f9e140  Havok/animation/animation/motion/parameterized/hkaAngularReferenceFrame.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaAngularReferenceFrame_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f9e190  Havok/animation/animation/motion/parameterized/hkaParameterizedReferenceFrame.h:19
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaParameterizedReferenceFrame_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f9e200
namespace ns_hkaDefaultAnimatedReferenceFrame_operator_assign {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ReferenceFrameSampleAllocator {
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkaAnimatedReferenceFrame : public hkReferencedObject {
public:
    enum hkaReferenceFrameTypeEnum {
        REFERENCE_FRAME_DEFAULT = 1,
        REFERENCE_FRAME_PARAMETRIC = 2,
    };

    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const = 0;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
                                        float cropStart, float cropEnd) const = 0;
    virtual float getDuration() const = 0;

protected:
    hkEnum<hkaReferenceFrameTypeEnum, hkUint8> m_frameType;
};

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame {
public:
    hkaDefaultAnimatedReferenceFrame& operator=(const hkaDefaultAnimatedReferenceFrame& other);
    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
                                        float cropStart, float cropEnd) const;
    virtual float getDuration() const;

protected:
    hkVector4f m_up;
    hkVector4f m_forward;
    float m_duration;
    hkArray<hkVector4f, ReferenceFrameSampleAllocator> m_referenceFrameSamples;
};

// src: PC_PDB_2019 0x141f9e200
hkaDefaultAnimatedReferenceFrame& hkaDefaultAnimatedReferenceFrame::operator=(
    const hkaDefaultAnimatedReferenceFrame& other)
{
    m_frameType = other.m_frameType;
    m_up = other.m_up;
    m_forward = other.m_forward;
    m_duration = other.m_duration;

    m_referenceFrameSamples = other.m_referenceFrameSamples;
    return *this;
}
}   // namespace ns_hkaDefaultAnimatedReferenceFrame_operator_assign

// @f4 0x141f9e380
namespace ns_hkaParameterizedReferenceFrame_scalar_deleting_dtor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);       // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


struct hkVector4f { char data[16]; };

struct hkArrayVec16
{
    hkArrayVec16() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~hkArrayVec16() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(hkVector4f));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() throw() {}
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    virtual ~hkaAnimatedReferenceFrame() throw() {}
    char pad[0x48 - 0x10];
};

class __declspec(novtable) hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
public:
    virtual ~hkaDefaultAnimatedReferenceFrame() throw() {}
    hkArrayVec16 m_referenceFrameSamples;   // 0x48
    char pad2[0x60 - 0x58];
};

class hkaParameterizedReferenceFrame : public hkaDefaultAnimatedReferenceFrame
{
public:
    virtual ~hkaParameterizedReferenceFrame() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* hkaParameterizedReferenceFrame_scalar_deleting_dtor(uint32_t flags);
};

void* hkaParameterizedReferenceFrame::hkaParameterizedReferenceFrame_scalar_deleting_dtor(uint32_t flags)
{
    this->hkaParameterizedReferenceFrame::~hkaParameterizedReferenceFrame();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkaParameterizedReferenceFrame_scalar_deleting_dtor
