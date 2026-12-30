// Functions of directx/feb10/audio/xaudio2/leap/xapo/source/base/xapobase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/XAPO_REGISTRATION_PROPERTIES.h"
#include "types/CXAPOBase.h"

// @f4 0x141b00fbc  dxsdk/audio/xaudio2/leap/xapo/source/base/xapobase.cpp:195


extern "C" { extern void (*imp_CoTaskMemFree)(void*); }

// src: PC_PDB_2019 0x141b00fbc
void CXAPOBase_dtor(CXAPOBase* apThis) {
    if (apThis->m_pfl32MatrixCoefficients != 0) {
        imp_CoTaskMemFree(apThis->m_pfl32MatrixCoefficients);
        apThis->m_pfl32MatrixCoefficients = 0;
    }
}
