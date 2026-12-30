#define NDEBUG
#include "f4_common.h"
#include <assert.h>
namespace DirectX {
const size_t BC6H_MAX_REGIONS = 2;
const size_t BC6H_MAX_SHAPES = 32;
class LDRColorA {
public:
    uint8_t r, g, b, a;
};
class HDRColorA {
public:
    float r, g, b, a;
};
class INTColor {
public:
    int r, g, b;
    INTColor() {}
    INTColor(int nr, int ng, int nb) {r = nr; g = ng; b = nb;}
};
struct INTEndPntPair
{
    INTColor A;
    INTColor B;
};
struct BC6H_ModeInfo
{
    uint8_t uMode;
    uint8_t uPartitions;
    bool bTransformed;
    uint8_t uIndexPrec;
    LDRColorA RGBAPrec[BC6H_MAX_REGIONS][2];
};
}
// D3DX_BC6H::ms_aInfo
extern "C" const DirectX::BC6H_ModeInfo DirectX_D3DX_BC6H_ms_aInfo[];
namespace DirectX {
const size_t NUM_PIXELS_PER_BLOCK = 16;
const size_t BC6H_MAX_INDICES = 16;
inline float Norm(const INTColor& a, const INTColor& b)
{
    float dr = float(a.r) - float(b.r);
    float dg = float(a.g) - float(b.g);
    float db = float(a.b) - float(b.b);
    return dr * dr + dg * dg + db * db;
}
class D3DX_BC6H {
private:
    struct EncodeParams
    {
        float fBestErr;
        const bool bSigned;
        uint8_t uMode;
        uint8_t uShape;
        const HDRColorA* const aHDRPixels;
        INTEndPntPair aUnqEndPts[BC6H_MAX_SHAPES][BC6H_MAX_REGIONS];
        INTColor aIPixels[NUM_PIXELS_PER_BLOCK];
    };
    static void GeneratePaletteUnquantized(const EncodeParams* pEP, size_t uRegion, INTColor aPalette[]);
    float MapColors(const EncodeParams* pEP, size_t uRegion, size_t np, const size_t* auIndex) const;
};
// src: PC_PDB_2019 0x141d5de10
float D3DX_BC6H::MapColors(const EncodeParams* pEP, size_t uRegion, size_t np, const size_t* auIndex) const
{
    assert( pEP );
    const uint8_t uIndexPrec = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uIndexPrec;
    const uint8_t uNumIndices = 1 << uIndexPrec;
    INTColor aPalette[BC6H_MAX_INDICES];
    GeneratePaletteUnquantized(pEP, uRegion, aPalette);

    float fTotErr = 0;
    for(size_t i = 0; i < np; ++i)
    {
        float fBestErr = Norm(pEP->aIPixels[auIndex[i]], aPalette[0]);
        for(uint8_t j = 1; j < uNumIndices && fBestErr > 0; ++j)
        {
            float fErr = Norm(pEP->aIPixels[auIndex[i]], aPalette[j]);
            if(fErr > fBestErr) break;     // error increased, so we're done searching
            if(fErr < fBestErr) fBestErr = fErr;
        }
        fTotErr += fBestErr;
    }
    return fTotErr;
}
}
