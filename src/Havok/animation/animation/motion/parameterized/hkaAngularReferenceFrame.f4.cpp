// Functions of Havok/animation/animation/motion/parameterized/hkaAngularReferenceFrame in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f9dbb0  Havok/animation/animation/motion/parameterized/hkaAngularReferenceFrame.cpp:18
namespace ns_hkaAngularReferenceFrame_ctor_MotionExtractionOptions {
// src: PC_PDB_2019 0x141f9dbb0
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
struct hkMemoryRouter { char state[0x58]; hkMemoryAllocator* heap; };
class hkaAnimatedReferenceFrame : public hkReferencedObject {
public: enum hkaReferenceFrameTypeEnum { Default=1,Angular=2 };
};
class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame {
    char frameState[80];
public:
    struct MotionExtractionOptions {
        const void* transforms; int transformCount; float duration;
        int samples; bool allowUpDown,allowFrontBack,allowRightLeft,allowTurning;
        __m128 up,forward;
    };
    hkaDefaultAnimatedReferenceFrame(const MotionExtractionOptions&,hkaReferenceFrameTypeEnum);
};
class hkaAngularReferenceFrame : public hkaDefaultAnimatedReferenceFrame {
    float topAngle,radius;
    void initialize(const hkaDefaultAnimatedReferenceFrame*);
public:
    hkaAngularReferenceFrame(const MotionExtractionOptions&);
};
hkaAngularReferenceFrame::hkaAngularReferenceFrame(const MotionExtractionOptions& options)
    : hkaDefaultAnimatedReferenceFrame(options,Angular) {
    MotionExtractionOptions angOptions = options;
    angOptions.allowTurning = true;
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* memory = router->heap->blockAlloc(sizeof(hkaDefaultAnimatedReferenceFrame));
    hkaDefaultAnimatedReferenceFrame* frame = new(memory) hkaDefaultAnimatedReferenceFrame(angOptions,Default);
    initialize(frame);
    frame->removeReference();
}
}   // namespace ns_hkaAngularReferenceFrame_ctor_MotionExtractionOptions

// @f4 0x141f9dfd0  Havok/animation/animation/motion/parameterized/hkaParameterizedReferenceFrame.h:29
class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    enum hkaReferenceFrameTypeEnum
    {
        REFERENCE_FRAME_DEFAULT = 1,
        REFERENCE_FRAME_PARAMETRIC = 2,
    };

    explicit hkaAnimatedReferenceFrame(hkaReferenceFrameTypeEnum type) : m_frameType(type) {}

    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const = 0;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
        float cropStart, float cropEnd) const = 0;
    virtual float getDuration() const = 0;

protected:
    hkEnum<hkaReferenceFrameTypeEnum, hkUint8> m_frameType;
};

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
public:
    hkaDefaultAnimatedReferenceFrame() : hkaAnimatedReferenceFrame(REFERENCE_FRAME_DEFAULT) {}
    hkaDefaultAnimatedReferenceFrame& operator=(const hkaDefaultAnimatedReferenceFrame& other);

    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
        float cropStart, float cropEnd) const;
    virtual float getDuration() const;

protected:
    hkVector4f m_up;
    hkVector4f m_forward;
    float m_duration;
    hkArray<hkVector4f> m_referenceFrameSamples;
};

class hkaParameterizedReferenceFrame : public hkaDefaultAnimatedReferenceFrame
{
public:
    explicit hkaParameterizedReferenceFrame(const hkaDefaultAnimatedReferenceFrame* other);
    virtual ~hkaParameterizedReferenceFrame();
};

// src: PC_PDB_2019 0x141f9dfd0
hkaParameterizedReferenceFrame::hkaParameterizedReferenceFrame(const hkaDefaultAnimatedReferenceFrame* other)
{
    hkaDefaultAnimatedReferenceFrame::operator=(*other);
    m_frameType = REFERENCE_FRAME_PARAMETRIC;
}

// @f4 0x141f9e0a0  Havok/animation/animation/motion/parameterized/hkaParameterizedReferenceFrame.h:35
namespace ns_hkaParameterizedReferenceFrame_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get();
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return hkContainerHeapAllocator_s_alloc; }

struct hkElem16 { char b[16]; };




class hkaReferenceFrame : public hkReferencedObject
{
public:
    char m_pad[0x38];
};

class hkaParameterizedReferenceFrame : public hkaReferenceFrame
{
public:
    virtual ~hkaParameterizedReferenceFrame();
    hkArray<hkElem16> m_parameters;
};

class hkaAngularReferenceFrame : public hkaParameterizedReferenceFrame
{
public:
    float m_topAngle;
    float m_radius;
};

// src: PC_PDB_2019 0x141f9e0a0
hkaParameterizedReferenceFrame::~hkaParameterizedReferenceFrame()
{
}
}   // namespace ns_hkaParameterizedReferenceFrame_dtor

// @f4 0x141f9e2d0
namespace ns_hkaAngularReferenceFrame_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141f9e2d0
// hkaAngularReferenceFrame's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkContainerHeapAllocator
{
public:
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Element
{
    uint8_t unk00[0x10];
};


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkaParameterizedReferenceFrame : public hkReferencedObject
{
public:
    virtual ~hkaParameterizedReferenceFrame() {}

    uint8_t unk10[0x48 - 0x10];
    hkArray<Element, hkContainerHeapAllocator> m_array;
};

class __declspec(novtable) hkaAngularReferenceFrame : public hkaParameterizedReferenceFrame
{
public:
    virtual ~hkaAngularReferenceFrame() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkaAngularReferenceFrame) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkaAngularReferenceFrame_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk58[0x70 - 0x58];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkaAngularReferenceFrame::hkaAngularReferenceFrame_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkaAngularReferenceFrame::~hkaAngularReferenceFrame();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkaAngularReferenceFrame_scalar_deleting_dtor
