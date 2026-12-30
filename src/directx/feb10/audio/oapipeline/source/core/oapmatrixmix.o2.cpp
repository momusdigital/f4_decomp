// Functions of directx/feb10/audio/oapipeline/source/core/oapmatrixmix in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xapobase.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141b05830  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:5190
extern const float real_30000000;

float OAPIPELINE_ConvertFromInt32(const int* pu8Src)
{
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), *pu8Src)) * real_30000000;
}

// @f4 0x141b05840  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:5185
extern const float real_34000000;

float OAPIPELINE_ConvertFromInt24In32(const int* pu8Src)
{
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), *pu8Src >> 8)) * real_34000000;
}

// @f4 0x141b05860  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:5180
extern const float real_36000000;

float OAPIPELINE_ConvertFromInt20In32(const int* pu8Src)
{
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), *pu8Src >> 12)) * real_36000000;
}

// @f4 0x141b05880  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:5174
// Sample reader of the integer matrix mix: packed 24 bit samples, scaled by 2^-23.
float OAPIPELINE_ConvertFromInt24In24(const void* pu8Src)
{
    const unsigned char* bytes = static_cast<const unsigned char*>(pu8Src);
    const int value = ((((bytes[2] << 8) | bytes[1]) << 8) | bytes[0]) << 8;
    // Q14: the scalar conversion instruction; a plain cast to float compiles to the packed conversion
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), value >> 8)) * 1.1920928955078125e-07f;
}

// @f4 0x141b058b0  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:5168
// Sample reader of the integer matrix mix: 20 bit samples in packed 24 bits, scaled by 2^-19.
float OAPIPELINE_ConvertFromInt20In24(const void* pu8Src)
{
    const unsigned char* bytes = static_cast<const unsigned char*>(pu8Src);
    const int value = ((((bytes[2] << 8) | bytes[1]) << 8) | bytes[0]) << 8;
    // Q14: the scalar conversion instruction; a plain cast to float compiles to the packed conversion
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), value >> 12)) * 1.9073486328125e-06f;
}

// @f4 0x141b058e0  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:5163
// Sample reader of the integer matrix mix: 16 bit samples, scaled by 2^-15.
float OAPIPELINE_ConvertFromInt16(const void* pu8Src)
{
    // Q14: the scalar conversion instruction; a plain cast to float compiles to the packed conversion
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), *static_cast<const short*>(pu8Src))) * 3.0517578125e-05f;
}

// @f4 0x141b058f0  dxsdk/audio/oapipeline/source/core/oapmatrixmix.cpp:5159
// Sample reader of the integer matrix mix: unsigned 8 bit samples, centred on 128 and scaled by 2^-7.
float OAPIPELINE_ConvertFromInt8(const void* pu8Src)
{
    // Q14: the scalar conversion instruction; a plain cast to float compiles to the packed conversion
    return (_mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), *static_cast<const unsigned char*>(pu8Src))) - 128.0f) * 0.0078125f;
}
