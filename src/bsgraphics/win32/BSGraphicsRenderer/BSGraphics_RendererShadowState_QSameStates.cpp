#include "f4_common.h"
#define D3D11_NO_HELPERS
#include <d3d11.h>
#include <xmmintrin.h>
#include "NiPoint3A.h"


bool operator==(const D3D11_VIEWPORT&, const D3D11_VIEWPORT&);

namespace BSGraphics
{
    struct ViewData
    {
        struct { float left, right, top, bottom; } viewPort;
        struct { float minDepth, maxDepth; } viewDepthRange;
        __m128 viewUp, viewRight, viewDir;
        __m128 viewMat[4], projMat[4], viewProjMat[4], viewProjUnjittered[4];
        __m128 currentViewProjUnjittered[4], previousViewProjUnjittered[4], inv1stPersonProjMat[4];
    };
    class DomainShader;
    class HullShader;
    class PixelShader;
    class VertexShader;
    enum AlphaBlendAlphaToCoverage : int;
    enum AlphaBlendMode : int;
    enum AlphaBlendWriteMode : int;
    enum DepthStencilDepthMode : int;
    enum DepthStencilExtraMode : int;
    enum DepthStencilStencilMode : int;
    enum RasterStateCullMode : int;
    enum RasterStateDepthBiasMode : int;
    enum RasterStateFillMode : int;
    enum RasterStateScissorMode : int;
    enum SetRenderTargetMode : int;
    enum TextureAddressMode : int;
    enum TextureFilterMode : int;
    struct __declspec(align(16)) RendererShadowState
    {
        bool QSameStates(const RendererShadowState& otherState);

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
        SetRenderTargetMode eSetRenderTargetMode[8];
        SetRenderTargetMode eSetDepthStencilMode;
        SetRenderTargetMode eSetCubeMapRenderTargetMode;
        int CurrentRenderTargetIndex;
        int CurrentDepthStencilTargetIndex;
        int CurrentCubeMapRenderTargetIndex;
        D3D11_VIEWPORT ViewPort;
        DepthStencilDepthMode eDepthStencilDepthMode;
        DepthStencilStencilMode eDepthStencilStencilMode;
        DepthStencilExtraMode eDepthStencilExMode;
        unsigned int uiStencilRef;
        RasterStateFillMode eRasterStateFillMode;
        RasterStateCullMode eRasterStateCullMode;
        RasterStateDepthBiasMode eRasterStateDepthBiasMode;
        RasterStateScissorMode eRasterStateScissorMode;
        AlphaBlendMode eAlphaBlendMode;
        AlphaBlendAlphaToCoverage eAlphaBlendAlphaToCoverage;
        AlphaBlendWriteMode eAlphaBlendWriteMode;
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
        D3D_PRIMITIVE_TOPOLOGY eTopology;
        NiPoint3A PosAdjust;
        NiPoint3A PreviousPosAdjust;
        ViewData CameraData;
        float ClearColor[4];
        float PreviousClearColor[4];
        unsigned char ClearStencil;
    };

}

// src: PC_PDB_2019 0x141d20590
bool BSGraphics::RendererShadowState::QSameStates(const RendererShadowState& otherState)
{
    int target;
    for (target = 0; target < 8; ++target) {
        if (iRenderTargets[target] != otherState.iRenderTargets[target] ||
            eSetRenderTargetMode[target] != otherState.eSetRenderTargetMode[target])
            break;
    }
    return target == 8 &&
           bReadOnlyDepth == otherState.bReadOnlyDepth &&
           iDepthStencil == otherState.iDepthStencil &&
           iDepthStencilSlice == otherState.iDepthStencilSlice &&
           iCubeMapRenderTarget == otherState.iCubeMapRenderTarget &&
           iCubeMapRenderTargetView == otherState.iCubeMapRenderTargetView &&
           eSetDepthStencilMode == otherState.eSetDepthStencilMode &&
           eSetCubeMapRenderTargetMode == otherState.eSetCubeMapRenderTargetMode &&
           ViewPort == otherState.ViewPort &&
           eDepthStencilDepthMode == otherState.eDepthStencilDepthMode &&
           eDepthStencilStencilMode == otherState.eDepthStencilStencilMode &&
           eDepthStencilExMode == otherState.eDepthStencilExMode &&
           uiStencilRef == otherState.uiStencilRef &&
           eRasterStateFillMode == otherState.eRasterStateFillMode &&
           eRasterStateCullMode == otherState.eRasterStateCullMode &&
           eRasterStateDepthBiasMode == otherState.eRasterStateDepthBiasMode &&
           eRasterStateScissorMode == otherState.eRasterStateScissorMode &&
           eAlphaBlendMode == otherState.eAlphaBlendMode &&
           eAlphaBlendAlphaToCoverage == otherState.eAlphaBlendAlphaToCoverage &&
           eAlphaBlendWriteMode == otherState.eAlphaBlendWriteMode &&
           bAlphaTestEnabled == otherState.bAlphaTestEnabled &&
           fAlphaTestRef == otherState.fAlphaTestRef &&
           uiVertexDesc == otherState.uiVertexDesc &&
           eTopology == otherState.eTopology &&
           pCurrentVertexShader == otherState.pCurrentVertexShader;
}
