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
// D3DX_BC6H::ms_aInfo, g_aPartitionTable
extern "C" const DirectX::BC6H_ModeInfo DirectX_D3DX_BC6H_ms_aInfo[];
extern "C" const uint8_t g_aPartitionTable[3][64][16];
namespace DirectX {
const size_t NUM_PIXELS_PER_BLOCK = 16;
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
    void OptimizeOne(const EncodeParams* pEP, const INTColor aColors[], size_t np, float aOrgErr, const INTEndPntPair &aOrgEndPts, INTEndPntPair &aOptEndPts) const;
    void OptimizeEndPoints(const EncodeParams* pEP, const float aOrgErr[], const INTEndPntPair aOrgEndPts[], INTEndPntPair aOptEndPts[]) const;
};
// src: PC_PDB_2019 0x141d5cf90
void D3DX_BC6H::OptimizeEndPoints(const EncodeParams* pEP, const float aOrgErr[], const INTEndPntPair aOrgEndPts[], INTEndPntPair aOptEndPts[]) const
{
    assert( pEP );
    const uint8_t uPartitions = DirectX_D3DX_BC6H_ms_aInfo[pEP->uMode].uPartitions;
    assert( uPartitions < BC6H_MAX_REGIONS );
    INTColor aPixels[NUM_PIXELS_PER_BLOCK];

    for(size_t p = 0; p <= uPartitions; ++p)
    {
        // collect the pixels in the region
        size_t np = 0;
        for(size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
            if(g_aPartitionTable[p][pEP->uShape][i] == p)
                aPixels[np++] = pEP->aIPixels[i];

        OptimizeOne(pEP, aPixels, np, aOrgErr[p], aOrgEndPts[p], aOptEndPts[p]);
    }
}
}
