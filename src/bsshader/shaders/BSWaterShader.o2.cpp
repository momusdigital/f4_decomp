// Functions of bsshader/shaders/BSWaterShader in the original source (src: PDB 1.10.155).
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint4.h"
#include <math.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "NiPoint2.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/BSEventFlag.h"
#include "types/BSCullingProcess.h"
#include "types/BSFadeNode.h"
#include "types/BSEffectShaderData.h"

// @f4 0x14288d100  bsshader/shaders/BSWaterShader.cpp:514
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_BSWaterShader_SetupGeometry {
// BSWaterShader::SetupGeometry: sets up one water surface for drawing. It maps the per-geometry constants of the
// vertex shader (and of the pixel shader where the technique has pixel constants), fills them (the transforms, the
// water plane with the eye's distance to it, two terms of the projection, the lights that affect water with their
// linear colours, the flag for vertex-coloured water), flushes and applies them, picks the stencil mode from the
// technique and the surface's stencil mask, and binds the textures the technique samples: the reflection, the
// render targets of refraction, depth and displacement, and the three normal maps.
//
// src: PC_PDB_2019 0x14288d100 (function name)
// src: PDB 1.10.155 (class, member, parameter, local, enumerator and helper names, layouts, virtual slots; the
//      bodies of the inline helpers are written from the game's own out-of-line copies of them)
// src: Microsoft Direct3D 11 API (public: ID3D11Resource, ID3D11Buffer, ID3D11ShaderResourceView, D3D11_MAP,
//      D3D11_MAPPED_SUBRESOURCE, ID3D11DeviceContext::Map, Unmap, VSSetConstantBuffers and PSSetConstantBuffers;
//      DirectX::XMMATRIX)

#define NIPOINT4_SPECIAL_MEMBERS

// The layouts name each instance field. Opaque base ranges use the offset as their name.
// Unused aggregate members are represented by storage of the indicated type's size.

struct ID3D11ShaderResourceView;

// src: Microsoft Direct3D 11 API and DirectXMath
struct ID3D11Resource
{
    virtual long QueryInterface(const struct _GUID& riid, void** object);
};

// src: Microsoft Direct3D 11 API and DirectXMath
struct ID3D11Buffer : public ID3D11Resource
{
};

// src: Microsoft Direct3D 11 API and DirectXMath
enum D3D11_MAP
{
    D3D11_MAP_READ = 1,
    D3D11_MAP_WRITE = 2,
    D3D11_MAP_READ_WRITE = 3,
    D3D11_MAP_WRITE_DISCARD = 4,
    D3D11_MAP_WRITE_NO_OVERWRITE = 5
};

// src: Microsoft Direct3D 11 API and DirectXMath
struct D3D11_MAPPED_SUBRESOURCE
{
    void* pData;
    unsigned int RowPitch;
    unsigned int DepthPitch;
};

// the device context: only Map, Unmap and the constant-buffer setters of two shader stages are used here; the
// other slots are named by their vtable offset
// src: Microsoft Direct3D 11 API and DirectXMath
struct ID3D11DeviceContext
{
    virtual long QueryInterface(const struct _GUID& riid, void** object);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers(unsigned int startSlot, unsigned int bufferCount, ID3D11Buffer* const* buffers);
    virtual void PSSetShaderResources();
    virtual void PSSetShader();
    virtual void PSSetSamplers();
    virtual void VSSetShader();
    virtual void DrawIndexed();
    virtual void Draw();
    virtual long Map(ID3D11Resource* resource, unsigned int subresource, D3D11_MAP mapType, unsigned int mapFlags,
                     D3D11_MAPPED_SUBRESOURCE* mapped);
    virtual void Unmap(ID3D11Resource* resource, unsigned int subresource);
    virtual void PSSetConstantBuffers(unsigned int startSlot, unsigned int bufferCount, ID3D11Buffer* const* buffers);
};

namespace DirectX
{
    // src: Microsoft Direct3D 11 API and DirectXMath
    struct XMMATRIX
    {
        __m128 r[4];
    };
}


// src: PDB 1.10.155 (types referenced by the layouts below)
struct ID3D11Texture2D;
struct ID3D11UnorderedAccessView;
struct ID3D11VertexShader;
struct ID3D11PixelShader;
struct ID3D11InputLayout;
struct ID3D11Query;
class NiNode;
class NiProperty;
class NiCamera;
class NiCollisionObject;
class BSPortalGraph;
class BSLensFlareRenderData;
class ShadowSceneNode;
class BSInstanceGroupPass;
class BSRenderPass;
class BSShader;
namespace BSSkin { class Instance; }
namespace NVFlex { class DebrisInstanceGroupPass; }
namespace BSGraphics
{
    class TextureStreamData;
    class DomainShader;
    class HullShader;
}

// src: PDB 1.10.155 (type and members)
class NiColor
{
public:
    // The colour with each channel raised to the power 2.2.
    NiColor Linearize() const
    {
        NiColor result;
        result.r = powf(r, 2.2f);
        result.g = powf(g, 2.2f);
        result.b = powf(b, 2.2f);
        return result;
    }

    NiColor operator*(float fScalar) const
    {
        NiColor result = *this;
        result.r *= fScalar;
        result.g *= fScalar;
        result.b *= fScalar;
        return result;
    }

    float r;
    float g;
    float b;
};

// src: PDB 1.10.155 (type and members)
class NiColorA
{
public:
    // The colour with alpha zero.
    NiColorA& operator=(const NiColor& kColor)
    {
        r = kColor.r;
        g = kColor.g;
        b = kColor.b;
        a = 0.0f;
        return *this;
    }

    float r;
    float g;
    float b;
    float a;
};

// src: PDB 1.10.155 (type and members)
class NiPlane
{
public:
    const NiPoint3& GetNormal() const { return m_kNormal; }
    float Distance(const NiPoint3& kPoint) const { return m_kNormal.Dot(kPoint) - m_fConstant; }

    NiPoint3 m_kNormal;  // 0
    float m_fConstant;   // C
};

namespace BSGraphics
{
    // src: PDB 1.10.155 (type and members)
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T = 0,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T = 1,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T = 2,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T = 3
    };

    // src: PDB 1.10.155 (type and members)
    enum TextureFilterMode
    {
        TEXTURE_FILTER_MODE_NEAREST = 0,
        TEXTURE_FILTER_MODE_BILERP = 1,
        TEXTURE_FILTER_MODE_TRILERP = 2,
        TEXTURE_FILTER_MODE_ANISO = 3,
        TEXTURE_FILTER_MODE_COMP_BILERP = 4
    };

    // src: PDB 1.10.155 (type and members)
    enum ConstantGroupLevel
    {
        CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
        CONSTANT_GROUP_LEVEL_MATERIAL = 1,
        CONSTANT_GROUP_LEVEL_GEOMETRY = 2,
        CONSTANT_GROUP_LEVEL_COUNT = 3
    };

    // src: PDB 1.10.155 (type and members)
    enum DepthStencilDepthMode
    {
        DEPTH_STENCIL_DEPTH_MODE_DISABLED = 0,
        DEPTH_STENCIL_DEPTH_MODE_TEST = 1,
        DEPTH_STENCIL_DEPTH_MODE_WRITE = 2,
        DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE = 3
    };

    // src: PDB 1.10.155 (type and members)
    enum DepthStencilStencilMode
    {
        DEPTH_STENCIL_STENCIL_MODE_DISABLED = 0,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE = 1,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00000001 = 2,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00000010 = 3,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00000100 = 4,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00001000 = 5,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00010000 = 6,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00100000 = 7,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM01000000 = 8,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM10000000 = 9,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_INCREMENT = 10,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_GREATER_KEEP = 11,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP = 12,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00000001 = 13,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00000010 = 14,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00000100 = 15,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00001000 = 16,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00010000 = 17,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00100000 = 18,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM01000000 = 19,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM10000000 = 20,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE = 21,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM00000010 = 22,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM00000100 = 23,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM00001000 = 24,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM00010000 = 25,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM00100000 = 26,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM01000000 = 27,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_REPLACE_RM10000000 = 28,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_NOT_EQUAL_REPLACE_RM00000001 = 29,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT = 30,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00000010 = 31,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00000100 = 32,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00001000 = 33,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00010000 = 34,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00100000 = 35,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM01000000 = 36,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM10000000 = 37
    };

    // src: PDB 1.10.155 (type and members)
    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    // src: PDB 1.10.155 (type and members)
    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        uint64_t Header;  // TextureHeader
        unsigned int PendingRequests;  // BSTAtomicValue<unsigned int>
        unsigned int uiRefCount;
        unsigned int uiCreationFrame;
        unsigned char uiMinLOD;
        unsigned char uiDegradeLevel;
        unsigned char usDesiredDegradeLevel;
        unsigned char usFlags;
    };

    // src: PDB 1.10.155 (type and members)
    class VertexShader
    {
    public:
        unsigned int uiID;
        ID3D11VertexShader* pShader;
        unsigned int uiByteCodeSize;
        ConstantGroup ConstantBuffers[3];
        unsigned __int64 uiShaderDesc;
        unsigned char ConstantTable[32];
    };

    // src: PDB 1.10.155 (type and members)
    class PixelShader
    {
    public:
        unsigned int uiID;
        ID3D11PixelShader* pShader;
        ConstantGroup ConstantBuffers[3];
        unsigned char ConstantTable[32];
    };

    // src: PDB 1.10.155 (type and members)
    struct ViewData
    {
        float kViewPort[4];  // NiRect<float>
        NiPoint2 kViewDepthRange;
        __m128 kViewUp;
        __m128 kViewRight;
        __m128 kViewDir;
        DirectX::XMMATRIX kViewMat;
        DirectX::XMMATRIX kProjMat;
        DirectX::XMMATRIX kViewProjMat;
        DirectX::XMMATRIX kViewProjUnjittered;
        DirectX::XMMATRIX kCurrentViewProjUnjittered;
        DirectX::XMMATRIX kPreviousViewProjUnjittered;
        DirectX::XMMATRIX kInv1stPersonProjMat;
    };

    // src: PDB 1.10.155 (type and members)
    struct RendererShadowState
    {
        void SetDirty(int aiIndex) { uiDirty |= 1 << aiIndex; }
        void SetTextureDirty(int aiIndex) { uiPSTextureDirty |= 1 << aiIndex; }
        void SetTextureStateDirty(int aiIndex) { uiPSTextureStateDirty |= 1 << aiIndex; }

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
        int eSetRenderTargetMode[8];  // SetRenderTargetMode
        int eSetDepthStencilMode;  // SetRenderTargetMode
        int eSetCubeMapRenderTargetMode;  // SetRenderTargetMode
        int CurrentRenderTargetIndex;
        int CurrentDepthStencilTargetIndex;
        int CurrentCubeMapRenderTargetIndex;
        float ViewPort[6];  // D3D11_VIEWPORT
        DepthStencilDepthMode eDepthStencilDepthMode;
        DepthStencilStencilMode eDepthStencilStencilMode;
        int eDepthStencilExMode;  // DepthStencilExtraMode
        unsigned int uiStencilRef;
        int eRasterStateFillMode;  // RasterStateFillMode
        int eRasterStateCullMode;  // RasterStateCullMode
        int eRasterStateDepthBiasMode;  // RasterStateDepthBiasMode
        int eRasterStateScissorMode;  // RasterStateScissorMode
        int eAlphaBlendMode;  // AlphaBlendMode
        int eAlphaBlendAlphaToCoverage;  // AlphaBlendAlphaToCoverage
        int eAlphaBlendWriteMode;  // AlphaBlendWriteMode
        bool bAlphaTestEnabled;
        float fAlphaTestRef;
        TextureAddressMode eVSTextureAddressMode[16];
        TextureFilterMode eVSTextureFilterMode[16];
        ID3D11ShaderResourceView* pVSTexture[16];
        unsigned int uiVSTextureMinLodMode[16];
        TextureAddressMode eDSTextureAddressMode[16];
        TextureFilterMode eDSTextureFilterMode[16];
        ID3D11ShaderResourceView* pDSTexture[16];
        unsigned int uiDSTextureMinLodMode[16];
        TextureAddressMode ePSTextureAddressMode[16];
        TextureFilterMode ePSTextureFilterMode[16];
        ID3D11ShaderResourceView* pPSTexture[16];
        unsigned int uiPSTextureMinLodMode[16];
        TextureAddressMode eCSTextureAddressMode[16];
        TextureFilterMode eCSTextureFilterMode[16];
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
        int eTopology;  // D3D_PRIMITIVE_TOPOLOGY
        __declspec(align(16)) NiPoint3A PosAdjust;  // 6B0, before PreviousPosAdjust and the camera data
        NiPoint3A PreviousPosAdjust;
        ViewData CameraData;
        float ClearColor[4];
        float PreviousClearColor[4];
        unsigned char ClearStencil;
    };

    // src: PDB 1.10.155 (type and members)
    class Context
    {
    public:
        ConstantGroup& GetConstantBuffer(VertexShader* apShader, ConstantGroupLevel aeLevel);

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
        RendererShadowState LastDrawCallShadowState;
        ID3D11Buffer* pDynamicVertexBuffer[8];
        ID3D11Query* pDynamicVertexBufferAvailQuery[8];
        int bDynamicVertexBufferAvail[8];
        unsigned int uiCurrentDynamicVertexBuffer;
        unsigned int uiCurrentDynamicVertexBufferOffset;
        ID3D11Buffer* pSharedParticleIndexBuffer;
        ID3D11Buffer* pSharedParticleStaticBuffer;
        ConstantGroup VertexConstantBuffersA[3];
        ConstantGroup PixelConstantBuffersA[3];
        ConstantGroup DomainConstantBuffersA[3];
        ConstantGroup HullConstantBuffersA[3];
        ConstantGroup ComputeConstantBuffersA[3];
        uint8_t InputLayoutMap[0x30];  // BSTHashMap<unsigned __int64,ID3D11InputLayout*,BSTDefaultScatterTable>
        ID3D11InputLayout* pParticleShaderInputLayout;
    };

    void CheckCurrentThread();
}

extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;  // BSGraphics::pContext (src: PDB 1.10.155)
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)
// src: PDB 1.10.155 (the two GetShaderConstantPointer overloads' local arrays tmp, vertex then pixel)
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[16];
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[16];

namespace BSGraphics
{
    // The renderer state of this thread's context, else of the default context.
    // src: PDB 1.10.155 (function and parameters)
    inline RendererShadowState& GetRendererShadowState()
    {
        Context* pcontext = BSGraphics_pCurContext;
        return pcontext ? pcontext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
    }

    // src: PDB 1.10.155 (type and members)
    class Renderer
    {
    public:
        // The shader's constant group of one level, mapped for writing.
        ConstantGroup* GetShaderConstantGroup(VertexShader* apShader, ConstantGroupLevel aeLevel)
        {
            CheckCurrentThread();
            ConstantGroup& group = BSGraphics_pCurContext->GetConstantBuffer(apShader, aeLevel);
            if (group.pBuffer) {
                D3D11_MAPPED_SUBRESOURCE mapped;
                BSGraphics_pContext->Map(group.pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
                group.pData = static_cast<float*>(mapped.pData);
            }
            return &group;
        }

        ConstantGroup* GetShaderConstantGroup(PixelShader* apShader, ConstantGroupLevel aeLevel);

        // Where a constant of the shader lives in the group's data; a constant the shader does not use lands in a
        // scratch array. The last parameter has no name and is not used, so the calls below pass 1 for it: the
        // value the game passes cannot be read from its code.
        float* GetShaderConstantPointer(VertexShader* apShader, ConstantGroup* apConstantGroup,
                                        unsigned int auiConstantIndex, unsigned int)
        {
            unsigned char offset = apShader->ConstantTable[auiConstantIndex];
            if (offset != 0xFF)
                return apConstantGroup->pData + offset;
            return BSGraphics_Renderer_GetShaderConstantPointer_tmp;
        }

        float* GetShaderConstantPointer(PixelShader* apShader, ConstantGroup* apConstantGroup,
                                        unsigned int auiConstantIndex, unsigned int)
        {
            unsigned char offset = apShader->ConstantTable[auiConstantIndex];
            if (offset != 0xFF)
                return apConstantGroup->pData + offset;
            return BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
        }

        void FlushConstantGroup(ConstantGroup* apConstantGroup)
        {
            if (apConstantGroup->pBuffer)
                BSGraphics_pContext->Unmap(apConstantGroup->pBuffer, 0);
        }

        void FlushConstantGroup(ConstantGroup* apConstantGroup1, ConstantGroup* apConstantGroup2)
        {
            CheckCurrentThread();
            if (apConstantGroup1->pBuffer)
                BSGraphics_pContext->Unmap(apConstantGroup1->pBuffer, 0);
            if (apConstantGroup2->pBuffer)
                BSGraphics_pContext->Unmap(apConstantGroup2->pBuffer, 0);
        }

        void ApplyConstantGroupVS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
        {
            RendererShadowState& state = GetRendererShadowState();
            if (aeLevel >= CONSTANT_GROUP_LEVEL_COUNT || apConstantGroup->pBuffer != state.pVertexConstantBuffer[aeLevel]) {
                BSGraphics_pContext->VSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
                if (aeLevel < CONSTANT_GROUP_LEVEL_COUNT)
                    state.pVertexConstantBuffer[aeLevel] = apConstantGroup->pBuffer;
            }
        }

        void ApplyConstantGroupVSPS(ConstantGroup* apConstantGroupVS, ConstantGroup* apConstantGroupPS,
                                    ConstantGroupLevel aeLevel)
        {
            CheckCurrentThread();
            RendererShadowState& state = GetRendererShadowState();
            if (aeLevel >= CONSTANT_GROUP_LEVEL_COUNT || apConstantGroupVS->pBuffer != state.pVertexConstantBuffer[aeLevel]) {
                BSGraphics_pContext->VSSetConstantBuffers(aeLevel, 1, &apConstantGroupVS->pBuffer);
                if (aeLevel < CONSTANT_GROUP_LEVEL_COUNT)
                    state.pVertexConstantBuffer[aeLevel] = apConstantGroupVS->pBuffer;
            }
            if (aeLevel >= CONSTANT_GROUP_LEVEL_COUNT || apConstantGroupPS->pBuffer != state.pPixelConstantBuffer[aeLevel]) {
                BSGraphics_pContext->PSSetConstantBuffers(aeLevel, 1, &apConstantGroupPS->pBuffer);
                if (aeLevel < CONSTANT_GROUP_LEVEL_COUNT)
                    state.pPixelConstantBuffer[aeLevel] = apConstantGroupPS->pBuffer;
            }
        }

        void DepthStencilStateSetDepthMode(DepthStencilDepthMode aeMode)
        {
            RendererShadowState& state = GetRendererShadowState();
            if (state.eDepthStencilDepthMode != aeMode) {
                state.SetDirty(2);
                state.eDepthStencilDepthMode = aeMode;
            }
        }

        void DepthStencilStateSetStencilMode(DepthStencilStencilMode aeMode, unsigned int auiRef)
        {
            RendererShadowState& state = GetRendererShadowState();
            if (state.eDepthStencilStencilMode != aeMode || state.uiStencilRef != auiRef) {
                state.eDepthStencilStencilMode = aeMode;
                state.uiStencilRef = auiRef;
                state.SetDirty(2);
            }
        }

        void SetTexture(unsigned int auiStage, Texture* apTexture)
        {
            ID3D11ShaderResourceView* pview = apTexture ? apTexture->pSRView : 0;
            RendererShadowState& state = GetRendererShadowState();
            if (state.pPSTexture[auiStage] != pview) {
                state.pPSTexture[auiStage] = pview;
                state.SetTextureDirty(auiStage);
                if (apTexture && state.uiPSTextureMinLodMode[auiStage] != apTexture->uiMinLOD) {
                    state.uiPSTextureMinLodMode[auiStage] = apTexture->uiMinLOD;
                    state.SetTextureStateDirty(auiStage);
                }
            }
        }

        // Q14: set each mode before marking it dirty, kept for the bytes. Reversing these pairs changes 20 bytes.
        void SetTextureMode(unsigned int auiStage, TextureAddressMode aeAddrMode, TextureFilterMode aeFilterMode)
        {
            RendererShadowState& state = GetRendererShadowState();
            if (state.ePSTextureAddressMode[auiStage] != aeAddrMode) {
                state.ePSTextureAddressMode[auiStage] = aeAddrMode;
                state.SetTextureStateDirty(auiStage);
            }
            if (state.ePSTextureFilterMode[auiStage] != aeFilterMode) {
                state.ePSTextureFilterMode[auiStage] = aeFilterMode;
                state.SetTextureStateDirty(auiStage);
            }
        }

        bool bSkipNextPresent;
        void (*ResetRenderTargets)(void);
        uint8_t Data[0x25c0];  // RendererData
    };

    // src: PDB 1.10.155 (type and members)
    class RenderTargetManager
    {
    public:
        void SetTextureRenderTarget(unsigned int aStage, int aRenderTarget, bool aCopy);
        void SetTextureDepth(unsigned int aStage, int aDepthTarget);
        void SetTextureCubeMap(unsigned int aStage, int aCubemapTarget);

        uint8_t pRenderTargetDataA[100][0x20];  // RenderTargetProperties
        uint8_t pDepthStencilTargetDataA[12][0x18];  // DepthStencilTargetProperties
        uint8_t pCubeMapRenderTargetDataA[1][0x24];  // CubeMapRenderTargetProperties
        unsigned int RenderTargetIdA[100];
        unsigned int DepthStencilTargetIdA[12];
        unsigned int CubeMapRenderTargetIdA[1];
        float fDynamicWidthRatio;
        float fDynamicHeightRatio;
        float fLowestWidthRatio;
        float fLowestHeightRatio;
        float fRatioIncreasePerSeconds;
        float fRatioDecreasePerSeconds;
        float fMovementDelta;
        bool bIncreaseResolution;
        bool bFreezeResolution;
        bool bUpdateResolutionOnlyWhenMoving;
        bool bUseDynamicResolutionViewportAsDefaultViewport;
        bool bIsDynamicResolutionCurrentlyActivated;
        unsigned int iNbFramePause;
        unsigned int iNbFramesSinceLastIncrease;
        unsigned int uiDynamicResolutionDisabled;  // BSTAtomicValue<unsigned int>
        void (*Create)(void);
    };
}

namespace BSGraphics { extern Renderer gRenderer; }  // src: PC_PDB_2019 0x1461e0900
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;  // BSGraphics::gRenderTargetManager (src: PDB 1.10.155)

// src: PDB 1.10.155 (type and members)
class NiTexture
{
public:
    BSGraphics::Texture* QRendererTexture() const { return pRendererTexture; }

    uint8_t unknown000[0x10];  // NiObject
    uint64_t m_kName;  // BSFixedString
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    void* spStream;  // BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>
    BSGraphics::Texture* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
    bool m_bIsDDX : 1;
    bool m_bIsSRGB : 1;
};

namespace BSGraphics
{
    // src: PDB 1.10.155 (type and members)
    struct CameraStateData
    {
        ViewData CamViewData;
        NiPoint3 PosAdjust;
        NiPoint3 CurrentPosAdjust;
        NiPoint3 PreviousPosAdjust;
        const NiCamera* pReferenceCamera;
        bool UseJitter;
    };

    // src: PDB 1.10.155 (type and members)
    class State
    {
    public:
        unsigned int iCurrentFrame;
        float fOffsetX;
        float fOffsetY;
        unsigned int iCurrentFrameOffset;
        unsigned int iPreviousFrameOffset;
        uint8_t FogState[0x60];  // FogStateType
        int uiMultiSample;  // MultiSampleLevel
        unsigned int uiBackBufferWidth;
        unsigned int uiBackBufferHeight;
        unsigned int uiScreenWidth;
        unsigned int uiScreenHeight;
        float kFrameBufferViewport[4];  // NiRect<float>
        unsigned int uiFrameCount;
        unsigned int uiFrameID;
        bool bInsideFrame;
        bool bLetterbox;
        bool bAllowDepthBufferAsTexture;
        bool bShadows;
        bool bCompiledShaderThisFrame;
        int TaaState;  // TAA_STATE
        unsigned int TaaDisableCounter;
        unsigned int TrijuiceState;
        NiPointer<NiTexture> pDefaultTextureBlack;
        NiPointer<NiTexture> pDefaultTextureWhite;
        NiPointer<NiTexture> pDefaultTextureGrey;
        NiPointer<NiTexture> pDefaultHeightMap;
        NiPointer<NiTexture> pDefaultReflectionCubeMap;
        NiPointer<NiTexture> pDefaultFaceDetailMap;
        NiPointer<NiTexture> pDefaultHighFreqNormalMap;
        NiPointer<NiTexture> pDefaultTexEffectMap;
        NiPointer<NiTexture> pDefaultTextureWhiteNoiseMap;
        NiPointer<NiTexture> pDefaultTextureWhiteNoiseMapSmall;
        NiPointer<NiTexture> pDefaultTextureNormalMap;
        NiPointer<NiTexture> pDefaultTextureDiffuseMap;
        NiPointer<NiTexture> pDefaultSplineMap;
        NiPointer<NiTexture> pDefaultTextureDissolvePattern;
        Texture* pDefaultImagespaceLUT;
        NiPointer<NiTexture> pRotatedPoissonDiscLookupMap;
        unsigned int PresentImmediateThreshold;
        unsigned int PresentFlag;
        uint8_t kCameraDataCacheA[0x18];  // BSTArray<CameraStateData,BSTArrayHeapAllocator>
        CameraStateData CameraState;
        bool CommitTexturesOnCreation;
        bool ImmediateTextureLoads;
    };
}

extern BSGraphics::State BSGraphics_gState;  // BSGraphics::gState (src: PDB 1.10.155)
// ImageSpaceEffectWaterDisplacement::uiCurrDestRenderTarget (src: PDB 1.10.155)
extern unsigned int ImageSpaceEffectWaterDisplacement_uiCurrDestRenderTarget;

// src: PDB 1.10.155 (type and members)
class NiAVObject
{
public:
    const NiTransform& GetWorldTransform() const { return m_kWorld; }
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }

    uint8_t unknown000[0x28];  // NiObjectNET
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    __m128 m_kWorldBound;  // NiBound
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;  // NiTFlags<unsigned __int64,NiAVObject>
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

// src: PDB 1.10.155 (type and members)
class BSGeometry : public NiAVObject
{
public:
    __m128 kModelBound;  // NiBound
    NiPointer<NiProperty> spProperties[2];
    NiPointer<BSSkin::Instance> spSkinInstance;
    void* pRendererData;
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    bool Registered;
};

// src: PDB 1.10.155 (type and members)
class NiLight : public NiAVObject
{
public:
    const NiColor& GetDiffuseColor() const { return m_kDiff; }
    const NiColor& GetSpecularColor() const { return m_kSpec; }
    float GetDimmer() const { return m_fDimmer; }

    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
    __m128 ModelBound;  // NiBound
    void* m_pvRendererData;
};

// src: PDB 1.10.155 (type and members)
class BSLight
{
public:
    float GetLODDimmer() const { return fLODDimmer; }
    NiLight* GetLight() const { return spLight; }
    bool QAffectWater() { return bAffectWater; }

    uint8_t unknown000[0x10];  // NiRefObject
    float fLODDimmer;
    float fLuminance;
    unsigned int usFrustumCull;
    __m128 kGoboProjection[4];  // DirectX::XMFLOAT4X4A
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    // src: PDB 1.10.155 (overlapping light shape parameters)
    union
    {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiPointer<NiLight> spLight;
    uint8_t lFadeNodeList[0x20];  // FadeNodeListT<NiPointer<BSFadeNode> >
    uint64_t FadeNodeListLock;  // BSSpinLock
    void* kGeomListFence;
    uint8_t kMultiboundRooms[0x18];  // BSTArray<BSMultiBoundNode*,BSTArrayHeapAllocator>
    uint8_t kPortals[0x18];  // BSTArray<BSPortal*,BSTArrayHeapAllocator>
    uint8_t kProcessedNodes[0x18];  // BSTArray<NiNode*,BSTArrayHeapAllocator>
    BSPortalGraph* pPortalGraph;
    BSCullingProcess* pCullingProcess;
    NiPointer<BSGeometry> spGeometry;
    NiPointer<NiCamera> spCamera;
    NiPointer<NiTexture> spGoboTexture;
    unsigned int uiAddFadeNodeLock;
    unsigned int LensFlareLastFrame;
    unsigned int LensFlareFrameCount;
    unsigned int LensFlareIndex;
    bool bPointLight;
    bool bAmbientLight;
    bool bDynamicLight;
    bool bPortalStrict;
    bool bShowDebugTexture;
    bool bAffectLand;
    bool bAffectWater;
    bool bLODFade;
    bool bSpecular;
    bool bAttenuationOnly;
    bool bIgnoreRoughness;
    bool bIgnoreRim;
    bool bOccluded;
    bool bStencilVolume;
    bool bTemporary;
    int kShape;  // BSLight::eShape
    BSLensFlareRenderData* pLensFlare;
};

// src: PDB 1.10.155 (type and members)
class BSShaderAccumulator
{
public:
    const NiPoint3A& QEyePosition() const { return kEyePosition; }

    uint8_t unknown000[0x58];  // NiAlphaAccumulator
    unsigned int uiSunPixelCount;
    bool bWaitingForSunQueury;
    float fPercentSunOccludedStored;
    uint64_t pSunTests[3][3];  // SunOcclusionTest
    bool b1stPerson;
    bool bZPrePass;
    NiColorA kSilhouetteColor;
    bool bRenderDecals;
    uint64_t BatchRenderer[0x90];  // BSBatchRenderer
    unsigned int uicurrentPass;
    unsigned int icurrentBucket;
    bool bcurrentActiveA;
    ShadowSceneNode* pActiveShadowSceneNode;
    int eRenderMode;  // BSShaderManager::etRenderMode
    NiPointer<BSLight> spShadowLight;
    __declspec(align(16)) NiPoint3A kEyePosition;  // 570, accumulator size 590
    unsigned int uiDepthPassIndex;
};

// src: PDB 1.10.155 (type and members)
class BSShaderManager
{
public:
    // BSShaderManager::GetCurrentAccumulator (src: PDB 1.10.155)
    static BSShaderAccumulator* GetCurrentAccumulator();
};

// src: PDB 1.10.155 (type and members)
class BSShaderMaterial : public BSIntrusiveRefCounted
{
public:
    virtual ~BSShaderMaterial();
    NiPoint2 kTexCoordOffset[2];
    NiPoint2 kTexCoordScale[2];
    unsigned int uiHashKey;
    unsigned int uiUniqueCode;
};

// src: PDB 1.10.155 (type and members)
class BSWaterShaderMaterial : public BSShaderMaterial
{
public:
    NiTexture* QStaticReflectionTexture() const { return spStaticReflectionMap; }

    NiPointer<NiTexture> spStaticReflectionMap;
    NiPointer<NiTexture> spNormalMap01;
    NiPointer<NiTexture> spNormalMap02;
    NiPointer<NiTexture> spNormalMap03;
    NiColorA kShallowColor;
    NiColorA kDeepColor;
    NiColorA kReflectionColor;
    NiColorA kUnderwaterFogColor;
    NiColorA kLightSiltColor;
    NiColorA kDarkSiltColor;
    NiColorA kVarAmounts;
    NiColorA kWaterParams;
    NiColorA kWaterParams2;
    NiColorA kWaterParams3;
    NiColorA kWaterParams4;
    NiColorA kNormalsScroll1;
    NiColorA kNormalsScroll2;
    NiColorA kNormalsScale;
    NiColorA kNormalsAmplitude;
    NiPlane kReflectPlane;
    int uwTexOffsetX;
    int uwTexOffsetY;
    bool bUpdateConstants;
    bool bUseDefaultReflectionTexture;
    bool bUseSSR;
};

// src: PDB 1.10.155 (type and members)
class BSShaderProperty
{
public:
    uint8_t unknown000[0x28];  // NiShadeProperty
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    BSRenderPass* kRenderPassList;  // BSShaderProperty::RenderPassArray
    BSRenderPass* kDebugRenderPassList;  // BSShaderProperty::RenderPassArray
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    uint64_t ClearRenderPassesLock;  // BSNonReentrantSpinLock
};

// src: PDB 1.10.155 (type and members)
class BSWaterShaderProperty : public BSShaderProperty
{
public:
    BSWaterShaderMaterial* QWaterShaderMaterial() { return static_cast<BSWaterShaderMaterial*>(pMaterial); }
    bool GetWaterFlag(unsigned int auiFlag) const { return (uiWaterFlags & (1 << auiFlag)) > 0; }

    unsigned int uiWaterFlags;
    unsigned int iStencilMask;
    NiPlane kWaterPlane;
    BSRenderPass* kSimpleRenderPassArray;  // BSShaderProperty::RenderPassArray
    BSRenderPass* kRainOcclusionMapRenderPassList;  // BSShaderProperty::RenderPassArray
    uint8_t kLightData[0x28];  // BSShaderPropertyLightData
};

// src: PDB 1.10.155 (type and members)
class BSRenderPass
{
public:
    BSShaderProperty* GetShaderProperty() const { return pShaderProperty; }
    BSLight** QLights() const { return ppSceneLights; }
    unsigned char QNumLights() const { return ucNumLights; }

    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    BSInstanceGroupPass* pInstanceGroupPass;
    NiPointer<NVFlex::DebrisInstanceGroupPass> pDebrisInstanceGroupPass;
    BSLight** ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned int uiPassEnum;
    unsigned char eAccumulationHint;
    unsigned char ucExtraParam;
    unsigned char ucLODMode;
    bool bFirstPerson;
    unsigned char ucNumLights;
};

extern BSGraphics::VertexShader* BSShader_pCurrentVertexShader;  // BSShader::pCurrentVertexShader (src: PDB 1.10.155)
extern BSGraphics::PixelShader* BSShader_pCurrentPixelShader;   // BSShader::pCurrentPixelShader (src: PDB 1.10.155)

// The technique number's field above its thirteen flag bits: the count of specular lights when under eight, else
// the kind of pass (9 and 10 are the two stencil passes).
namespace BSWaterShaderUniqueFeatures
{
    // src: PDB 1.10.155 (function and parameters)
    inline unsigned int GetUniqueFeature(unsigned int auiID) { return (auiID >> 13) & 0xF; }

    // src: PDB 1.10.155 (function and parameters)
    inline unsigned int GetNumSpecularLights(unsigned int auiID)
    {
        unsigned int feature = GetUniqueFeature(auiID);
        return feature < 8 ? feature : 0;
    }
}

// src: PDB 1.10.155 (type and members)
class BSShader
{
public:
    virtual ~BSShader();
    virtual void DeleteThis();
    virtual bool SetupTechnique(unsigned int);
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupMaterial(const BSShaderMaterial*);
    virtual void RestoreMaterial(const BSShaderMaterial*);
    virtual void SetupMaterialSecondary(const BSShaderMaterial*);
    virtual void SetupGeometry(BSRenderPass* apCurrentPass);

    static BSGraphics::Texture* QBSGraphicsTexture(NiTexture* apTexture)
    {
        return apTexture ? apTexture->QRendererTexture() : 0;
    }

    uint8_t unknown008[0x10];  // rest of NiRefObject and BSReloadShaderI
    int iShaderType;
    uint64_t VertexShaderMap[6];  // BSShaderTechniqueIDMap::MapType<BSGraphics::VertexShader*>
    uint64_t HullShaderMap[6];  // BSShaderTechniqueIDMap::MapType<BSGraphics::HullShader*>
    uint64_t DomainShaderMap[6];  // BSShaderTechniqueIDMap::MapType<BSGraphics::DomainShader*>
    uint64_t PixelShaderMap[6];  // BSShaderTechniqueIDMap::MapType<BSGraphics::PixelShader*>
    uint64_t ComputeShaderMap[6];  // BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader*>
    const char* pFXPFilename;
};

// src: PDB 1.10.155 (type and members)
class BSWaterShader : public BSShader
{
public:
    virtual void SetupGeometry(BSRenderPass* apCurrentPass);

protected:
    void GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld);
    void GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld);
    void GeometrySetupConstantTextureProj(BSGraphics::ConstantGroup* apPerGeometryPS, const NiTransform& aWorld);

    unsigned int uiCurrentDecl;
    unsigned int uiCurrentTechniqueID;  // 11C
};

// src: PC_PDB_2019 0x14288d100
void BSWaterShader::SetupGeometry(BSRenderPass* apCurrentPass)
{
    unsigned int kind = BSWaterShaderUniqueFeatures::GetUniqueFeature(uiCurrentTechniqueID);
    unsigned int technique = uiCurrentTechniqueID;
    bool pixelConstants = true;
    bool stencilPass = false;
    if ((technique & 0x800) && !(technique & 0x1000))
        pixelConstants = false;
    if (kind == 9 || kind == 10)
        stencilPass = true;

    const NiTransform& world = apCurrentPass->pGeometry->GetWorldTransform();
    BSWaterShaderProperty* pproperty = static_cast<BSWaterShaderProperty*>(apCurrentPass->GetShaderProperty());
    BSWaterShaderMaterial* pmaterial = pproperty->QWaterShaderMaterial();

    BSGraphics::ConstantGroup* pvertexGroup =
        BSGraphics::gRenderer.GetShaderConstantGroup(BSShader_pCurrentVertexShader, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    BSGraphics::ConstantGroup* ppixelGroup = pixelConstants
        ? BSGraphics::gRenderer.GetShaderConstantGroup(BSShader_pCurrentPixelShader, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY)
        : 0;

    GeometrySetupConstantWorldViewProj(pvertexGroup, world);
    if (BSShader_pCurrentVertexShader->ConstantTable[1] != 0xFF)
        GeometrySetupConstantWorld(pvertexGroup, world);

    if (pixelConstants && !stencilPass) {
        if (BSShader_pCurrentPixelShader->ConstantTable[0] != 0xFF)
            GeometrySetupConstantTextureProj(ppixelGroup, world);

        if (BSShader_pCurrentPixelShader->ConstantTable[10] != 0xFF) {
            // the water plane, with the eye's distance to it
            NiPoint3 normal = pproperty->kWaterPlane.GetNormal();  // Q14: the plane normal copy, kept for the bytes (the PDB lists no such local). Omitting this pair gave 5435 bytes and 338 differing rows versus 5447 and 258 in the earlier control.
            const NiPoint3& viewEye = BSShaderManager::GetCurrentAccumulator()->QEyePosition();
            NiPoint3 eye; // Q14: ordered eye copy, 5447 bytes and 249 differing rows. Direct distance gives 5447 and 258.
            eye.y = viewEye.y;
            eye.x = viewEye.x;
            eye.z = viewEye.z;
            float distance = pproperty->kWaterPlane.Distance(eye);  // Q14: the eye distance to the plane, kept for the bytes (the PDB lists no such local). Measured with the normal above.
            reinterpret_cast<NiPoint4*>(BSGraphics::gRenderer.GetShaderConstantPointer(BSShader_pCurrentPixelShader, ppixelGroup, 10, 1))->Set(
                normal.x, normal.y, normal.z, distance);
        }

        if (BSShader_pCurrentPixelShader->ConstantTable[11] != 0xFF) {
            float* pprojection = BSGraphics::gRenderer.GetShaderConstantPointer(BSShader_pCurrentPixelShader, ppixelGroup, 11, 1);
            const BSGraphics::RendererShadowState& state = BSGraphics::GetRendererShadowState();
            float projectionX = state.CameraData.kProjMat.r[0].m128_f32[0];  // Q14: the first projection term, kept for the bytes (the PDB lists no such local). Omitting both terms gave 5435 bytes and 300 differing rows versus 5447 and 258 in the earlier control.
            float projectionY = state.CameraData.kProjMat.r[1].m128_f32[1];  // Q14: the second projection term, kept for the bytes (the PDB lists no such local). Measured with the first term above.
            pprojection[0] = projectionX;
            pprojection[1] = projectionY;
        }

        unsigned int techniqueLights = BSWaterShaderUniqueFeatures::GetNumSpecularLights(technique);
        unsigned int lightCount = apCurrentPass->QNumLights();
        if (techniqueLights < lightCount)
            lightCount = techniqueLights;
        if (lightCount != 0 && BSShader_pCurrentPixelShader->ConstantTable[15] != 0xFF) {
            NiPoint4* ppositions = reinterpret_cast<NiPoint4*>(
                BSGraphics::gRenderer.GetShaderConstantPointer(BSShader_pCurrentPixelShader, ppixelGroup, 16, lightCount));
            NiColorA* pcolors = reinterpret_cast<NiColorA*>(
                BSGraphics::gRenderer.GetShaderConstantPointer(BSShader_pCurrentPixelShader, ppixelGroup, 17, lightCount));
            *BSGraphics::gRenderer.GetShaderConstantPointer(BSShader_pCurrentPixelShader, ppixelGroup, 15, 1) = static_cast<float>(lightCount);
            // the first light of the pass is skipped
            for (unsigned int light = 1; light <= lightCount; ++light) {
                NiLight* pnilight = apCurrentPass->QLights()[light]->GetLight();
                if (apCurrentPass->QLights()[light]->QAffectWater() && pnilight) {
                    // the specular colour's red channel carries the light's radius
                    const NiPoint3& position = pnilight->GetWorldTranslate();
                    NiPoint4 lightPosition; // Q14: field copy via assignment. Direct Set gave 5443 bytes and 291 differing rows versus 5447 and 258.
                    lightPosition.Set(position.x, position.y, position.z, pnilight->GetSpecularColor().r);
                    ppositions[light - 1] = lightPosition;
                    float dimmer = pnilight->GetDimmer() * apCurrentPass->QLights()[light]->GetLODDimmer();  // Q14: the light dimmer product, kept for the bytes (the PDB lists no such local). In the earlier control the inline expression gave 5407 bytes and 365 differing rows versus 5447 and 258.
                    NiColor pcolor = pnilight->GetDiffuseColor().Linearize();
                    pcolors[light - 1] = pcolor * dimmer;
                }
            }
        }
    }

    if (BSShader_pCurrentVertexShader->ConstantTable[3] != 0xFF) {
        float* pvertexColor = BSGraphics::gRenderer.GetShaderConstantPointer(BSShader_pCurrentVertexShader, pvertexGroup, 3, 1);
        *pvertexColor = pproperty->GetWaterFlag(8) ? 1.0f : 0.0f;
    }

    if (pixelConstants && !stencilPass) {
        BSGraphics::gRenderer.FlushConstantGroup(pvertexGroup, ppixelGroup);
        BSGraphics::gRenderer.ApplyConstantGroupVSPS(pvertexGroup, ppixelGroup, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    } else {
        BSGraphics::CheckCurrentThread();
        BSGraphics::gRenderer.FlushConstantGroup(pvertexGroup);
        BSGraphics::CheckCurrentThread();
        BSGraphics::gRenderer.ApplyConstantGroupVS(pvertexGroup, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    }

    if (kind == 10) {
        BSGraphics::gRenderer.DepthStencilStateSetDepthMode(BSGraphics::DEPTH_STENCIL_DEPTH_MODE_DISABLED);
        if (BSWaterShaderUniqueFeatures::GetNumSpecularLights(technique) == 0) {
            switch (pproperty->iStencilMask) {
            case 0x02:
                BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                    BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00000010, 0xFF);
                break;
            case 0x04:
                BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                    BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00000100, 0xFF);
                break;
            case 0x08:
                BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                    BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00001000, 0xFF);
                break;
            case 0x10:
                BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                    BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00010000, 0xFF);
                break;
            case 0x20:
                BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                    BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM00100000, 0xFF);
                break;
            case 0x40:
                BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                    BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM01000000, 0xFF);
                break;
            case 0x80:
                BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                    BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_INCREMENT_RM10000000, 0xFF);
                break;
            }
        }
    } else if (kind == 9) {
        switch (pproperty->iStencilMask) {
        case 0x01:
            BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00000001, pproperty->iStencilMask);
            break;
        case 0x02:
            BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00000010, pproperty->iStencilMask);
            break;
        case 0x04:
            BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00000100, pproperty->iStencilMask);
            break;
        case 0x08:
            BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00001000, pproperty->iStencilMask);
            break;
        case 0x10:
            BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00010000, pproperty->iStencilMask);
            break;
        case 0x20:
            BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM00100000, pproperty->iStencilMask);
            break;
        case 0x40:
            BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM01000000, pproperty->iStencilMask);
            break;
        case 0x80:
            BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE_WM10000000, pproperty->iStencilMask);
            break;
        default:
            BSGraphics::gRenderer.DepthStencilStateSetStencilMode(BSGraphics::DEPTH_STENCIL_STENCIL_MODE_DISABLED, 0xFF);
            break;
        }
    } else if (technique & 4) {
        if (technique & 0x40) {
            switch (pproperty->iStencilMask) {
            case 0x02:
                BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                    BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00000010, 0xFF);
                break;
            case 0x04:
                BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                    BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00000100, 0xFF);
                break;
            case 0x08:
                BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                    BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00001000, 0xFF);
                break;
            case 0x10:
                BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                    BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00010000, 0xFF);
                break;
            case 0x20:
                BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                    BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM00100000, 0xFF);
                break;
            case 0x40:
                BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                    BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM01000000, 0xFF);
                break;
            case 0x80:
                BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                    BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_EQUAL_KEEP_RM10000000, 0xFF);
                break;
            }
        } else {
            BSGraphics::gRenderer.DepthStencilStateSetStencilMode(
                BSGraphics::DEPTH_STENCIL_STENCIL_MODE_ENABLED_NOT_EQUAL_REPLACE_RM00000001, 1);
        }
    }

    if (technique & 4) {
        if (pmaterial->bUseDefaultReflectionTexture) {
            BSGraphics::gRenderer.SetTexture(3, QBSGraphicsTexture(BSGraphics_gState.pDefaultReflectionCubeMap));
            BSGraphics::gRenderer.SetTextureMode(3, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
                BSGraphics::TEXTURE_FILTER_MODE_BILERP);
        } else {
            // Q14: separate mode calls kept for the bytes. Sharing one after the branches gives 5447 bytes instead of 5327.
            if (pmaterial->QStaticReflectionTexture()) {
                BSGraphics::gRenderer.SetTexture(3, pmaterial->QStaticReflectionTexture()->QRendererTexture());
                BSGraphics::gRenderer.SetTextureMode(3, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
                    BSGraphics::TEXTURE_FILTER_MODE_BILERP);
            } else {
                BSGraphics_gRenderTargetManager.SetTextureCubeMap(3, 0);
                BSGraphics::gRenderer.SetTextureMode(3, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
                    BSGraphics::TEXTURE_FILTER_MODE_BILERP);
            }
            if (technique & 0x200) {
                BSGraphics_gRenderTargetManager.SetTextureRenderTarget(9, 5, false);
                BSGraphics_gRenderTargetManager.SetTextureRenderTarget(10, 7, false);
                BSGraphics::gRenderer.SetTextureMode(9, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
                    BSGraphics::TEXTURE_FILTER_MODE_TRILERP);
                BSGraphics::gRenderer.SetTextureMode(10, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
                    BSGraphics::TEXTURE_FILTER_MODE_TRILERP);
            }
        }
    }

    if (technique & 8) {
        BSGraphics_gRenderTargetManager.SetTextureRenderTarget(1, 13, false);
        BSGraphics::gRenderer.SetTextureMode(1, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
            BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    }

    bool refractionOnly = !(technique & 4) && (technique & 0x200);  // Q14: the refraction-only flag, kept for the bytes (the PDB lists no such local). In the earlier control the inline test gave 5439 bytes and 266 differing rows versus 5447 and 258.
    if ((technique & 0x90) || kind == 9 || kind == 10 || refractionOnly) {
        BSGraphics_gRenderTargetManager.SetTextureDepth(7, 1);
        BSGraphics::gRenderer.SetTextureMode(7, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
            BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }

    if ((technique & 0x200) || (technique & 8)) {
        BSGraphics_gRenderTargetManager.SetTextureRenderTarget(11, 30, false);
        BSGraphics::gRenderer.SetTextureMode(11, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
            BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    }

    if (technique & 0x40) {
        BSGraphics_gRenderTargetManager.SetTextureRenderTarget(2, ImageSpaceEffectWaterDisplacement_uiCurrDestRenderTarget, false);
        BSGraphics::gRenderer.SetTextureMode(2, BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T,
            BSGraphics::TEXTURE_FILTER_MODE_ANISO);
    }

    BSGraphics::gRenderer.SetTexture(4, QBSGraphicsTexture(pmaterial->spNormalMap01));
    BSGraphics::gRenderer.SetTextureMode(4, BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T, BSGraphics::TEXTURE_FILTER_MODE_ANISO);
    BSGraphics::gRenderer.SetTexture(5, QBSGraphicsTexture(pmaterial->spNormalMap02));
    BSGraphics::gRenderer.SetTextureMode(5, BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T, BSGraphics::TEXTURE_FILTER_MODE_ANISO);
    BSGraphics::gRenderer.SetTexture(6, QBSGraphicsTexture(pmaterial->spNormalMap03));
    BSGraphics::gRenderer.SetTextureMode(6, BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T, BSGraphics::TEXTURE_FILTER_MODE_ANISO);
}
}   // namespace ns_BSWaterShader_SetupGeometry
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
