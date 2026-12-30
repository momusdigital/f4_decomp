// Functions of Havok/animation/animation/motion/parameterized/hkaDirectionalReferenceFrame in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "havok_base.h"
#include "types/hkaParameterizeAnimationUtil.h"

// @f4 0x141f9f660  Havok/animation/animation/motion/parameterized/hkaDirectionalReferenceFrame.cpp:16
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaDirectionalReferenceFrame_ctor_MotionExtractionOptions {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    enum hkaReferenceFrameTypeEnum
    {
        REFERENCE_FRAME_DEFAULT = 1,
        REFERENCE_FRAME_PARAMETRIC = 2
    };

    hkEnum<hkaReferenceFrameTypeEnum, hkUint8> m_frameType;
};

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
public:
    struct MotionExtractionOptions
    {
        const hkQsTransformf* m_referenceFrameTransforms;
        int m_numReferenceFrameTransforms;
        float m_referenceFrameDuration;
        int m_numSamples;
        hkBool m_allowUpDown;
        hkBool m_allowFrontBack;
        hkBool m_allowRightLeft;
        hkBool m_allowTurning;
        hkVector4f m_up;
        hkVector4f m_forward;
    };

    hkaDefaultAnimatedReferenceFrame(const MotionExtractionOptions& options, hkaReferenceFrameTypeEnum type);
    hkVector4f m_up;
    hkVector4f m_forward;
    float m_duration;
    hkArray<hkVector4f> m_referenceFrameSamples;
};

class hkaParameterizedReferenceFrame : public hkaDefaultAnimatedReferenceFrame
{
protected:
    hkaParameterizedReferenceFrame(const MotionExtractionOptions& options, hkaReferenceFrameTypeEnum type)
        : hkaDefaultAnimatedReferenceFrame(options, type) {}
};

class hkaDirectionalReferenceFrame : public hkaParameterizedReferenceFrame
{
public:
    hkaDirectionalReferenceFrame(const MotionExtractionOptions& options);
    virtual ~hkaDirectionalReferenceFrame();
    hkVector4f m_movementDir;
};

class hkaParameterizeAnimationUtil
{
public:
    static void computeMovementDisplacement(const hkaAnimatedReferenceFrame*, const hkVector4f&, hkVector4f&);
};

// src: PC_PDB_2019 0x141f9f660
hkaDirectionalReferenceFrame::hkaDirectionalReferenceFrame(const MotionExtractionOptions& options)
    : hkaParameterizedReferenceFrame(options, REFERENCE_FRAME_PARAMETRIC)
{
    MotionExtractionOptions dirOptions = options;
    dirOptions.m_allowTurning = false;
    hkaDefaultAnimatedReferenceFrame* frame = new hkaDefaultAnimatedReferenceFrame(dirOptions, REFERENCE_FRAME_DEFAULT);
    hkaParameterizeAnimationUtil::computeMovementDisplacement(frame, dirOptions.m_up, m_movementDir);
    frame->removeReference();
}
}   // namespace ns_hkaDirectionalReferenceFrame_ctor_MotionExtractionOptions
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f9f740  Havok/animation/animation/motion/parameterized/hkaDirectionalReferenceFrame.cpp:27
// Havok 2014.1 hkaAnimatedReferenceFrame.h
class hkaAnimatedReferenceFrame : public hkReferencedObject
{
	public:
		enum hkaReferenceFrameTypeEnum
		{
			REFERENCE_FRAME_UNKNOWN,
			REFERENCE_FRAME_DEFAULT,
			REFERENCE_FRAME_PARAMETRIC
		};

		inline hkaAnimatedReferenceFrame( hkaReferenceFrameTypeEnum frameType ) : m_frameType(frameType) { }

		virtual void getReferenceFrame(hkReal time, hkQsTransformf& motionOut) const = 0;
		virtual void getDeltaReferenceFrame( hkReal time, hkReal nextTime, int loops, hkQsTransformf& deltaMotionOut, hkReal cropStartAmount, hkReal cropEndAmount ) const = 0;
		virtual hkReal getDuration() const = 0;

	public:
		hkEnum< hkaReferenceFrameTypeEnum, hkInt8 > m_frameType;
};

// Havok 2014.1 hkaDefaultAnimatedReferenceFrame.h
class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
	public:
		hkaDefaultAnimatedReferenceFrame( hkaReferenceFrameTypeEnum frameType = REFERENCE_FRAME_DEFAULT ) : hkaAnimatedReferenceFrame( frameType ) {}

		virtual void getReferenceFrame (hkReal time, hkQsTransformf& motionOut) const;
		virtual void getDeltaReferenceFrame( hkReal time, hkReal nextTime, int loops, hkQsTransformf& output, hkReal cropStartAmount, hkReal cropEndAmount ) const;
		virtual hkReal getDuration() const;

	public:
		hkVector4f m_up;
		hkVector4f m_forward;
		hkReal m_duration;
		hkArray< hkVector4f > m_referenceFrameSamples;
};

// Havok 2014.1 hkaParameterizedReferenceFrame.h
class hkaParameterizedReferenceFrame : public hkaDefaultAnimatedReferenceFrame
{
	public:
		hkaParameterizedReferenceFrame( const hkaDefaultAnimatedReferenceFrame* baseReferenceFrame ) { static_cast<hkaDefaultAnimatedReferenceFrame&>(*this) = *baseReferenceFrame; m_frameType = REFERENCE_FRAME_PARAMETRIC; }
		virtual ~hkaParameterizedReferenceFrame() {}

		virtual void getParameters( hkVector4f& outParamVec ) const = 0;
		virtual hkReal getDistanceCovered() const = 0;
};


// Havok 2014.1 hkaDirectionalReferenceFrame.h
class hkaDirectionalReferenceFrame : public hkaParameterizedReferenceFrame
{
	public:
		hkaDirectionalReferenceFrame( const hkaDefaultAnimatedReferenceFrame* baseReferenceFrame );

		virtual void getParameters( hkVector4f& outParamVec ) const;
		virtual hkReal getDistanceCovered() const;

	public:
		hkVector4f m_movementDir;
};

// src: PC_PDB_2019 0x141f9f740
hkaDirectionalReferenceFrame::hkaDirectionalReferenceFrame( const hkaDefaultAnimatedReferenceFrame* baseReferenceFrame )
	: hkaParameterizedReferenceFrame( baseReferenceFrame )
{
	hkaParameterizeAnimationUtil::computeMovementDisplacement( baseReferenceFrame, baseReferenceFrame->m_up, m_movementDir );
}

// @f4 0x141f9fc20
namespace ns_hkaDirectionalReferenceFrame_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141f9fc20
// hkaDirectionalReferenceFrame's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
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

class __declspec(novtable) hkaDirectionalReferenceFrame : public hkaParameterizedReferenceFrame
{
public:
    virtual ~hkaDirectionalReferenceFrame() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkaDirectionalReferenceFrame) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkaDirectionalReferenceFrame_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk58[0x70 - 0x58];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkaDirectionalReferenceFrame::hkaDirectionalReferenceFrame_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkaDirectionalReferenceFrame::~hkaDirectionalReferenceFrame();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkaDirectionalReferenceFrame_scalar_deleting_dtor
