// Functions of Havok/behavior/behavior/utils/hkbPosePredictionUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/Vector4.h"
#include "types/hkbPosePredictionUtils.h"

// @f4 0x141a89560  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hkbPosePredictionUtils(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x141a89580  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hkbPosePredictionUtils(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x141a89790  Havok/behavior/behavior/utils/hkbPosePredictionUtils.cpp:60
namespace ns_hkbPosePredictionUtils_predictWorldFromModel {
// src: PC_PDB_2019 0x141a89790
// hkbPosePredictionUtils::predictWorldFromModel

extern "C" unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Per-thread entry of the Havok memory system.
class hkMemoryRouter
{
public:
    static hkMemoryRouter* GetInstance()
    {
        return static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    void* m_stack[10];          // 0x00, 0x50 bytes
    hkMemoryAllocator* m_temp;               // 0x50
    hkMemoryAllocator* m_heap;               // 0x58
};




class hkbBehaviorGraph;

class hkbCharacter
{
public:
    unsigned char m_state[0x80];            // 0x00, the character's setup
    hkbBehaviorGraph* m_behaviorGraph;      // 0x80
};

class hkbContext
{
public:
    unsigned char m_state[0x60];
};

struct hkbGeneratorOutput
{
    void* m_buffer;             // 0x00
    bool m_allocated;           // 0x08
};

// Header of the buffer a generator output points at: the transform of the
// current frame sits at a byte offset stamped into the header.
struct hkbGeneratorOutputBuffer
{
    unsigned char m_data[0x14];
    short m_transformOffset;    // 0x14
};

extern "C" void hkbContext_ctor_hkbCharacter(hkbContext* context, hkbCharacter* character, void* physics, void* attachments);
extern "C" void hkbGeneratorOutput_ctor(hkbGeneratorOutput* output);
extern "C" void hkbBehaviorGraph_generate_bool(hkbBehaviorGraph* graph, const hkbContext& context, hkbGeneratorOutput& output, bool a, float timeOffset, bool b);
extern "C" void hkbContext_dtor(hkbContext* context);
extern "C" void hkMemoryRouter_easyFree(void* allocator, void* p);

class hkbPosePredictionUtils
{
public:
    static void predictWorldFromModel(const hkbCharacter& character, float timeOffset, hkQsTransformf& predictedWorldFromModel);
};

void hkbPosePredictionUtils::predictWorldFromModel(const hkbCharacter& character, float timeOffset,
                                                   hkQsTransformf& predictedWorldFromModel)
{
    hkbContext tmpContext;
    hkbGeneratorOutput output;

    hkbContext_ctor_hkbCharacter(&tmpContext, const_cast<hkbCharacter*>(&character), 0, 0);
    hkbGeneratorOutput_ctor(&output);

    hkbBehaviorGraph_generate_bool(character.m_behaviorGraph, tmpContext, output, false, timeOffset, false);

    const hkbGeneratorOutputBuffer* buffer = static_cast<const hkbGeneratorOutputBuffer*>(output.m_buffer);
    const unsigned char* base = reinterpret_cast<const unsigned char*>(buffer);
    predictedWorldFromModel = *reinterpret_cast<const hkQsTransformf*>(base + buffer->m_transformOffset);

    if (output.m_allocated)
        hkMemoryRouter_easyFree(hkMemoryRouter::GetInstance()->m_heap, const_cast<hkbGeneratorOutputBuffer*>(buffer));

    hkbContext_dtor(&tmpContext);
}
}   // namespace ns_hkbPosePredictionUtils_predictWorldFromModel

// @f4 0x141a89860  Havok/behavior/behavior/utils/hkbPosePredictionUtils.cpp:75
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

class hkbCharacter;


// src: PC_PDB_2019 0x141a89860
void hkbPosePredictionUtils::predictWorldFromModelError(const hkbCharacter &character, hkReal timeOffset,
                                                        const hkQsTransformf &desiredTransform,
                                                        const hkQsTransformf &modelSpaceOffset,
                                                        hkQsTransformf &predictedError,
                                                        hkQsTransformf *predictedWorldFromModelOut) {
  if (!predictedWorldFromModelOut) {
    predictWorldFromModel(character, timeOffset, predictedError);
    predictedError.setMulInverseMul(predictedError, desiredTransform);
    predictedError.setMulMulInverse(predictedError, modelSpaceOffset);
  } else {
    predictWorldFromModel(character, timeOffset, *predictedWorldFromModelOut);
    predictedError.setMulInverseMul(*predictedWorldFromModelOut, desiredTransform);
    predictedError.setMulMulInverse(predictedError, modelSpaceOffset);
  }
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141a89e00  Havok/behavior/behavior/utils/hkbPosePredictionUtils.cpp:117
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern "C" const hkFloat32 real_3f800000; // 1.0f

class hkbCharacter;


// src: PC_PDB_2019 0x141a89e00
void hkbPosePredictionUtils::predictWorldFromModelIncrementalError(
    const hkbCharacter& character, float time, float fraction, const hkQsTransformf& worldFromModel,
    const hkQsTransformf& targetWorldFromModel, hkQsTransformf& errorOut, hkQsTransformf* predictedWorldFromModel)
{
    errorOut.setIdentity();
    if (fraction > 0.0f)
    {
        predictWorldFromModelError(character, time, worldFromModel, targetWorldFromModel, errorOut,
                                   predictedWorldFromModel);
        if (!(fraction >= real_3f800000))
        {
            const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            const hkSimdFloat32 identityWeight =
                hkSimdFloat32::getConstant<HK_QUADREAL_1>() - hkSimdFloat32::fromFloat(fraction);
            const hkSimdFloat32 weight = hkSimdFloat32::convert(_mm_set1_ps(fraction));
            hkVector4f scaleIdentity, rotationIdentity, scale;
            scaleIdentity.set(identityWeight, identityWeight, identityWeight, zero);
            hkQuadFloat32 translationWeight = _mm_set1_ps(fraction);
            scale.m_quad = _mm_mul_ps(weight.m_real, errorOut.m_scale.m_quad);
            translationWeight = _mm_mul_ps(translationWeight, errorOut.m_translation.m_quad);
            scale.m_quad = _mm_add_ps(scale.m_quad, scaleIdentity.m_quad);
            errorOut.m_scale = scale;
            errorOut.m_translation.m_quad = translationWeight;
            rotationIdentity.set(zero, zero, zero, identityWeight);
            const float signedFraction = errorOut.m_rotation.m_vec(3) < 0.0f ? -fraction : fraction;
            const hkSimdFloat32 rotationWeight = hkSimdFloat32::convert(_mm_set1_ps(signedFraction));
            errorOut.m_rotation.m_vec.setAddMul(rotationIdentity, errorOut.m_rotation.m_vec, rotationWeight);
            errorOut.m_rotation.normalize();
        }
    }
    else
    {
        errorOut.setIdentity();
    }
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
