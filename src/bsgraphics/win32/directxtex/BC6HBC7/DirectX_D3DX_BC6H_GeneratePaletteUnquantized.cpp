#define NDEBUG
#include "f4_common.h"
#include <assert.h>
namespace DirectX {
const size_t BC6H_MAX_REGIONS = 2;
const size_t BC6H_MAX_SHAPES = 32;
static const uint32_t BC67_WEIGHT_MAX = 64;
static const uint32_t BC67_WEIGHT_SHIFT = 6;
static const uint32_t BC67_WEIGHT_ROUND = 32;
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
// D3DX_BC6H::ms_aInfo, g_aWeights3, g_aWeights4
extern "C" const DirectX::BC6H_ModeInfo DirectX_D3DX_BC6H_ms_aInfo[];
extern "C" const int DirectX_g_aWeights3[8];
extern "C" const int DirectX_g_aWeights4[16];
namespace DirectX {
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
    };
    static void GeneratePaletteUnquantized(const EncodeParams* pEP, size_t uRegion, INTColor aPalette[]);
};
// src: PC_PDB_2019 0x141d5dd00
void D3DX_BC6H::GeneratePaletteUnquantized(const EncodeParams* pEP, size_t uRegion, INTColor aPalette[])
{
    assert( pEP );
    assert( uRegion < BC6H_MAX_REGIONS && pEP->uShape < BC6H_MAX_SHAPES );
    const INTEndPntPair& endPts = pEP->aUnqEndPts[pEP->uShape][uRegion];
    const uint8_t uIndexPrec = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uIndexPrec;
    const uint8_t uNumIndices = 1 << uIndexPrec;
    assert( uNumIndices > 0 );

    const int* aWeights = nullptr;
    switch(uIndexPrec)
    {
    case 3: aWeights = DirectX_g_aWeights3; assert(uNumIndices <= 8); break;
    case 4: aWeights = DirectX_g_aWeights4; assert(uNumIndices <= 16); break;
    default:
        assert(false);
        for(size_t i = 0; i < uNumIndices; ++i)
        {
            aPalette[i] = INTColor(0,0,0);
        }
        return;
    }

    for (size_t i = 0; i < uNumIndices; ++i)
    {
        aPalette[i].r = (endPts.A.r * (BC67_WEIGHT_MAX - aWeights[i]) + endPts.B.r * aWeights[i] + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT;
        aPalette[i].g = (endPts.A.g * (BC67_WEIGHT_MAX - aWeights[i]) + endPts.B.g * aWeights[i] + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT;
        aPalette[i].b = (endPts.A.b * (BC67_WEIGHT_MAX - aWeights[i]) + endPts.B.b * aWeights[i] + BC67_WEIGHT_ROUND) >> BC67_WEIGHT_SHIFT;
    }
}
}
