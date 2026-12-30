// ID3D11Device: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IUnknown.h"

struct D3D11_BLEND_DESC;
struct D3D11_BUFFER_DESC;
struct D3D11_COUNTER_DESC;
struct D3D11_COUNTER_INFO;
struct D3D11_DEPTH_STENCIL_DESC;
struct D3D11_DEPTH_STENCIL_VIEW_DESC;
struct D3D11_INPUT_ELEMENT_DESC;
struct D3D11_QUERY_DESC;
struct D3D11_RASTERIZER_DESC;
struct D3D11_RENDER_TARGET_VIEW_DESC;
struct D3D11_SAMPLER_DESC;
struct D3D11_SHADER_RESOURCE_VIEW_DESC;
struct D3D11_SO_DECLARATION_ENTRY;
struct D3D11_SUBRESOURCE_DATA;
struct D3D11_TEXTURE1D_DESC;
struct D3D11_TEXTURE2D_DESC;
struct D3D11_TEXTURE3D_DESC;
struct D3D11_UNORDERED_ACCESS_VIEW_DESC;
struct ID3D11BlendState;
struct ID3D11Buffer;
struct ID3D11ClassLinkage;
struct ID3D11ComputeShader;
struct ID3D11Counter;
struct ID3D11DepthStencilState;
struct ID3D11DepthStencilView;
struct ID3D11DeviceContext;
struct ID3D11DomainShader;
struct ID3D11GeometryShader;
struct ID3D11HullShader;
struct ID3D11InputLayout;
struct ID3D11PixelShader;
struct ID3D11Predicate;
struct ID3D11Query;
struct ID3D11RasterizerState;
struct ID3D11RenderTargetView;
struct ID3D11Resource;
struct ID3D11SamplerState;
struct ID3D11ShaderResourceView;
struct ID3D11Texture1D;
struct ID3D11Texture2D;
struct ID3D11Texture3D;
struct ID3D11UnorderedAccessView;
struct ID3D11VertexShader;
struct IUnknown;
struct _GUID;

struct ID3D11Device : public IUnknown
{
public:
    virtual long CreateBuffer(const D3D11_BUFFER_DESC *, const D3D11_SUBRESOURCE_DATA *, ID3D11Buffer **);
    virtual long CreateTexture1D(const D3D11_TEXTURE1D_DESC *, const D3D11_SUBRESOURCE_DATA *, ID3D11Texture1D **);
    virtual long CreateTexture2D(const D3D11_TEXTURE2D_DESC *, const D3D11_SUBRESOURCE_DATA *, ID3D11Texture2D **);
    virtual long CreateTexture3D(const D3D11_TEXTURE3D_DESC *, const D3D11_SUBRESOURCE_DATA *, ID3D11Texture3D **);
    virtual long CreateShaderResourceView(ID3D11Resource *, const D3D11_SHADER_RESOURCE_VIEW_DESC *, ID3D11ShaderResourceView **);
    virtual long CreateUnorderedAccessView(ID3D11Resource *, const D3D11_UNORDERED_ACCESS_VIEW_DESC *, ID3D11UnorderedAccessView **);
    virtual long CreateRenderTargetView(ID3D11Resource *, const D3D11_RENDER_TARGET_VIEW_DESC *, ID3D11RenderTargetView **);
    virtual long CreateDepthStencilView(ID3D11Resource *, const D3D11_DEPTH_STENCIL_VIEW_DESC *, ID3D11DepthStencilView **);
    virtual long CreateInputLayout(const D3D11_INPUT_ELEMENT_DESC *, unsigned int, const void *, unsigned __int64, ID3D11InputLayout **);
    virtual long CreateVertexShader(const void *, unsigned __int64, ID3D11ClassLinkage *, ID3D11VertexShader **);
    virtual long CreateGeometryShader(const void *, unsigned __int64, ID3D11ClassLinkage *, ID3D11GeometryShader **);
    virtual long CreateGeometryShaderWithStreamOutput(const void *, unsigned __int64, const D3D11_SO_DECLARATION_ENTRY *, unsigned int, const unsigned int *, unsigned int, unsigned int, ID3D11ClassLinkage *, ID3D11GeometryShader **);
    virtual long CreatePixelShader(const void *, unsigned __int64, ID3D11ClassLinkage *, ID3D11PixelShader **);
    virtual long CreateHullShader(const void *, unsigned __int64, ID3D11ClassLinkage *, ID3D11HullShader **);
    virtual long CreateDomainShader(const void *, unsigned __int64, ID3D11ClassLinkage *, ID3D11DomainShader **);
    virtual long CreateComputeShader(const void *, unsigned __int64, ID3D11ClassLinkage *, ID3D11ComputeShader **);
    virtual long CreateClassLinkage(ID3D11ClassLinkage **);
    virtual long CreateBlendState(const D3D11_BLEND_DESC *, ID3D11BlendState **);
    virtual long CreateDepthStencilState(const D3D11_DEPTH_STENCIL_DESC *, ID3D11DepthStencilState **);
    virtual long CreateRasterizerState(const D3D11_RASTERIZER_DESC *, ID3D11RasterizerState **);
    virtual long CreateSamplerState(const D3D11_SAMPLER_DESC *, ID3D11SamplerState **);
    virtual long CreateQuery(const D3D11_QUERY_DESC *, ID3D11Query **);
    virtual long CreatePredicate(const D3D11_QUERY_DESC *, ID3D11Predicate **);
    virtual long CreateCounter(const D3D11_COUNTER_DESC *, ID3D11Counter **);
    virtual long CreateDeferredContext(unsigned int, ID3D11DeviceContext **);
    virtual long OpenSharedResource(void *, const _GUID &, void **);
    virtual long CheckFormatSupport(int, unsigned int *);
    virtual long CheckMultisampleQualityLevels(int, unsigned int, unsigned int *);
    virtual void CheckCounterInfo(D3D11_COUNTER_INFO *);
    virtual long CheckCounter(const D3D11_COUNTER_DESC *, int *, unsigned int *, char *, unsigned int *, char *, unsigned int *, char *, unsigned int *);
    virtual long CheckFeatureSupport(int, void *, unsigned int);
    virtual long GetPrivateData(const _GUID &, unsigned int *, void *);
    virtual long SetPrivateData(const _GUID &, unsigned int, const void *);
    virtual long SetPrivateDataInterface(const _GUID &, const IUnknown *);
    virtual int GetFeatureLevel();
    virtual unsigned int GetCreationFlags();
    virtual long GetDeviceRemovedReason();
    virtual void GetImmediateContext(ID3D11DeviceContext **);
    virtual long SetExceptionMode(unsigned int);
    virtual unsigned int GetExceptionMode();
};   // 0x8
