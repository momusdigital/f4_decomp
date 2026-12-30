#pragma once
// The members of BSImagespaceShaderRadialBlurMedium by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSImagespaceShaderRadialBlurMedium
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0xc];
    int iShaderType;   // 0x18
    char pad1c[0x10];
    unsigned int VertexShaderMap_uiSize;   // 0x2c
    unsigned int VertexShaderMap_uiFree;   // 0x30
    unsigned int VertexShaderMap_uiLastFree;   // 0x34
    void *VertexShaderMap_pTerminator;   // 0x38
    char pad40[0x8];
    void *VertexShaderMap_pTable;   // 0x48
    char pad50[0xc];
    unsigned int HullShaderMap_uiSize;   // 0x5c
    unsigned int HullShaderMap_uiFree;   // 0x60
    unsigned int HullShaderMap_uiLastFree;   // 0x64
    void *HullShaderMap_pTerminator;   // 0x68
    char pad70[0x8];
    void *HullShaderMap_pTable;   // 0x78
    char pad80[0xc];
    unsigned int DomainShaderMap_uiSize;   // 0x8c
    unsigned int DomainShaderMap_uiFree;   // 0x90
    unsigned int DomainShaderMap_uiLastFree;   // 0x94
    void *DomainShaderMap_pTerminator;   // 0x98
    char pada0[0x8];
    void *DomainShaderMap_pTable;   // 0xa8
    char padb0[0xc];
    unsigned int PixelShaderMap_uiSize;   // 0xbc
    unsigned int PixelShaderMap_uiFree;   // 0xc0
    unsigned int PixelShaderMap_uiLastFree;   // 0xc4
    void *PixelShaderMap_pTerminator;   // 0xc8
    char padd0[0x8];
    void *PixelShaderMap_pTable;   // 0xd8
    char pade0[0xc];
    unsigned int ComputeShaderMap_uiSize;   // 0xec
    unsigned int ComputeShaderMap_uiFree;   // 0xf0
    unsigned int ComputeShaderMap_uiLastFree;   // 0xf4
    void *ComputeShaderMap_pTerminator;   // 0xf8
    char pad100[0x8];
    void *ComputeShaderMap_pTable;   // 0x108
    void *pFXPFilename;   // 0x110
    char pad118[0x8];
    bool bIsActive;   // 0x120
    bool bParamsChanged;   // 0x121
    char pad122[0xe];
    void *pEffectList_m_pBase;   // 0x130
    unsigned short pEffectList_m_usMaxSize;   // 0x138
    unsigned short pEffectList_m_usSize;   // 0x13a
    unsigned short pEffectList_m_usESize;   // 0x13c
    unsigned short pEffectList_m_usGrowBy;   // 0x13e
    char pad140[0x8];
    void *pEffectParamList_m_pBase;   // 0x148
    unsigned short pEffectParamList_m_usMaxSize;   // 0x150
    unsigned short pEffectParamList_m_usSize;   // 0x152
    unsigned short pEffectParamList_m_usESize;   // 0x154
    unsigned short pEffectParamList_m_usGrowBy;   // 0x156
    char pad158[0x8];
    void *pTextures_m_pBase;   // 0x160
    unsigned short pTextures_m_usMaxSize;   // 0x168
    unsigned short pTextures_m_usSize;   // 0x16a
    unsigned short pTextures_m_usESize;   // 0x16c
    unsigned short pTextures_m_usGrowBy;   // 0x16e
    char pad170[0x8];
    void *pVSTextures_m_pBase;   // 0x178
    unsigned short pVSTextures_m_usMaxSize;   // 0x180
    unsigned short pVSTextures_m_usSize;   // 0x182
    unsigned short pVSTextures_m_usESize;   // 0x184
    unsigned short pVSTextures_m_usGrowBy;   // 0x186
    char pad188[0x8];
    void *pEffectInputs_m_pBase;   // 0x190
    unsigned short pEffectInputs_m_usMaxSize;   // 0x198
    unsigned short pEffectInputs_m_usSize;   // 0x19a
    unsigned short pEffectInputs_m_usESize;   // 0x19c
    unsigned short pEffectInputs_m_usGrowBy;   // 0x19e
    char pad1a0[0x8];
    void *pEffectOutput_m_pBase;   // 0x1a8
    unsigned short pEffectOutput_m_usMaxSize;   // 0x1b0
    unsigned short pEffectOutput_m_usSize;   // 0x1b2
    unsigned short pEffectOutput_m_usESize;   // 0x1b4
    unsigned short pEffectOutput_m_usGrowBy;   // 0x1b6
    bool bIsComputeShader;   // 0x1b8
    char pad1b9[0x3];
    unsigned int iNbOutput;   // 0x1bc
    bool bUseDynamicResolution;   // 0x1c0
    char pad1c1[0x7];
    void *pTechniqueName;   // 0x1c8
    void *pFXFilename;   // 0x1d0
    unsigned int uiVersion;   // 0x1d8
    unsigned char ucMinTempRegisters;   // 0x1dc
    char pad1dd[0x3];
    void *VertexConstantNamesA_pBuffer;   // 0x1e0
    unsigned int VertexConstantNamesA_iAllocSize;   // 0x1e8
    char pad1ec[0x4];
    unsigned int VertexConstantNamesA_iSize;   // 0x1f0
    char pad1f4[0x4];
    void *PixelConstantNamesA_pBuffer;   // 0x1f8
    unsigned int PixelConstantNamesA_iAllocSize;   // 0x200
    char pad204[0x4];
    unsigned int PixelConstantNamesA_iSize;   // 0x208
    char pad20c[0x4];
    void *TextureNamesA_pBuffer;   // 0x210
    unsigned int TextureNamesA_iAllocSize;   // 0x218
    char pad21c[0x4];
    unsigned int TextureNamesA_iSize;   // 0x220
    char pad224[0x4];
    void *VSTextureNamesA_pBuffer;   // 0x228
    unsigned int VSTextureNamesA_iAllocSize;   // 0x230
    char pad234[0x4];
    unsigned int VSTextureNamesA_iSize;   // 0x238
    char pad23c[0x4];
};
}
