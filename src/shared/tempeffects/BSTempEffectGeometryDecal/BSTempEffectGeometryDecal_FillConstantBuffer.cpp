#include "f4_common.h"
#include "NiPoint3.h"
#include <dxgiformat.h>
// Note: NDEBUG states the unit's release build; the pack omits it (library L0787).
#ifndef NDEBUG
#define NDEBUG
#endif
#include <DirectXMath.h>
#include "types/SkinnedDecalCSData.h"

// src: PC_PDB_2019 0x140731d70
using namespace DirectX;



struct Offs7 { unsigned int v[7]; };
struct DecalConstantBuffer {
    unsigned int stride;
    Offs7 offs;
    unsigned int vertCount;
    unsigned int indexCount;
    unsigned int pad28[2];
    NiPoint3 geomPosition;
    unsigned int pad3c;
    XMFLOAT4X4A modelToProj;
    XMFLOAT4A projVecNeg;
};

class BSTempEffectGeometryDecal {
public:
    void FillConstantBuffer(const SkinnedDecalCSData& arDecalData, const unsigned int& aConstantBufferSizeMax, unsigned char* apConstantBuffer);
    void GetXMProjection(XMMATRIX& xmmodelToProjMat, XMVECTOR& xmprojvec, XMVECTOR& xmprojvecneg);
};

void BSTempEffectGeometryDecal::FillConstantBuffer(const SkinnedDecalCSData& arDecalData, const unsigned int& aConstantBufferSizeMax, unsigned char* apConstantBuffer)
{
    DecalConstantBuffer* cb = (DecalConstantBuffer*)apConstantBuffer;
    unsigned __int64 desc = arDecalData.VertexDesc;
    Offs7 off;
    off.v[0] = (desc >> 14) & 0x3c;
    off.v[1] = (desc >> 18) & 0x3c;
    off.v[2] = (desc >> 6) & 0x3c;
    off.v[3] = (desc >> 10) & 0x3c;
    off.v[4] = (desc >> 22) & 0x3c;
    off.v[5] = (desc >> 26) & 0x3c;
    off.v[6] = (desc >> 34) & 0x3c;
    XMMATRIX xmmodelToProjMat;
    XMVECTOR xmprojvec;
    XMVECTOR xmprojvecneg;
    cb->stride = arDecalData.Stride;
    cb->offs = off;
    cb->vertCount = arDecalData.VertCount;
    cb->indexCount = arDecalData.IndexCount;
    cb->geomPosition = arDecalData.geomPosition;
    GetXMProjection(xmmodelToProjMat, xmprojvec, xmprojvecneg);
    XMStoreFloat4x4A(&cb->modelToProj, xmmodelToProjMat);
    XMStoreFloat4A(&cb->projVecNeg, xmprojvecneg);
}
