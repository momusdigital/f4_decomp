// Functions of bsshader/BSFaceCustomizationShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPointer.h"
#include "shared/NiColorA.h"
#include "types/BSTriShape.h"
#include "types/BSReloadShaderI.h"

// @f4 0x1428839a0  bsshader/BSFaceCustomizationShader.cpp:46
namespace ns_BSFaceCustomizationShader_ctor {


class NiPoint2
{
public:
    NiPoint2() {}
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}

    float x;
    float y;
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    float x;
    float y;
    float z;
};



BSTriShape* BSGraphics_Utility_CreateTriShape(unsigned int uiNumTriangles, unsigned short* pIndices, unsigned int uiNumVertices,
    NiPoint3* pPositions, NiPoint2* pTexCoords, NiColorA* pColors, NiPoint3* pNormals, NiPoint3* pBinormals,
    NiPoint3* pTangents, NiColorA* pSkinBoneWeights, NiColorA* pLandscapeData1, unsigned char* pSkinBoneIndices,
    NiColorA* pLandscapeData2, NiColorA* pEyeData, float* pPositionFloats, bool bDynamic);


class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    BSShader(const char* pcName);
    virtual ~BSShader();
    virtual void ReloadShaders(void* pStream);

    int m_eShaderType;
    char shaderState[0xfc];
};

class BSFaceCustomizationShader : public BSShader
{
public:
    BSFaceCustomizationShader();
    virtual ~BSFaceCustomizationShader();

    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;
    NiPointer<BSTriShape> spScreenTriShape;
};

extern BSFaceCustomizationShader* BSFaceCustomizationShader_pInstance;

// src: PC_PDB_2019 0x1428839a0
BSFaceCustomizationShader::BSFaceCustomizationShader() : BSShader("FaceCustomization")
{
    m_eShaderType = 11;
    BSFaceCustomizationShader_pInstance = this;

    NiPoint3 pos[3] =
    {
        NiPoint3(-1.0f, 1.0f, 0.0f),
        NiPoint3(-1.0f, -3.0f, 0.0f),
        NiPoint3(3.0f, 1.0f, 0.0f)
    };

    NiPoint2 texcoord[3] =
    {
        NiPoint2(0.0f, 0.0f),
        NiPoint2(0.0f, 2.0f),
        NiPoint2(2.0f, 0.0f)
    };

    unsigned short pindices[3] = { 0, 1, 2 };

    spScreenTriShape = BSGraphics_Utility_CreateTriShape(1, pindices, 3, pos, texcoord, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, false);
}
}   // namespace ns_BSFaceCustomizationShader_ctor
