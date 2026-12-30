// Functions of Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "havok_base.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "types/hkaAnimation.h"

// @f4 0x141ec3d90  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:46
namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_isOk {
extern hkBool hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_ScalarQuantization(int);
extern hkBool hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_RotationQuantization(int);
extern float hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_ScalarQuantization(int);
extern float hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_RotationQuantization(int);
extern int hkError_messageWarning(int, const char *, const char *, int);
extern const char str_Quantization_may_be_limiting_translation[], str_Animation_SplineCompressed_hkaSplineComp[], str_Quantization_may_be_limiting_scale_quali[],
    str_Quantization_may_be_limiting_float_quali[], str_Quantization_may_be_limiting_rotation_qu[];
class hkaSplineCompressedAnimation {
public:
  class TrackCompressionParams {
  public:
    float m_rotationTolerance, m_translationTolerance, m_scaleTolerance,
        m_floatingTolerance;
    unsigned short m_rotationDegree, m_translationDegree, m_scaleDegree,
        m_floatingDegree;
    unsigned char m_rotationQuantizationType, m_translationQuantizationType,
        m_scaleQuantizationType, m_floatQuantizationType;
    hkBool isOk() const;
  };
};
// src: PC_PDB_2019 0x141ec3d90
hkBool hkaSplineCompressedAnimation::TrackCompressionParams::isOk() const {
  const int translationQuantization = m_translationQuantizationType;
  bool quantization = hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_ScalarQuantization(translationQuantization) &&
                      hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_RotationQuantization(m_rotationQuantizationType) &&
                      hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_ScalarQuantization(m_scaleQuantizationType) &&
                      hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_ScalarQuantization(m_floatQuantizationType);
  const float translationTolerance = m_translationTolerance;
  bool tolerances = translationTolerance >= 0 && !(m_rotationTolerance < 0) &&
                    !(m_scaleTolerance < 0) && !(m_floatingTolerance < 0);
  if (!(translationTolerance >= hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_ScalarQuantization(translationQuantization))) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << str_Quantization_may_be_limiting_translation;
    hkError_messageWarning(0xabba5a61, assertBuf, str_Animation_SplineCompressed_hkaSplineComp, 77);
  }
  if (m_scaleTolerance < hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_ScalarQuantization(m_scaleQuantizationType)) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << str_Quantization_may_be_limiting_scale_quali;
    hkError_messageWarning(0xabba5a62, assertBuf, str_Animation_SplineCompressed_hkaSplineComp, 82);
  }
  if (m_floatingTolerance < hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_ScalarQuantization(m_floatQuantizationType)) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << str_Quantization_may_be_limiting_float_quali;
    hkError_messageWarning(0xabba5a63, assertBuf, str_Animation_SplineCompressed_hkaSplineComp, 87);
  }
  if (m_rotationTolerance <
      hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_RotationQuantization(m_rotationQuantizationType) * 0.16260162f) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << str_Quantization_may_be_limiting_rotation_qu;
    hkError_messageWarning(0xabba5a64, assertBuf, str_Animation_SplineCompressed_hkaSplineComp, 98);
  }
  return quantization && tolerances;
}
}   // namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_isOk

// @f4 0x141ec5480  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:26
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkaSplineCompressedAnimation_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;






// An animation stored as compressed splines.  src: PC_PDB_2019 0x141ec5480 (class, field names and types)
class hkaSplineCompressedAnimation : public hkaAnimation {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkaSplineCompressedAnimation();

    int m_numFrames;                            // +38
    int m_numBlocks;                            // +3C
    int m_maxFramesPerBlock;                    // +40
    int m_maskAndQuantizationSize;              // +44
    float m_blockDuration;                      // +48
    float m_blockInverseDuration;               // +4C
    float m_frameDuration;                      // +50
    hkArray<unsigned int> m_blockOffsets;       // +58
    hkArray<unsigned int> m_floatBlockOffsets;  // +68
    hkArray<unsigned int> m_transformOffsets;   // +78
    hkArray<unsigned int> m_floatOffsets;       // +88
    hkArray<unsigned char> m_data;              // +98
    int m_endian;                               // +A8
};

// The arrays free their memory.  src: PC_PDB_2019 0x141ec5480
hkaSplineCompressedAnimation::~hkaSplineCompressedAnimation()
{
}
}   // namespace ns_hkaSplineCompressedAnimation_dtor
#pragma pop_macro("HK_FORCE_INLINE")
