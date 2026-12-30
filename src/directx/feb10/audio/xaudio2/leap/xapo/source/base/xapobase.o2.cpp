// Functions of directx/feb10/audio/xaudio2/leap/xapo/source/base/xapobase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "types/XAPO_REGISTRATION_PROPERTIES.h"
#include "types/CXAPOBase.h"

// @f4 0x141b00f54  dxsdk/audio/xaudio2/leap/xapo/source/base/xapobase.cpp:215


extern "C" void* (*imp_CoTaskMemAlloc)(uint64_t size);
extern "C" void memcpy_2(void* dest, const void* src, uint64_t size);

// src: PC_PDB_2019 0x141b00f54
int32_t CXAPOBase_GetRegistrationProperties(CXAPOBase* self, XAPO_REGISTRATION_PROPERTIES** ppRegistrationProperties)
{
    XAPO_REGISTRATION_PROPERTIES* copy = (XAPO_REGISTRATION_PROPERTIES*)imp_CoTaskMemAlloc(0x42c);
    int32_t mask = ~(copy != 0 ? -1 : 0);
    int32_t status = mask & (int32_t)0x8007000E;
    if (status >= 0) {
        memcpy_2(copy, self->m_pRegistrationProperties, 0x42c);
        *ppRegistrationProperties = copy;
    }
    return status;
}

// @f4 0x141b00fe8  dxsdk/audio/shared/channelmatrix.cpp:120
extern "C" float (__stdcall *imp_floorf)(float);

float NORMANG(float ang)
{
    return ang - imp_floorf(ang / 360.0f) * 360.0f;
}

// @f4 0x141b01690  dxsdk/audio/xaudio2/leap/xapo/source/base/xapobase.cpp:947
extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void* memory);

struct CXAPOParametersBase {
    uint64_t unk00;
    uint64_t m_pRegistrationProperties;
    uint64_t m_pfnMatrixMixFunction;
    void* m_pfl32MatrixCoefficients;
};

// CXAPOParametersBase_dtor: frees the COM task memory block and clears the pointer.  src: reasoned name (placeholder kept)
void CXAPOParametersBase_dtor(CXAPOParametersBase* self)
{
    if (self->m_pfl32MatrixCoefficients) {
        CoTaskMemFree(self->m_pfl32MatrixCoefficients);
        self->m_pfl32MatrixCoefficients = 0;
    }
}
