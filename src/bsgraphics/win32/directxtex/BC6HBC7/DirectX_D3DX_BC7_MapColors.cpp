#define NDEBUG
#include "f4_common.h"
#include <assert.h>
#include <float.h>
namespace DirectX {
const size_t BC7_MAX_REGIONS = 3;
const size_t BC7_MAX_INDICES = 16;
class LDRColorA {
public:
    uint8_t r, g, b, a;
    LDRColorA() {}
    LDRColorA(uint8_t _r, uint8_t _g, uint8_t _b, uint8_t _a) : r(_r), g(_g), b(_b), a(_a) {}
};
class HDRColorA {
public:
    float r, g, b, a;
};
struct LDREndPntPair
{
    LDRColorA A;
    LDRColorA B;
};
struct BC7_ModeInfo
{
    uint8_t uPartitions;
    uint8_t uPartitionBits;
    uint8_t uPBits;
    uint8_t uRotationBits;
    uint8_t uIndexModeBits;
    uint8_t uIndexPrec;
    uint8_t uIndexPrec2;
    LDRColorA RGBAPrec;
    LDRColorA RGBAPrecWithP;
};
}
// D3DX_BC7::ms_aInfo
extern "C" const DirectX::BC7_ModeInfo DirectX_D3DX_BC7_ms_aInfo[];
// ComputeError (static inline in BC6HBC7.cpp, emitted out of line)
float DirectX_ComputeError(const DirectX::LDRColorA& pixel, const DirectX::LDRColorA aPalette[], uint8_t uIndexPrec, uint8_t uIndexPrec2, size_t* pBestIndex, size_t* pBestIndex2);
namespace DirectX {
class D3DX_BC7 {
    struct EncodeParams
    {
        uint8_t uMode;
        LDREndPntPair aEndPts[64][BC7_MAX_REGIONS];
        LDRColorA aLDRPixels[16];
        const HDRColorA* const aHDRPixels;
    };
    void GeneratePaletteQuantized(const EncodeParams* pEP, size_t uIndexMode, const LDREndPntPair& endpts, LDRColorA aPalette[]) const;
    float MapColors(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, const LDREndPntPair& endPts, float fMinErr) const;
};
// src: PC_PDB_2019 0x141d61e60
float D3DX_BC7::MapColors(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, const LDREndPntPair& endPts, float fMinErr) const
{
    assert( pEP );
    const uint8_t uIndexPrec = uIndexMode ? DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uIndexPrec2 : DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uIndexPrec;
    const uint8_t uIndexPrec2 = uIndexMode ? DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uIndexPrec : DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uIndexPrec2;
    LDRColorA aPalette[BC7_MAX_INDICES];
    float fTotalErr = 0;

    GeneratePaletteQuantized(pEP, uIndexMode, endPts, aPalette);
    for(size_t i = 0; i < np; ++i)
    {
        fTotalErr += DirectX_ComputeError(aColors[i], aPalette, uIndexPrec, uIndexPrec2, nullptr, nullptr);
        if(fTotalErr > fMinErr)   // check for early exit
        {
            fTotalErr = FLT_MAX;
            break;
        }
    }

    return fTotalErr;
}
}
