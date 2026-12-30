#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint2.h"
#include "NiRefObject.h"
#include "BSFixedString.h"

// Q14: Use release-mode vector operations. Bind infinity, quiet NaN and the XYZ mask by address.
#define NDEBUG
#define g_XMInfinity DirectX_g_XMInfinity
#define g_XMQNaN DirectX_g_XMQNaN
#define g_XMSelect1110 DirectX_g_XMSelect1110
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include "shared/NiColorA.h"
#include "shared/NiTFlags.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "shared/NiQuaternion.h"
#include "shared/NiRect.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "types/NiCollisionObject.h"
#include "types/NiProperty.h"
#include "types/BSGeometry.h"
#include "types/NiParticleInfo.h"
#include "types/ID3D11Buffer.h"
#include "types/ID3D11DeviceContext.h"
#include "types/ID3D11ShaderResourceView.h"
#include "types/D3D11_VIEWPORT.h"
#undef g_XMInfinity
#undef g_XMQNaN
#undef g_XMSelect1110

// SortData owns two scratch arrays. Each releases its storage before the base destructor runs.
template <class T> class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
  public:
    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};


namespace BSSkin
{
class Instance;
}

extern NiColorA NiColorA_WHITE; // Default particle color

class NiParticlesData : public NiObject
{
  public:
    class SortData
    {
      public:
        SortData(unsigned int auiNumParticles, const NiPoint3& arViewDir);
        void Sort(unsigned int auiNumParticles, const NiPoint3* apPositions);

        NiPoint3 SortDir;                                               // 0x00
        BSTArray<unsigned short, BSScrapArrayAllocator> usRenderOrderA; // 0x10
        BSTArray<float, BSScrapArrayAllocator> fDepthA;                 // 0x30
    };

    bool m_bIsOldRotatingParticlesObject;
    unsigned short m_usVertices;
    unsigned short m_usActive;
    __declspec(align(16)) NiBound m_kBound;
    NiQuaternion* m_pkRotations;
    NiPoint3* pPositions;
    NiColorA* pColors;
    float* m_pfRadii;
    float* m_pfSizes;
    float* m_pfRotationAngles;
    NiPoint3* m_pkRotationAxes;
    NiColorA* m_pkSubTextureOffsets;
    unsigned char* m_pucTextureIndices;
    unsigned int m_uiSubTextureOffsetCount;
    float fAspectRatio, fSpeedToAspectAspect2, fSpeedToAspectSpeed1, fSpeedToAspectSpeed2;
    // Q14: Our flagBytes view tests the two particle modes in separate bytes.
    union {
        unsigned short usFlags;
        struct
        {
            unsigned char low, high;
        } flagBytes;
    };
};
class NiPSysData : public NiParticlesData
{
  public:
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
};

class NiParticles : public BSGeometry
{
  public:
    float ComputeParticleDistanceFadeSettings(const NiPoint3& arCamPos, const NiPoint3& arParticlePos) const;

    NiPointer<NiParticlesData> m_spModelData; // 0x160
    unsigned short sFarFadeBegin;             // 0x168
    unsigned short sFarFadeEnd;               // 0x16a
    unsigned short sNearFadeBegin;            // 0x16c
    unsigned short sNearFadeEnd;              // 0x16e
};

static_assert(sizeof(NiParticles) == 0x170 && sizeof(NiParticlesData) == 0x90 && sizeof(NiParticleInfo) == 0x20 &&
                  sizeof(NiPSysData) == 0xb0,
              "Particle layouts");

struct ID3D11UnorderedAccessView;

namespace BSGraphics
{
class VertexShader;
class DomainShader;
class HullShader;
class PixelShader;

class ConstantGroup
{
  public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

struct ViewData
{
    NiRect<float> kViewPort;
    NiPoint2 kViewDepthRange;
    __m128 kViewUp;
    __m128 kViewRight;
    __m128 kViewDir;
};

// The render state enums occupy one int each. The layout ends at the camera fields we read.
struct RendererShadowState
{
    int uiDirty;
    int uiVSTextureDirty;
    int uiVSTextureStateDirty;
    int uiDSTextureDirty;
    int uiDSTextureStateDirty;
    int uiPSTextureDirty;
    int uiPSTextureStateDirty;
    int uiCSTextureDirty;
    int uiCSTextureStateDirty;
    int uiCSUAVDirty;
    bool bReadOnlyDepth;
    bool bReadOnlyStencil;
    bool UsesVertexIndexBuffer;
    int iRenderTargets[8];
    int iDepthStencil;
    int iDepthStencilSlice;
    int iCubeMapRenderTarget;
    int iCubeMapRenderTargetView;
    int eSetRenderTargetMode[8];
    int eSetDepthStencilMode;
    int eSetCubeMapRenderTargetMode;
    int CurrentRenderTargetIndex;
    int CurrentDepthStencilTargetIndex;
    int CurrentCubeMapRenderTargetIndex;
    D3D11_VIEWPORT ViewPort;
    int eDepthStencilDepthMode;
    int eDepthStencilStencilMode;
    int eDepthStencilExMode;
    unsigned int uiStencilRef;
    int eRasterStateFillMode;
    int eRasterStateCullMode;
    int eRasterStateDepthBiasMode;
    int eRasterStateScissorMode;
    int eAlphaBlendMode;
    int eAlphaBlendAlphaToCoverage;
    int eAlphaBlendWriteMode;
    bool bAlphaTestEnabled;
    float fAlphaTestRef;
    int eVSTextureAddressMode[16];
    int eVSTextureFilterMode[16];
    ID3D11ShaderResourceView* pVSTexture[16];
    unsigned int uiVSTextureMinLodMode[16];
    int eDSTextureAddressMode[16];
    int eDSTextureFilterMode[16];
    ID3D11ShaderResourceView* pDSTexture[16];
    unsigned int uiDSTextureMinLodMode[16];
    int ePSTextureAddressMode[16];
    int ePSTextureFilterMode[16];
    ID3D11ShaderResourceView* pPSTexture[16];
    unsigned int uiPSTextureMinLodMode[16];
    int eCSTextureAddressMode[16];
    int eCSTextureFilterMode[16];
    ID3D11ShaderResourceView* pCSTexture[16];
    unsigned int uiCSTextureMinLodMode[16];
    ID3D11UnorderedAccessView* pCSUAV[8];
    ID3D11Buffer* pVertexConstantBuffer[3];
    ID3D11Buffer* pPixelConstantBuffer[3];
    ID3D11Buffer* pDomainConstantBuffer[3];
    ID3D11Buffer* pHullConstantBuffer[3];
    unsigned __int64 uiVertexDesc;
    VertexShader* pCurrentVertexShader;
    DomainShader* pCurrentDomainShader;
    HullShader* pCurrentHullShader;
    PixelShader* pCurrentPixelShader;
    int eTopology;
    __declspec(align(16)) NiPoint3A PosAdjust;
    NiPoint3A PreviousPosAdjust;
    ViewData CameraData;
};

class Context
{
  public:
    ID3D11DeviceContext* pDeferredContext;
    ID3D11Buffer* ShaderConstantBuffer[541];
    ID3D11Buffer* VertexShaderConstantBufferTechnique[20];
    ID3D11Buffer* VertexShaderConstantBufferMaterial[10];
    ID3D11Buffer* VertexShaderConstantBufferGeometry[28];
    ID3D11Buffer* HullShaderConstantBufferTechnique[20];
    ID3D11Buffer* HullShaderConstantBufferMaterial[10];
    ID3D11Buffer* HullShaderConstantBufferGeometry[20];
    ID3D11Buffer* DomainShaderConstantBufferTechnique[20];
    ID3D11Buffer* DomainShaderConstantBufferMaterial[10];
    ID3D11Buffer* DomainShaderConstantBufferGeometry[20];
    ID3D11Buffer* PixelShaderConstantBufferTechnique[36];
    ID3D11Buffer* PixelShaderConstantBufferMaterial[20];
    ID3D11Buffer* PixelShaderConstantBufferGeometry[40];
    ID3D11Buffer* ComputeShaderConstantBufferTechnique[20];
    ID3D11Buffer* ComputeShaderConstantBufferMaterial[20];
    ID3D11Buffer* ComputeShaderConstantBufferGeometry[34];
    ID3D11Buffer* AlphaTestConstantBuffer;
    ID3D11Buffer* PerFrameConstantBuffer;
    ID3D11Buffer* ComputeConstantBuffer;
    ID3D11Buffer* InstanceTransformConstantBuffer;
    ConstantGroup MiscConstantGroup;
    RendererShadowState ShadowState;
};
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext; // this thread's renderer context
extern BSGraphics::Context* BSGraphics_pDefaultContext;                    // the default renderer context

// GetRendererShadowState is our name for the per-thread context lookup.
inline BSGraphics::RendererShadowState* GetRendererShadowState()
{
    BSGraphics::Context* pcontext = BSGraphics_pCurContext;
    return pcontext ? &pcontext->ShadowState : &BSGraphics_pDefaultContext->ShadowState;
}

// Q14: Compute the three dot products before writing the result.
inline void NiMatrix3::MultiplyTranspose(const NiPoint3& kPt, NiPoint3& kResult) const
{
    float fX = m_pEntry[0].v.x * kPt.x + m_pEntry[0].v.y * kPt.y + m_pEntry[0].v.z * kPt.z;
    float fY = m_pEntry[1].v.x * kPt.x + m_pEntry[1].v.y * kPt.y + m_pEntry[1].v.z * kPt.z;
    float fZ = m_pEntry[2].v.x * kPt.x + m_pEntry[2].v.y * kPt.y + m_pEntry[2].v.z * kPt.z;
    kResult.x = fX;
    kResult.y = fY;
    kResult.z = fZ;
}

// Q14: WorldPosition is our aligned temporary for the distance fade. Stage translation and rotation
// separately and accumulate the Y and Z components in Y, X, Z order.
struct __declspec(align(16)) WorldPosition : public NiPoint3A
{
    WorldPosition(const NiTransform& arTransform, const NiPoint3& arPoint);
};

inline WorldPosition::WorldPosition(const NiTransform& arTransform, const NiPoint3& arPoint)
{
    __declspec(align(16)) NiPoint3A kTranslate(arTransform.m_Translate);
    NiPoint3 kProduct;
    kProduct.x = arPoint.x * arTransform.m_Rotate.m_pEntry[0].v.x;
    kProduct.x += arPoint.y * arTransform.m_Rotate.m_pEntry[1].v.x;
    kProduct.x += arPoint.z * arTransform.m_Rotate.m_pEntry[2].v.x;
    kProduct.y = arPoint.y * arTransform.m_Rotate.m_pEntry[1].v.y;
    kProduct.y += arPoint.x * arTransform.m_Rotate.m_pEntry[0].v.y;
    kProduct.y += arPoint.z * arTransform.m_Rotate.m_pEntry[2].v.y;
    kProduct.z = arPoint.y * arTransform.m_Rotate.m_pEntry[1].v.z;
    kProduct.z += arPoint.x * arTransform.m_Rotate.m_pEntry[0].v.z;
    kProduct.z += arPoint.z * arTransform.m_Rotate.m_pEntry[2].v.z;
    __declspec(align(16)) NiPoint3A kRotated(kProduct);
    _mm_store_ps(&x, DirectX::XMVectorMultiplyAdd(_mm_load_ps(&kRotated.x), _mm_set_ps1(arTransform.m_fScale),
                                                  _mm_load_ps(&kTranslate.x)));
}

// ParticleVertex::AddVertex and its parameter names come from the symbols. The field names are ours.
struct ParticleVertex
{
    void AddVertex(DirectX::FXMVECTOR aPosition, unsigned int auiColor, unsigned int auiIndex, float afAge)
    {
        DirectX::XMFLOAT3 pos;
        DirectX::XMStoreFloat3(&pos, aPosition);
        x = DirectX::PackedVector::XMConvertFloatToHalf(pos.x);
        y = DirectX::PackedVector::XMConvertFloatToHalf(pos.y);
        z = DirectX::PackedVector::XMConvertFloatToHalf(pos.z);
        w = DirectX::PackedVector::XMConvertFloatToHalf(static_cast<float>(auiIndex));
        uiColor = auiColor;
        fAge = afAge;
    }

    DirectX::PackedVector::HALF x; // 0x0
    DirectX::PackedVector::HALF y; // 0x2
    DirectX::PackedVector::HALF z; // 0x4
    DirectX::PackedVector::HALF w; // 0x6
    unsigned int uiColor;          // 0x8
    float fAge;                    // 0xc
};

// Q14: PackColor and ClampFloat are our helpers. Pack alpha and blue first and clamp the upper limit first.
inline unsigned int PackColor(const NiColorA& arColor, float afAlpha)
{
    unsigned int uiR = static_cast<unsigned int>(arColor.r * 255.0f);
    unsigned int uiG = static_cast<unsigned int>(arColor.g * 255.0f);
    unsigned int uiB = static_cast<unsigned int>(arColor.b * 255.0f);
    unsigned int uiA = static_cast<unsigned int>(afAlpha * 255.0f);
    return (((((uiB & 0xff) | (uiA << 8)) << 8) | (uiG & 0xff)) << 8) | (uiR & 0xff);
}

inline float ClampFloat(float afValue, float afMin, float afMax)
{
    if (afValue > afMax)
        return afMax;
    return afValue >= afMin ? afValue : afMin;
}

namespace BSGraphics
{
namespace Utility
{
void PackDynamicParticleData(unsigned int auiNumVertices, NiParticles* apGeom, void* apDest);
}
}

// src: PC_PDB_2019 0x141d24ad0
void BSGraphics::Utility::PackDynamicParticleData(unsigned int auiNumVertices, NiParticles* apGeom, void* apDest)
{
    using namespace DirectX;

    NiParticlesData* pkData = apGeom->m_spModelData;
    NiParticleInfo* pkInfo = static_cast<NiPSysData*>(pkData)->m_pkParticleInfo;

    BSGraphics::RendererShadowState* pkState = GetRendererShadowState();
    // Q14: Read the XYZ lanes as points. Initialize the pointer array with pkDir before binding
    // the rotation matrix, then reuse pkDir to rotate both axes in one loop.
    const NiPoint3* pkDir = reinterpret_cast<const NiPoint3*>(&pkState->CameraData.kViewUp);
    const NiPoint3* apDirs[2] = {pkDir, reinterpret_cast<const NiPoint3*>(&pkState->CameraData.kViewRight)};
    const NiMatrix3& kRot = apGeom->m_kWorld.m_Rotate;
    NiPoint3 akModel[2];
    for (int j = 0; j < 2; ++j)
    {
        pkDir = apDirs[j];
        kRot.MultiplyTranspose(*pkDir, akModel[j]);
    }
    XMVECTOR kUp = XMVectorSet(akModel[0].x, akModel[0].y, akModel[0].z, 0.0f);
    XMVECTOR kRight = XMVectorSet(akModel[1].x, akModel[1].y, akModel[1].z, 0.0f);
    XMVECTOR kFacing = XMVector3Cross(kRight, kUp);
    float fAspect = pkData->fAspectRatio;
    XMVECTOR kScaledUp = XMVectorScale(kUp, 1.0f / fAspect);

    // Q14: Read the camera position through a second state lookup and cache the streams in load order.
    NiPoint3 kCamPos = GetRendererShadowState()->PosAdjust;
    NiPoint3* pkPositions = pkData->pPositions;
    float* pfRotations = pkData->m_pfRotationAngles;
    NiColorA* pkColors = pkData->pColors;
    float* pfRadii = pkData->m_pfRadii;

    // Q14: ParticleAttributes and its getters are ours. Read both pointers in the constructor
    // before sorting and use the same snapshot in both loops.
    struct ParticleAttributes
    {
        ParticleAttributes(NiParticlesData* data) : sizes(data->m_pfSizes), indices(data->m_pucTextureIndices) {}
        const unsigned char* GetTextures() const { return indices; }
        const float* GetSizes() const { return sizes; }

      private:
        const float* sizes;
        const unsigned char* indices;
    };
    ParticleAttributes attributes(pkData);
    NiPoint3 kCenter = apGeom->kModelBound.m_kCenter;

    // Q14: Store the view direction as three floats before constructing the sorter.
    NiPoint3 viewdir;
    XMStoreFloat3(reinterpret_cast<XMFLOAT3*>(&viewdir), pkState->CameraData.kViewDir);
    NiParticlesData::SortData sorter(auiNumVertices, viewdir);
    sorter.Sort(auiNumVertices, pkPositions);

    ParticleVertex* pkDest = static_cast<ParticleVertex*>(apDest);
    // Q14: Bind each position just after the sorted index, before reading color and size.
    if (pfRotations)
    {
        for (unsigned int i = 0; i < auiNumVertices; ++i)
        {
            unsigned int uiIndex = sorter.usRenderOrderA[i];
            const NiPoint3& kPosition = pkPositions[uiIndex];
            const NiColorA& kColor = pkColors ? pkColors[uiIndex] : NiColorA_WHITE;
            float fRadius = pfRadii[uiIndex];
            float fSize = attributes.GetSizes()[uiIndex];
            float fRotation = pfRotations[uiIndex];
            unsigned int uiTexture = attributes.GetTextures() ? attributes.GetTextures()[uiIndex] : 0;

            float fAlpha =
                apGeom->ComputeParticleDistanceFadeSettings(kCamPos, WorldPosition(apGeom->m_kWorld, kPosition)) *
                kColor.a;
            unsigned int uiColor = PackColor(kColor, fAlpha);
            float fScale = fSize * fRadius * (fAlpha > 0.05f ? 1.0f : 0.0f);

            if (pkData->flagBytes.high & 1)
            {
                XMVECTOR kVelocity = XMLoadFloat3(reinterpret_cast<const XMFLOAT3*>(&pkInfo[uiIndex].m_kVelocity));
                XMVECTOR kPlaneVelocity = XMVectorAdd(XMVectorMultiply(XMVector3Dot(kVelocity, kUp), kUp),
                                                      XMVectorMultiply(XMVector3Dot(kVelocity, kRight), kRight));
                float fSpeed = XMVectorGetX(XMVector3Length(kPlaneVelocity));
                float fSpeed2 = pkData->fSpeedToAspectSpeed2;
                float fSpeed1 = pkData->fSpeedToAspectSpeed1;
                fSpeed = ClampFloat(fSpeed, fSpeed1, fSpeed2);
                float fAspect2 = pkData->fSpeedToAspectAspect2;
                fAspect = ((fSpeed - fSpeed1) / (fSpeed2 - fSpeed1)) * (fAspect2 - pkData->fAspectRatio) +
                          pkData->fAspectRatio;
                kScaledUp = XMVectorScale(kUp, 1.0f / fAspect);
            }

            XMVECTOR kQuat = XMQuaternionRotationNormal(XMVector3Normalize(XMVectorNegate(kFacing)), fRotation);
            // Q14: Rotate both axes before scaling either one.
            XMVECTOR kRotatedUp = XMVector3Rotate(kScaledUp, kQuat);
            XMVECTOR kRotatedRight = XMVector3Rotate(kRight, kQuat);
            XMVECTOR kCornerUp = XMVectorScale(kRotatedUp, fScale);
            XMVECTOR kCornerRight = XMVectorScale(kRotatedRight, fScale);
            XMVECTOR kPlus = XMVectorAdd(kCornerRight, kCornerUp);
            XMVECTOR kMinus = XMVectorSubtract(kCornerUp, kCornerRight);

            NiPoint3 adjustpos = kPosition - kCenter;
            XMVECTOR kPos = XMLoadFloat3(reinterpret_cast<const XMFLOAT3*>(&adjustpos));
            XMVECTOR kCorner0 = XMVectorSubtract(kPos, kPlus);
            XMVECTOR kCorner1 = XMVectorSubtract(kPos, kMinus);
            XMVECTOR kCorner2 = XMVectorAdd(kPos, kPlus);
            XMVECTOR kCorner3 = XMVectorAdd(kPos, kMinus);
            float fAge = pkInfo[uiIndex].m_fAge / pkInfo[uiIndex].m_fLifeSpan;

            pkDest[0].AddVertex(kCorner0, uiColor, uiTexture, fAge);
            pkDest[1].AddVertex(kCorner1, uiColor, uiTexture, fAge);
            pkDest[2].AddVertex(kCorner2, uiColor, uiTexture, fAge);
            pkDest[3].AddVertex(kCorner3, uiColor, uiTexture, fAge);
            pkDest += 4;
        }
    }
    else
    {
        XMVECTOR kMinusAxis = XMVectorSubtract(kUp, kRight);
        XMVECTOR kPlusAxis = XMVectorAdd(kRight, kUp);
        for (unsigned int i = 0; i < auiNumVertices; ++i)
        {
            unsigned int uiIndex = sorter.usRenderOrderA[i];
            const NiPoint3& kPosition = pkPositions[uiIndex];
            const NiColorA& kColor = pkColors ? pkColors[uiIndex] : NiColorA_WHITE;
            float fRadius = pfRadii[uiIndex];
            float fSize = attributes.GetSizes()[uiIndex];
            unsigned int uiTexture = attributes.GetTextures() ? attributes.GetTextures()[uiIndex] : 0;

            float fAlpha =
                apGeom->ComputeParticleDistanceFadeSettings(kCamPos, WorldPosition(apGeom->m_kWorld, kPosition)) *
                kColor.a;
            unsigned int uiColor = PackColor(kColor, fAlpha);

            bool bSpeedToAspect = (pkData->flagBytes.high & 1) != 0;
            if (bSpeedToAspect)
            {
                XMVECTOR kVelocity = XMLoadFloat3(reinterpret_cast<const XMFLOAT3*>(&pkInfo[uiIndex].m_kVelocity));
                XMVECTOR kPlaneVelocity = XMVectorAdd(XMVectorMultiply(XMVector3Dot(kVelocity, kUp), kUp),
                                                      XMVectorMultiply(XMVector3Dot(kVelocity, kRight), kRight));
                float fSpeed = XMVectorGetX(XMVector3Length(kPlaneVelocity));
                float fSpeed2 = pkData->fSpeedToAspectSpeed2;
                float fSpeed1 = pkData->fSpeedToAspectSpeed1;
                fSpeed = ClampFloat(fSpeed, fSpeed1, fSpeed2);
                float fAspect2 = pkData->fSpeedToAspectAspect2;
                fAspect = ((fSpeed - fSpeed1) / (fSpeed2 - fSpeed1)) * (fAspect2 - pkData->fAspectRatio) +
                          pkData->fAspectRatio;
            }
            bool bVelocityAligned = (pkData->flagBytes.low & 1) != 0;
            if (bVelocityAligned)
            {
                XMVECTOR kVelocity = XMLoadFloat3(reinterpret_cast<const XMFLOAT3*>(&pkInfo[uiIndex].m_kVelocity));
                kUp = XMVector3Normalize(XMVectorAdd(XMVectorMultiply(XMVector3Dot(kVelocity, kUp), kUp),
                                                     XMVectorMultiply(XMVector3Dot(kVelocity, kRight), kRight)));
                kRight = XMVector3Cross(kUp, kFacing);
            }
            if (bSpeedToAspect || bVelocityAligned)
            {
                XMVECTOR kScaled = XMVectorScale(kUp, 1.0f / fAspect);
                kMinusAxis = XMVectorSubtract(kScaled, kRight);
                kPlusAxis = XMVectorAdd(kScaled, kRight);
            }

            float fScale = fSize * fRadius;
            XMVECTOR kPlus = XMVectorScale(kPlusAxis, fScale);
            XMVECTOR kMinus = XMVectorScale(kMinusAxis, fScale);

            NiPoint3 adjustpos = kPosition - kCenter;
            XMVECTOR kPos = XMLoadFloat3(reinterpret_cast<const XMFLOAT3*>(&adjustpos));
            XMVECTOR kCorner0 = XMVectorSubtract(kPos, kPlus);
            XMVECTOR kCorner1 = XMVectorSubtract(kPos, kMinus);
            XMVECTOR kCorner2 = XMVectorAdd(kPos, kPlus);
            XMVECTOR kCorner3 = XMVectorAdd(kPos, kMinus);
            float fAge = pkInfo[uiIndex].m_fAge / pkInfo[uiIndex].m_fLifeSpan;

            pkDest[0].AddVertex(kCorner0, uiColor, uiTexture, fAge);
            pkDest[1].AddVertex(kCorner1, uiColor, uiTexture, fAge);
            pkDest[2].AddVertex(kCorner2, uiColor, uiTexture, fAge);
            pkDest[3].AddVertex(kCorner3, uiColor, uiTexture, fAge);
            pkDest += 4;
        }
    }
}
