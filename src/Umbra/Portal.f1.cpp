// Functions of Umbra/Portal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <math.h>
#include <new>

// @f4 0x142915500
struct PackedBounds
{
    uint32_t uiHeader;   // bits 30-31: axis stored in uiAxisWord (field names are guesses)
    uint32_t uiAxisWord;
    uint32_t uiSecond;
    uint32_t uiThird;
};

void Umbra_Portal_getQuad_m128(const PackedBounds* pNode, hkVector4f* pOutMin, hkVector4f* pOutMax, const hkVector4f* pExtent, const hkVector4f* pScale, const hkVector4f* pCenter)
{
    // quantized offsets: high 16 bits give the min corner, low 16 bits the max corner
    hkIntVector ivMinQ;
    hkIntVector ivMaxQ;
    int iAxis = (int)((pNode->uiHeader >> 29) & 6) >> 1;
    int iNext = (1 << iAxis) & 3;
    int iLast = (1 << iNext) & 3;
    ivMinQ.m_quad.m128i_i32[iNext] = pNode->uiSecond >> 16;
    ivMinQ.m_quad.m128i_i32[iLast] = pNode->uiThird >> 16;
    ivMinQ.m_quad.m128i_i32[iAxis] = pNode->uiAxisWord & 0xFFFF;
    ivMinQ.m_quad.m128i_i32[3] = 0;
    ivMaxQ.m_quad.m128i_i32[iNext] = pNode->uiSecond & 0xFFFF;
    ivMaxQ.m_quad.m128i_i32[iLast] = pNode->uiThird & 0xFFFF;
    ivMaxQ.m_quad.m128i_i32[iAxis] = pNode->uiAxisWord & 0xFFFF;
    ivMaxQ.m_quad.m128i_i32[3] = 0;
    hkVector4f vMin;
    vMin.setSub(*pCenter, *pExtent);
    hkVector4f vMax;
    vMax.setAdd(*pCenter, *pExtent);
    hkVector4f vMinQ;
    ivMinQ.convertS32ToF32(vMinQ);
    hkVector4f vMaxQ;
    ivMaxQ.convertS32ToF32(vMaxQ);
    pOutMin->setAddMul(vMin, vMinQ, *pScale);
    pOutMax->setAddMul(vMax, vMaxQ, *pScale);
}
