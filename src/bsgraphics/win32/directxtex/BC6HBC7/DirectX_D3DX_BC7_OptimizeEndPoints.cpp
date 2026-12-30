#define NDEBUG
#include "f4_common.h"
#include <assert.h>
#include <float.h>
namespace DirectX {
const size_t BC7_MAX_REGIONS = 3;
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
// g_aPartitionTable
extern "C" const uint8_t g_aPartitionTable[3][64][16];
namespace DirectX {
const size_t NUM_PIXELS_PER_BLOCK = 16;
const size_t BC7_MAX_SHAPES = 64;
class D3DX_BC7 {
    struct EncodeParams
    {
        uint8_t uMode;
        LDREndPntPair aEndPts[BC7_MAX_SHAPES][BC7_MAX_REGIONS];
        LDRColorA aLDRPixels[NUM_PIXELS_PER_BLOCK];
        const HDRColorA* const aHDRPixels;
    };
    void OptimizeOne(const EncodeParams* pEP, const LDRColorA aColors[], size_t np, size_t uIndexMode, float fOrgErr, const LDREndPntPair& org, LDREndPntPair& opt) const;
    void OptimizeEndPoints(const EncodeParams* pEP, size_t uShape, size_t uIndexMode, const float afOrgErr[], const LDREndPntPair aOrgEndPts[], LDREndPntPair aOptEndPts[]) const;
};
// src: PC_PDB_2019 0x141d608f0
void D3DX_BC7::OptimizeEndPoints(const EncodeParams* pEP, size_t uShape, size_t uIndexMode, const float afOrgErr[], const LDREndPntPair aOrgEndPts[], LDREndPntPair aOptEndPts[]) const
{
    assert( pEP );
    const uint8_t uPartitions = DirectX_D3DX_BC7_ms_aInfo[pEP->uMode].uPartitions;
    assert( uPartitions < BC7_MAX_REGIONS && uShape < BC7_MAX_SHAPES );
    LDRColorA aPixels[NUM_PIXELS_PER_BLOCK];

    for(size_t p = 0; p <= uPartitions; ++p)
    {
        // collect the pixels in the region
        size_t np = 0;
        for(size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
            if(g_aPartitionTable[uPartitions][uShape][i] == p)
                aPixels[np++] = pEP->aLDRPixels[i];

        OptimizeOne(pEP, aPixels, np, uIndexMode, afOrgErr[p], aOrgEndPts[p], aOptEndPts[p]);
    }
}
}
