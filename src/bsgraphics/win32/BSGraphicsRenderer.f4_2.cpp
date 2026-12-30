// Functions of bsgraphics/win32/BSGraphicsRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141d09960  bsgraphics/win32/BSGraphicsRenderer.cpp:8945
// src: PC_PDB_2019 0x141d09960 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class ID3D11Buffer;
class ID3D11DeviceContext;
class ID3D11InputLayout;

extern char BSTScatterTableKernel_deadbeef_ID3D11InputLayout[];

namespace BSGraphics {
class RendererShadowState
{
public:
    RendererShadowState();
    ~RendererShadowState();

    uint8_t data[0x910];
};
}


struct BSTHashMap_unsigned___int64_ID3D11InputLayout_BS_851f
{
    BSTHashMap_unsigned___int64_ID3D11InputLayout_BS_851f(void* aunk18) : unk0C(0), unk10(0), unk14(0), unk18(aunk18), unk28(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    void* unk18;   // 18
    uint8_t pad20[0x8];
    uint64_t unk28;   // 28
};

namespace BSGraphics {
class Context
{
public:
    Context();

    ID3D11DeviceContext* pDeferredContext;   // 00
    uint8_t ShaderConstantBuffer[0x10e8];   // 08 ID3D11Buffer*[4328B]
    uint8_t VertexShaderConstantBufferTechnique[0xa0];   // 10F0 ID3D11Buffer*[160B]
    uint8_t VertexShaderConstantBufferMaterial[0x50];   // 1190 ID3D11Buffer*[80B]
    uint8_t VertexShaderConstantBufferGeometry[0xe0];   // 11E0 ID3D11Buffer*[224B]
    uint8_t HullShaderConstantBufferTechnique[0xa0];   // 12C0 ID3D11Buffer*[160B]
    uint8_t HullShaderConstantBufferMaterial[0x50];   // 1360 ID3D11Buffer*[80B]
    uint8_t HullShaderConstantBufferGeometry[0xa0];   // 13B0 ID3D11Buffer*[160B]
    uint8_t DomainShaderConstantBufferTechnique[0xa0];   // 1450 ID3D11Buffer*[160B]
    uint8_t DomainShaderConstantBufferMaterial[0x50];   // 14F0 ID3D11Buffer*[80B]
    uint8_t DomainShaderConstantBufferGeometry[0xa0];   // 1540 ID3D11Buffer*[160B]
    uint8_t PixelShaderConstantBufferTechnique[0x120];   // 15E0 ID3D11Buffer*[288B]
    uint8_t PixelShaderConstantBufferMaterial[0xa0];   // 1700 ID3D11Buffer*[160B]
    uint8_t PixelShaderConstantBufferGeometry[0x140];   // 17A0 ID3D11Buffer*[320B]
    uint8_t ComputeShaderConstantBufferTechnique[0xa0];   // 18E0 ID3D11Buffer*[160B]
    uint8_t ComputeShaderConstantBufferMaterial[0xa0];   // 1980 ID3D11Buffer*[160B]
    uint8_t ComputeShaderConstantBufferGeometry[0x110];   // 1A20 ID3D11Buffer*[272B]
    ID3D11Buffer* AlphaTestConstantBuffer;   // 1B30
    ID3D11Buffer* PerFrameConstantBuffer;   // 1B38
    ID3D11Buffer* ComputeConstantBuffer;   // 1B40
    ID3D11Buffer* InstanceTransformConstantBuffer;   // 1B48
    uint8_t MiscConstantGroup[0x20];   // 1B50 BSGraphics::ConstantGroup
    BSGraphics::RendererShadowState ShadowState;   // 1B70
    BSGraphics::RendererShadowState LastDrawCallShadowState;   // 2480
    uint8_t pDynamicVertexBuffer[0x40];   // 2D90 ID3D11Buffer*[64B]
    uint8_t pDynamicVertexBufferAvailQuery[0x40];   // 2DD0 ID3D11Query*[64B]
    uint8_t bDynamicVertexBufferAvail[0x20];   // 2E10 int[32B]
    unsigned int uiCurrentDynamicVertexBuffer;   // 2E30
    unsigned int uiCurrentDynamicVertexBufferOffset;   // 2E34
    ID3D11Buffer* pSharedParticleIndexBuffer;   // 2E38
    ID3D11Buffer* pSharedParticleStaticBuffer;   // 2E40
    uint8_t VertexConstantBuffersA[0x48];   // 2E48 BSGraphics::ConstantGroup[72B]
    uint8_t PixelConstantBuffersA[0x48];   // 2E90 BSGraphics::ConstantGroup[72B]
    uint8_t DomainConstantBuffersA[0x48];   // 2ED8 BSGraphics::ConstantGroup[72B]
    uint8_t HullConstantBuffersA[0x48];   // 2F20 BSGraphics::ConstantGroup[72B]
    uint8_t ComputeConstantBuffersA[0x48];   // 2F68 BSGraphics::ConstantGroup[72B]
    BSTHashMap_unsigned___int64_ID3D11InputLayout_BS_851f InputLayoutMap;   // 2FB0 BSTHashMap<unsigned __int64,ID3D11InputLayout *,BSTDefaultScatterTable>
    ID3D11InputLayout* pParticleShaderInputLayout;   // 2FE0
};
}


BSGraphics::Context::Context()
    : pDeferredContext(0), ShadowState(), LastDrawCallShadowState(), uiCurrentDynamicVertexBuffer(0), uiCurrentDynamicVertexBufferOffset(0), InputLayoutMap(BSTScatterTableKernel_deadbeef_ID3D11InputLayout), pParticleShaderInputLayout(0)
{
}
