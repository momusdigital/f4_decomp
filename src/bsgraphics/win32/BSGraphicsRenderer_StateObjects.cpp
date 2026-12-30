// Functions of bsgraphics/win32/BSGraphicsRenderer_StateObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <xmmintrin.h>
#include "shared/SettingLifetime.h"

// @f4 0x141d4fe40  bsgraphics/win32/BSGraphicsRenderer_StateObjects.cpp:32
namespace ns_BSGraphics_CreateAlphaBlendStateObjects {
// Creates the renderer's blend states: for each of seven blend modes, without and with alpha-to-coverage, one state
// per colour write mask.

typedef int BOOL;
typedef unsigned int UINT;
typedef unsigned char UINT8;

extern "C" __declspec(dllimport) void __stdcall DebugBreak();

// src: Windows SDK (d3d11.h)
enum D3D11_BLEND
{
    D3D11_BLEND_ZERO = 1,
    D3D11_BLEND_ONE = 2,
    D3D11_BLEND_SRC_ALPHA = 5,
    D3D11_BLEND_INV_SRC_ALPHA = 6,
    D3D11_BLEND_DEST_COLOR = 9,
};

// src: Windows SDK (d3d11.h)
enum D3D11_BLEND_OP
{
    D3D11_BLEND_OP_ADD = 1,
};

// The blend settings of one render target.  src: Windows SDK (d3d11.h)
struct D3D11_RENDER_TARGET_BLEND_DESC
{
    BOOL BlendEnable;             // 00
    D3D11_BLEND SrcBlend;         // 04
    D3D11_BLEND DestBlend;        // 08
    D3D11_BLEND_OP BlendOp;       // 0C
    D3D11_BLEND SrcBlendAlpha;    // 10
    D3D11_BLEND DestBlendAlpha;   // 14
    D3D11_BLEND_OP BlendOpAlpha;  // 18
    UINT8 RenderTargetWriteMask;  // 1C
};

// src: Windows SDK (d3d11.h)
struct D3D11_BLEND_DESC
{
    BOOL AlphaToCoverageEnable;                        // 00
    BOOL IndependentBlendEnable;                       // 04
    D3D11_RENDER_TARGET_BLEND_DESC RenderTarget[8];    // 08
};

struct ID3D11BlendState;

// The start of the Direct3D 11 device interface, up to CreateBlendState.  src: Windows SDK (d3d11.h)
class ID3D11Device
{
public:
    virtual long __stdcall QueryInterface(const void* riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall CreateBuffer(const void* desc, const void* initialData, void** buffer) = 0;
    virtual long __stdcall CreateTexture1D(const void* desc, const void* initialData, void** texture) = 0;
    virtual long __stdcall CreateTexture2D(const void* desc, const void* initialData, void** texture) = 0;
    virtual long __stdcall CreateTexture3D(const void* desc, const void* initialData, void** texture) = 0;
    virtual long __stdcall CreateShaderResourceView(void* resource, const void* desc, void** view) = 0;
    virtual long __stdcall CreateUnorderedAccessView(void* resource, const void* desc, void** view) = 0;
    virtual long __stdcall CreateRenderTargetView(void* resource, const void* desc, void** view) = 0;
    virtual long __stdcall CreateDepthStencilView(void* resource, const void* desc, void** view) = 0;
    virtual long __stdcall CreateInputLayout(const void* elements, UINT count, const void* bytecode, size_t length,
                                             void** layout) = 0;
    virtual long __stdcall CreateVertexShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateGeometryShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateGeometryShaderWithStreamOutput(const void* bytecode, size_t length,
                                                                const void* entries, UINT entryCount,
                                                                const UINT* strides, UINT strideCount,
                                                                UINT rasterizedStream, void* linkage,
                                                                void** shader) = 0;
    virtual long __stdcall CreatePixelShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateHullShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateDomainShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateComputeShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateClassLinkage(void** linkage) = 0;
    virtual long __stdcall CreateBlendState(const D3D11_BLEND_DESC* desc, ID3D11BlendState** state) = 0;
};

// The renderer's device data; only the device is used here.
struct RendererDevices
{
    uint8_t unk00[0x48];
    ID3D11Device* device;   // 48
};

extern RendererDevices* BSGraphics_pData;
extern ID3D11BlendState* BSGraphics_AlphaBlendStateObject[7][2][13];

// Gives the first four render targets the same colour write mask.
static inline void SetWriteMasks(D3D11_BLEND_DESC& desc, UINT8 mask)
{
    desc.RenderTarget[0].RenderTargetWriteMask = mask;
    desc.RenderTarget[1].RenderTargetWriteMask = mask;
    desc.RenderTarget[2].RenderTargetWriteMask = mask;
    desc.RenderTarget[3].RenderTargetWriteMask = mask;
}

void BSGraphics_CreateAlphaBlendStateObjects()
{
    D3D11_BLEND_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    desc.IndependentBlendEnable = false;
    desc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;

    for (UINT mode = 0; mode < 7; ++mode) {
        D3D11_RENDER_TARGET_BLEND_DESC& target = desc.RenderTarget[0];
        switch (mode) {
        case 0:
            target.BlendEnable = false;
            target.SrcBlend = D3D11_BLEND_ONE;
            target.SrcBlendAlpha = D3D11_BLEND_ONE;
            target.DestBlend = D3D11_BLEND_ZERO;
            target.DestBlendAlpha = D3D11_BLEND_ZERO;
            break;
        case 1:
            target.SrcBlend = D3D11_BLEND_SRC_ALPHA;
            target.SrcBlendAlpha = D3D11_BLEND_SRC_ALPHA;
            target.BlendEnable = true;
            target.DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
            target.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
            break;
        case 2:
            target.SrcBlend = D3D11_BLEND_SRC_ALPHA;
            target.SrcBlendAlpha = D3D11_BLEND_SRC_ALPHA;
            target.BlendEnable = true;
            target.DestBlend = D3D11_BLEND_ONE;
            target.DestBlendAlpha = D3D11_BLEND_ONE;
            break;
        case 3:
            target.BlendEnable = true;
            target.SrcBlend = D3D11_BLEND_DEST_COLOR;
            target.SrcBlendAlpha = D3D11_BLEND_ONE;
            target.DestBlend = D3D11_BLEND_ZERO;
            target.DestBlendAlpha = D3D11_BLEND_ZERO;
            break;
        case 4:
            target.SrcBlend = D3D11_BLEND_ONE;
            target.SrcBlendAlpha = D3D11_BLEND_ONE;
            target.BlendEnable = true;
            target.DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
            target.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
            break;
        case 5:
            target.SrcBlend = D3D11_BLEND_ONE;
            target.SrcBlendAlpha = D3D11_BLEND_ONE;
            target.BlendEnable = true;
            target.DestBlend = D3D11_BLEND_ONE;
            target.DestBlendAlpha = D3D11_BLEND_ONE;
            break;
        case 6:
            desc.IndependentBlendEnable = true;
            target.BlendEnable = true;
            target.SrcBlend = D3D11_BLEND_DEST_COLOR;
            target.SrcBlendAlpha = D3D11_BLEND_ONE;
            target.DestBlend = D3D11_BLEND_ZERO;
            target.DestBlendAlpha = D3D11_BLEND_ZERO;
            for (int i = 1; i < 8; ++i) {
                D3D11_RENDER_TARGET_BLEND_DESC& other = desc.RenderTarget[i];
                other.BlendEnable = true;
                other.SrcBlend = D3D11_BLEND_SRC_ALPHA;
                other.SrcBlendAlpha = D3D11_BLEND_SRC_ALPHA;
                other.DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
                other.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
                other.BlendOp = D3D11_BLEND_OP_ADD;
                other.BlendOpAlpha = D3D11_BLEND_OP_ADD;
            }
            break;
        default:
            DebugBreak();
            break;
        }

        for (UINT alphaToCoverage = 0; alphaToCoverage < 2; ++alphaToCoverage) {
            switch (alphaToCoverage) {
            case 0:
                desc.AlphaToCoverageEnable = false;
                break;
            case 1:
                desc.AlphaToCoverageEnable = true;
                break;
            default:
                DebugBreak();
                break;
            }

            for (UINT writeMask = 0; writeMask < 13; ++writeMask) {
                switch (writeMask) {
                case 0: SetWriteMasks(desc, 0); break;
                case 2: SetWriteMasks(desc, 15); break;
                case 1: SetWriteMasks(desc, 7); break;
                case 3: SetWriteMasks(desc, 3); break;
                case 4: SetWriteMasks(desc, 12); break;
                case 5: SetWriteMasks(desc, 1); break;
                case 6: SetWriteMasks(desc, 2); break;
                case 7: SetWriteMasks(desc, 4); break;
                case 8: SetWriteMasks(desc, 8); break;
                case 9:
                case 10:
                case 11:
                case 12:
                    desc.IndependentBlendEnable = true;
                    SetWriteMasks(desc, 7);
                    desc.RenderTarget[writeMask - 9].RenderTargetWriteMask = 8;
                    break;
                default:
                    DebugBreak();
                    break;
                }

                BSGraphics_pData->device->CreateBlendState(&desc, &BSGraphics_AlphaBlendStateObject[mode][alphaToCoverage][writeMask]);
                if (writeMask >= 9 && writeMask <= 12)
                    desc.IndependentBlendEnable = false;
            }
        }

        if (mode == 6)
            desc.IndependentBlendEnable = false;
    }
}
}   // namespace ns_BSGraphics_CreateAlphaBlendStateObjects

// @f4 0x141d50340  bsgraphics/win32/BSGraphicsRenderer_StateObjects.cpp:199
namespace ns_BSGraphics_CreateDepthStencilStateObjects {
// Creates the renderer's depth-stencil states: one per depth mode and stencil mode, then the fixed states of the
// special passes.

typedef int BOOL;
typedef unsigned int UINT;
typedef unsigned char UINT8;

extern "C" __declspec(dllimport) void __stdcall DebugBreak();

// src: Windows SDK (d3d11.h)
enum D3D11_DEPTH_WRITE_MASK
{
    D3D11_DEPTH_WRITE_MASK_ZERO = 0,
    D3D11_DEPTH_WRITE_MASK_ALL = 1,
};

// src: Windows SDK (d3d11.h)
enum D3D11_COMPARISON_FUNC
{
    D3D11_COMPARISON_NEVER = 1,
    D3D11_COMPARISON_LESS = 2,
    D3D11_COMPARISON_EQUAL = 3,
    D3D11_COMPARISON_LESS_EQUAL = 4,
    D3D11_COMPARISON_GREATER = 5,
    D3D11_COMPARISON_NOT_EQUAL = 6,
    D3D11_COMPARISON_GREATER_EQUAL = 7,
    D3D11_COMPARISON_ALWAYS = 8,
};

// src: Windows SDK (d3d11.h)
enum D3D11_STENCIL_OP
{
    D3D11_STENCIL_OP_KEEP = 1,
    D3D11_STENCIL_OP_ZERO = 2,
    D3D11_STENCIL_OP_REPLACE = 3,
    D3D11_STENCIL_OP_INCR_SAT = 4,
    D3D11_STENCIL_OP_DECR_SAT = 5,
    D3D11_STENCIL_OP_INVERT = 6,
    D3D11_STENCIL_OP_INCR = 7,
    D3D11_STENCIL_OP_DECR = 8,
};

// src: Windows SDK (d3d11.h)
struct D3D11_DEPTH_STENCILOP_DESC
{
    D3D11_STENCIL_OP StencilFailOp;        // 00
    D3D11_STENCIL_OP StencilDepthFailOp;   // 04
    D3D11_STENCIL_OP StencilPassOp;        // 08
    D3D11_COMPARISON_FUNC StencilFunc;     // 0C
};

// src: Windows SDK (d3d11.h)
struct D3D11_DEPTH_STENCIL_DESC
{
    BOOL DepthEnable;                       // 00
    D3D11_DEPTH_WRITE_MASK DepthWriteMask;  // 04
    D3D11_COMPARISON_FUNC DepthFunc;        // 08
    BOOL StencilEnable;                     // 0C
    UINT8 StencilReadMask;                  // 10
    UINT8 StencilWriteMask;                 // 11
    D3D11_DEPTH_STENCILOP_DESC FrontFace;   // 14
    D3D11_DEPTH_STENCILOP_DESC BackFace;    // 24
};

struct ID3D11DepthStencilState;

// The start of the Direct3D 11 device interface, up to CreateDepthStencilState.  src: Windows SDK (d3d11.h)
class ID3D11Device
{
public:
    virtual long __stdcall QueryInterface(const void* riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall CreateBuffer(const void* desc, const void* initialData, void** buffer) = 0;
    virtual long __stdcall CreateTexture1D(const void* desc, const void* initialData, void** texture) = 0;
    virtual long __stdcall CreateTexture2D(const void* desc, const void* initialData, void** texture) = 0;
    virtual long __stdcall CreateTexture3D(const void* desc, const void* initialData, void** texture) = 0;
    virtual long __stdcall CreateShaderResourceView(void* resource, const void* desc, void** view) = 0;
    virtual long __stdcall CreateUnorderedAccessView(void* resource, const void* desc, void** view) = 0;
    virtual long __stdcall CreateRenderTargetView(void* resource, const void* desc, void** view) = 0;
    virtual long __stdcall CreateDepthStencilView(void* resource, const void* desc, void** view) = 0;
    virtual long __stdcall CreateInputLayout(const void* elements, UINT count, const void* bytecode, size_t length,
                                             void** layout) = 0;
    virtual long __stdcall CreateVertexShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateGeometryShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateGeometryShaderWithStreamOutput(const void* bytecode, size_t length,
                                                                const void* entries, UINT entryCount,
                                                                const UINT* strides, UINT strideCount,
                                                                UINT rasterizedStream, void* linkage,
                                                                void** shader) = 0;
    virtual long __stdcall CreatePixelShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateHullShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateDomainShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateComputeShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateClassLinkage(void** linkage) = 0;
    virtual long __stdcall CreateBlendState(const void* desc, void** state) = 0;
    virtual long __stdcall CreateDepthStencilState(const D3D11_DEPTH_STENCIL_DESC* desc,
                                                   ID3D11DepthStencilState** state) = 0;
};

// The renderer's device data; only the device is used here.
struct RendererDevices
{
    uint8_t unk00[0x48];
    ID3D11Device* device;   // 48
};

extern RendererDevices* BSGraphics_pData;
extern ID3D11DepthStencilState* BSGraphics_DepthStencilStateObject[7][39];
extern ID3D11DepthStencilState* BSGraphics_DepthStencilExStateObject_1;
extern ID3D11DepthStencilState* BSGraphics_DepthStencilExStateObject_2;
extern ID3D11DepthStencilState* BSGraphics_DepthStencilExStateObject_3;
extern ID3D11DepthStencilState* BSGraphics_DepthStencilExStateObject_4;
extern ID3D11DepthStencilState* BSGraphics_DepthStencilExStateObject_5;
extern ID3D11DepthStencilState* BSGraphics_DepthStencilExStateObject_6;
extern ID3D11DepthStencilState* BSGraphics_DepthStencilExStateObject_7;
extern ID3D11DepthStencilState* BSGraphics_DepthStencilExStateObject_8;
extern ID3D11DepthStencilState* BSGraphics_DepthStencilExStateObject_9;
extern ID3D11DepthStencilState* BSGraphics_DepthStencilExStateObject_10;
extern ID3D11DepthStencilState* BSGraphics_DepthStencilExStateObject_11;
extern ID3D11DepthStencilState* BSGraphics_DepthStencilExStateObject_12;
extern ID3D11DepthStencilState* BSGraphics_DepthStencilExStateObject_13;
extern ID3D11DepthStencilState* BSGraphics_DepthStencilExStateObject_14;

void BSGraphics_CreateDepthStencilStateObjects()
{
    D3D11_DEPTH_STENCIL_DESC desc;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;

    for (UINT depthMode = 0; depthMode < 7; ++depthMode) {
        switch (depthMode) {
        case 0:
            desc.DepthEnable = false;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
            desc.DepthFunc = D3D11_COMPARISON_ALWAYS;
            break;
        case 1:
            desc.DepthEnable = true;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
            desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
            break;
        case 2:
            desc.DepthEnable = true;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
            desc.DepthFunc = D3D11_COMPARISON_ALWAYS;
            break;
        case 3:
            desc.DepthEnable = true;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
            desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
            break;
        case 4:
            desc.DepthEnable = true;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
            desc.DepthFunc = D3D11_COMPARISON_EQUAL;
            break;
        case 5:
            desc.DepthEnable = true;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
            desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
            break;
        case 6:
            desc.DepthEnable = true;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
            desc.DepthFunc = D3D11_COMPARISON_GREATER;
            break;
        default:
            DebugBreak();
            break;
        }

        for (UINT stencilMode = 0; stencilMode < 39; ++stencilMode) {
            desc.StencilReadMask = 0xff;
            switch (stencilMode) {
            case 0:
                desc.StencilEnable = false;
                desc.StencilWriteMask = 0;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 1:
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 2:
                desc.StencilWriteMask = 0x01;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 3:
                desc.StencilWriteMask = 0x02;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 4:
                desc.StencilWriteMask = 0x04;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 5:
                desc.StencilWriteMask = 0x08;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 6:
                desc.StencilWriteMask = 0x10;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 7:
                desc.StencilWriteMask = 0x20;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 8:
                desc.StencilWriteMask = 0x40;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 9:
                desc.StencilWriteMask = 0x80;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 10:
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 11:
                desc.StencilEnable = true;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_GREATER;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_GREATER;
                break;
            case 12:
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 13:
                desc.StencilReadMask = 0x01;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 14:
                desc.StencilReadMask = 0x02;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 15:
                desc.StencilReadMask = 0x04;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 16:
                desc.StencilReadMask = 0x08;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 17:
                desc.StencilReadMask = 0x10;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 18:
                desc.StencilReadMask = 0x20;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 19:
                desc.StencilReadMask = 0x40;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 20:
                desc.StencilReadMask = 0x80;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 21:
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 22:
                desc.StencilReadMask = 0x02;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 23:
                desc.StencilReadMask = 0x04;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 24:
                desc.StencilReadMask = 0x08;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 25:
                desc.StencilReadMask = 0x10;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 26:
                desc.StencilReadMask = 0x20;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 27:
                desc.StencilReadMask = 0x40;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 28:
                desc.StencilReadMask = 0x80;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 29:
                desc.StencilEnable = true;
                desc.StencilReadMask = 0x01;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
                break;
            case 30:
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 31:
                desc.StencilReadMask = 0x02;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 32:
                desc.StencilReadMask = 0x04;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 33:
                desc.StencilReadMask = 0x08;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 34:
                desc.StencilReadMask = 0x10;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 35:
                desc.StencilReadMask = 0x20;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 36:
                desc.StencilReadMask = 0x40;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 37:
                desc.StencilReadMask = 0x80;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 38:
                desc.StencilWriteMask = 0;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            default:
                DebugBreak();
                break;
            }

            BSGraphics_pData->device->CreateDepthStencilState(&desc, &BSGraphics_DepthStencilStateObject[depthMode][stencilMode]);
        }
    }

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x7f;
    desc.StencilWriteMask = 0x7f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_INVERT;
    BSGraphics_pData->device->CreateDepthStencilState(&desc, &BSGraphics_DepthStencilExStateObject_1);

    desc.DepthEnable = false;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x7f;
    desc.StencilWriteMask = 0x7f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    BSGraphics_pData->device->CreateDepthStencilState(&desc, &BSGraphics_DepthStencilExStateObject_2);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x70;
    desc.StencilWriteMask = 0x0f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_INVERT;
    BSGraphics_pData->device->CreateDepthStencilState(&desc, &BSGraphics_DepthStencilExStateObject_3);

    desc.DepthEnable = false;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x0f;
    desc.StencilWriteMask = 0x7f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    BSGraphics_pData->device->CreateDepthStencilState(&desc, &BSGraphics_DepthStencilExStateObject_4);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x70;
    desc.StencilWriteMask = 0x7f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    BSGraphics_pData->device->CreateDepthStencilState(&desc, &BSGraphics_DepthStencilExStateObject_5);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = false;
    desc.StencilReadMask = 0x7f;
    desc.StencilWriteMask = 0x7f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NEVER;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    BSGraphics_pData->device->CreateDepthStencilState(&desc, &BSGraphics_DepthStencilExStateObject_6);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x3f;
    desc.StencilWriteMask = 0x3f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NEVER;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    BSGraphics_pData->device->CreateDepthStencilState(&desc, &BSGraphics_DepthStencilExStateObject_7);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x3f;
    desc.StencilWriteMask = 0x40;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NEVER;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    BSGraphics_pData->device->CreateDepthStencilState(&desc, &BSGraphics_DepthStencilExStateObject_8);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x40;
    desc.StencilWriteMask = 0x7f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NEVER;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    BSGraphics_pData->device->CreateDepthStencilState(&desc, &BSGraphics_DepthStencilExStateObject_9);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x3f;
    desc.StencilWriteMask = 0x3f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NEVER;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    BSGraphics_pData->device->CreateDepthStencilState(&desc, &BSGraphics_DepthStencilExStateObject_10);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x80;
    desc.StencilWriteMask = 0x80;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_REPLACE;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    BSGraphics_pData->device->CreateDepthStencilState(&desc, &BSGraphics_DepthStencilExStateObject_12);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x80;
    desc.StencilWriteMask = 0x80;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_REPLACE;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    BSGraphics_pData->device->CreateDepthStencilState(&desc, &BSGraphics_DepthStencilExStateObject_13);

    desc.DepthEnable = false;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x80;
    desc.StencilWriteMask = 0xff;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    BSGraphics_pData->device->CreateDepthStencilState(&desc, &BSGraphics_DepthStencilExStateObject_11);

    desc.DepthEnable = false;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x7f;
    desc.StencilWriteMask = 0x7f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    BSGraphics_pData->device->CreateDepthStencilState(&desc, &BSGraphics_DepthStencilExStateObject_14);
}
}   // namespace ns_BSGraphics_CreateDepthStencilStateObjects

// @f4 0x141d50eb0  bsgraphics/win32/BSGraphicsRenderer_StateObjects.cpp:768
namespace ns_BSGraphics_CreateRasterStateObjects {
extern "C" __declspec(dllimport) void __stdcall DebugBreak();
struct RasterState;
struct RasterDesc {
  unsigned fill, cull;
  int frontCounterClockwise, depthBias;
  float depthBiasClamp, slopeScaledDepthBias;
  int depthClip, scissor, multisample, antialiasedLine;
};
struct Device;
struct DeviceMethods {
  void *other[22];
  long (*createRasterizerState)(Device *, const RasterDesc *, RasterState **);
};
struct Device {
  DeviceMethods *methods;
};
struct Renderer {
  char setup[72];
  Device *device;
};
extern Renderer *BSGraphics_pData;
extern RasterState *BSGraphics_RasterStateObject[2][3][9][2];

void BSGraphics_CreateRasterStateObjects() {
  RasterDesc desc;
  desc.depthBiasClamp = -100.0f;
  desc.multisample = 0;
  desc.depthClip = 1;
  desc.frontCounterClockwise = 1;
  desc.slopeScaledDepthBias = 0;
  desc.antialiasedLine = 0;
  for (unsigned f = 0; f < 2; ++f) {
    switch (f) {
    case 0:
      desc.fill = 3;
      break;
    case 1:
      desc.fill = 2;
      break;
    default:
      DebugBreak();
      break;
    }
    for (unsigned c = 0; c < 3; ++c) {
      switch (c) {
      case 0:
        desc.cull = 1;
        break;
      case 1:
        desc.cull = 3;
        break;
      case 2:
        desc.cull = 2;
        break;
      default:
        DebugBreak();
        break;
      }
      for (unsigned b = 0; b < 9; ++b) {
        switch (b) {
        case 0:
          desc.depthBias = 0;
          desc.slopeScaledDepthBias = 0;
          break;
        case 1:
        case 5:
          desc.depthBias = -3;
          desc.slopeScaledDepthBias = -0.4f;
          break;
        case 2:
          desc.depthBias = -6;
          desc.slopeScaledDepthBias = -0.8f;
          break;
        case 3:
        case 4:
          desc.depthBias = -9;
          desc.slopeScaledDepthBias = -1.2f;
          break;
        case 6:
          desc.depthBias = 3;
          desc.slopeScaledDepthBias = 0.4f;
          break;
        case 7:
          desc.depthBias = 6;
          desc.slopeScaledDepthBias = 0.8f;
          break;
        case 8:
          desc.depthBias = 12;
          desc.slopeScaledDepthBias = 6;
          break;
        default:
          DebugBreak();
          break;
        }
        for (unsigned s = 0; s < 2; ++s) {
          switch (s) {
          case 0:
            desc.scissor = 0;
            break;
          case 1:
            desc.scissor = 1;
            break;
          default:
            DebugBreak();
            break;
          }
          Device *device = BSGraphics_pData->device;
          device->methods->createRasterizerState(device, &desc,
                                                 &BSGraphics_RasterStateObject[f][c][b][s]);
        }
      }
    }
  }
}
}   // namespace ns_BSGraphics_CreateRasterStateObjects

// @f4 0x141d510d0  bsgraphics/win32/BSGraphicsRenderer_StateObjects.cpp:875
namespace ns_BSGraphics_CreateSamplerStateObjects {
extern "C" __declspec(dllimport) void __stdcall DebugBreak();

enum D3D11_FILTER {
    D3D11_FILTER_MIN_MAG_MIP_POINT = 0,
    D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT = 0x14,
    D3D11_FILTER_MIN_MAG_MIP_LINEAR = 0x15,
    D3D11_FILTER_ANISOTROPIC = 0x55,
    D3D11_FILTER_COMPARISON_MIN_MAG_LINEAR_MIP_POINT = 0x94
};
enum D3D11_TEXTURE_ADDRESS_MODE {
    D3D11_TEXTURE_ADDRESS_WRAP = 1, D3D11_TEXTURE_ADDRESS_MIRROR, D3D11_TEXTURE_ADDRESS_CLAMP
};
enum D3D11_COMPARISON_FUNC {
    D3D11_COMPARISON_NEVER = 1, D3D11_COMPARISON_LESS
};
struct D3D11_SAMPLER_DESC {
    D3D11_FILTER Filter;
    D3D11_TEXTURE_ADDRESS_MODE AddressU, AddressV, AddressW;
    float MipLODBias;
    unsigned MaxAnisotropy;
    D3D11_COMPARISON_FUNC ComparisonFunc;
    float BorderColor[4];
    float MinLOD, MaxLOD;
};
struct D3D11_BLEND_DESC;
struct D3D11_DEPTH_STENCIL_DESC;
struct D3D11_RASTERIZER_DESC;
struct ID3D11RasterizerState;
struct ID3D11SamplerState;
struct D3D11_BUFFER_DESC;
struct D3D11_DEPTH_STENCIL_VIEW_DESC;
struct D3D11_INPUT_ELEMENT_DESC;
struct D3D11_RENDER_TARGET_VIEW_DESC;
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
struct ID3D11DepthStencilState;
struct ID3D11DepthStencilView;
struct ID3D11DomainShader;
struct ID3D11GeometryShader;
struct ID3D11HullShader;
struct ID3D11InputLayout;
struct ID3D11PixelShader;
struct ID3D11RenderTargetView;
struct ID3D11Resource;
struct ID3D11ShaderResourceView;
struct ID3D11Texture1D;
struct ID3D11Texture2D;
struct ID3D11Texture3D;
struct ID3D11UnorderedAccessView;
struct ID3D11VertexShader;
struct _GUID;

struct ID3D11Device {
    virtual long QueryInterface(const _GUID&, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long CreateBuffer(const D3D11_BUFFER_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Buffer**) = 0;
    virtual long CreateTexture1D(const D3D11_TEXTURE1D_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Texture1D**) = 0;
    virtual long CreateTexture2D(const D3D11_TEXTURE2D_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Texture2D**) = 0;
    virtual long CreateTexture3D(const D3D11_TEXTURE3D_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Texture3D**) = 0;
    virtual long CreateShaderResourceView(ID3D11Resource*, const D3D11_SHADER_RESOURCE_VIEW_DESC*, ID3D11ShaderResourceView**) = 0;
    virtual long CreateUnorderedAccessView(ID3D11Resource*, const D3D11_UNORDERED_ACCESS_VIEW_DESC*, ID3D11UnorderedAccessView**) = 0;
    virtual long CreateRenderTargetView(ID3D11Resource*, const D3D11_RENDER_TARGET_VIEW_DESC*, ID3D11RenderTargetView**) = 0;
    virtual long CreateDepthStencilView(ID3D11Resource*, const D3D11_DEPTH_STENCIL_VIEW_DESC*, ID3D11DepthStencilView**) = 0;
    virtual long CreateInputLayout(const D3D11_INPUT_ELEMENT_DESC*, unsigned, const void*, unsigned __int64, ID3D11InputLayout**) = 0;
    virtual long CreateVertexShader(const void*, unsigned __int64, ID3D11ClassLinkage*, ID3D11VertexShader**) = 0;
    virtual long CreateGeometryShader(const void*, unsigned __int64, ID3D11ClassLinkage*, ID3D11GeometryShader**) = 0;
    virtual long CreateGeometryShaderWithStreamOutput(const void*, unsigned __int64, const D3D11_SO_DECLARATION_ENTRY*, unsigned,
                                                     const unsigned*, unsigned, unsigned, ID3D11ClassLinkage*, ID3D11GeometryShader**) = 0;
    virtual long CreatePixelShader(const void*, unsigned __int64, ID3D11ClassLinkage*, ID3D11PixelShader**) = 0;
    virtual long CreateHullShader(const void*, unsigned __int64, ID3D11ClassLinkage*, ID3D11HullShader**) = 0;
    virtual long CreateDomainShader(const void*, unsigned __int64, ID3D11ClassLinkage*, ID3D11DomainShader**) = 0;
    virtual long CreateComputeShader(const void*, unsigned __int64, ID3D11ClassLinkage*, ID3D11ComputeShader**) = 0;
    virtual long CreateClassLinkage(ID3D11ClassLinkage**) = 0;
    virtual long CreateBlendState(const D3D11_BLEND_DESC*, ID3D11BlendState**) = 0;
    virtual long CreateDepthStencilState(const D3D11_DEPTH_STENCIL_DESC*, ID3D11DepthStencilState**) = 0;
    virtual long CreateRasterizerState(const D3D11_RASTERIZER_DESC*, ID3D11RasterizerState**) = 0;
    virtual long CreateSamplerState(const D3D11_SAMPLER_DESC*, ID3D11SamplerState**) = 0;
};

extern unsigned char* BSGraphics_pData;
extern unsigned int BSGraphics_iMaxAnisotropy_uValue_str;
extern ID3D11SamplerState* BSGraphics_SamplerStateObject[4][5][16];

namespace BSGraphics
{
    void CreateSamplerStateObjects();
}

// src: PC_PDB_2019 0x141d510d0
void BSGraphics::CreateSamplerStateObjects()
{
    unsigned int maxAnisotropy = BSGraphics_iMaxAnisotropy_uValue_str;
    if (maxAnisotropy > 16)
        maxAnisotropy = 16;
    else if (maxAnisotropy < 1)
        maxAnisotropy = 1;

    D3D11_SAMPLER_DESC desc;
    desc.MipLODBias = 0.0f;
    desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
    desc.BorderColor[0] = 0.0f;
    desc.BorderColor[2] = 0.0f;
    desc.BorderColor[3] = 0.0f;
    desc.BorderColor[1] = 0.0f;
    for (unsigned int lod = 0; lod < 16; ++lod) {
        desc.MinLOD = (float)lod;
        for (unsigned int address = 0; address < 4; ++address) {
            switch (address) {
            case 0:
                desc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
                desc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
                desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
                break;
            case 1:
                desc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
                desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
                desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
                break;
            case 2:
                desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
                desc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
                desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
                break;
            case 3:
                desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
                desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
                desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
                break;
            default:
                DebugBreak();
                break;
            }
            for (unsigned int filter = 0; filter < 5; ++filter) {
                desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
                switch (filter) {
                case 0:
                    desc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
                    desc.MaxLOD = (float)lod;
                    desc.MaxAnisotropy = 1;
                    break;
                case 1:
                    desc.Filter = D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;
                    desc.MaxLOD = (float)lod;
                    desc.MaxAnisotropy = 1;
                    break;
                case 2:
                    desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
                    desc.MaxLOD = 3.402823466e+38f;
                    desc.MaxAnisotropy = 1;
                    break;
                case 3:
                    desc.Filter = D3D11_FILTER_ANISOTROPIC;
                    desc.MaxAnisotropy = maxAnisotropy;
                    desc.MaxLOD = 3.402823466e+38f;
                    break;
                case 4:
                    desc.Filter = D3D11_FILTER_COMPARISON_MIN_MAG_LINEAR_MIP_POINT;
                    desc.MaxAnisotropy = maxAnisotropy;
                    desc.MaxLOD = 3.402823466e+38f;
                    desc.ComparisonFunc = D3D11_COMPARISON_LESS;
                    break;
                default:
                    DebugBreak();
                    break;
                }
                ID3D11Device* device = *reinterpret_cast<ID3D11Device**>(BSGraphics_pData + 0x48);
                device->CreateSamplerState(&desc, &BSGraphics_SamplerStateObject[address][filter][lod]);
            }
        }
    }
}
}   // namespace ns_BSGraphics_CreateSamplerStateObjects

// @f4 0x141d512b0  bsgraphics/win32/BSGraphicsRenderer_StateObjects.cpp:959
namespace ns_BSGraphics_ReleaseStateObjects {
struct Cls {
    void** vtbl;
};

extern "C" Cls* BSGraphics_AlphaBlendStateObject;
extern "C" Cls* BSGraphics_DepthStencilStateObject;
extern "C" Cls* BSGraphics_DepthStencilExStateObject_1;
extern "C" Cls* BSGraphics_RasterStateObject;
extern "C" Cls* BSGraphics_SamplerStateObject;

extern "C" void BSGraphics_ReleaseStateObjects()
{
    Cls** p;
    uint32_t i, j, k;

    p = &BSGraphics_AlphaBlendStateObject;
    for (i = 0; i < 7; ++i) {
        for (j = 0; j < 2; ++j) {
            for (k = 0; k < 0xd; ++k) {
                Cls* obj = *p;
                void** vtbl = obj->vtbl;
                reinterpret_cast<void(*)(Cls*)>(vtbl[2])(obj);
                ++p;
            }
        }
    }

    p = &BSGraphics_DepthStencilStateObject;
    for (i = 0; i < 7; ++i) {
        for (k = 0; k < 0x27; ++k) {
            Cls* obj = *p;
            void** vtbl = obj->vtbl;
            reinterpret_cast<void(*)(Cls*)>(vtbl[2])(obj);
            ++p;
        }
    }

    p = &BSGraphics_DepthStencilExStateObject_1;
    for (k = 0; k < 0xe; ++k) {
        Cls* obj = *p;
        void** vtbl = obj->vtbl;
        reinterpret_cast<void(*)(Cls*)>(vtbl[2])(obj);
        ++p;
    }

    p = &BSGraphics_RasterStateObject;
    for (i = 0; i < 2; ++i) {
        for (j = 0; j < 3; ++j) {
            for (k = 0; k < 9; ++k) {
                for (uint32_t m = 0; m < 2; ++m) {
                    Cls* obj = *p;
                    void** vtbl = obj->vtbl;
                    reinterpret_cast<void(*)(Cls*)>(vtbl[2])(obj);
                    ++p;
                }
            }
        }
    }

    p = &BSGraphics_SamplerStateObject;
    for (i = 0; i < 4; ++i) {
        for (j = 0; j < 5; ++j) {
            for (k = 0; k < 0x10; ++k) {
                Cls* obj = *p;
                void** vtbl = obj->vtbl;
                reinterpret_cast<void(*)(Cls*)>(vtbl[2])(obj);
                ++p;
            }
        }
    }
}
}   // namespace ns_BSGraphics_ReleaseStateObjects

// @f4 0x142af7290  bsgraphics/win32/BSGraphicsRenderer_StateObjects.cpp:24
namespace ns_init_BSGraphics_iMaxAnisotropy {

// src: placeholder name init_BSGraphics_iMaxAnisotropy (dynamic initializer for 'iMaxAnisotropy', PC_PDB_2019 0x142af7290)

extern SettingT<INIPrefSettingCollection> BSGraphics_iMaxAnisotropy;
extern void atexit_BSGraphics_iMaxAnisotropy();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_BSGraphics_iMaxAnisotropy()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&BSGraphics_iMaxAnisotropy);
        }
    };
    reinterpret_cast<SettingInit &>(BSGraphics_iMaxAnisotropy).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_iMaxAnisotropy);
}
}   // namespace ns_init_BSGraphics_iMaxAnisotropy

// @f4 0x142bff960
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> BSGraphics_iMaxAnisotropy;

void atexit_BSGraphics_iMaxAnisotropy()
{
    BSGraphics_iMaxAnisotropy.~SettingT<INIPrefSettingCollection>();
}
