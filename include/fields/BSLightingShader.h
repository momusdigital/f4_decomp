#pragma once
// The members of BSLightingShader by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSLightingShader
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
    unsigned int uiCurrentDecl;   // 0x118
    unsigned int uiCurrentTechniqueID;   // 0x11c
    char pad120[0xc];
    unsigned int PixelShaderPackageMap_uiSize;   // 0x12c
    unsigned int PixelShaderPackageMap_uiFree;   // 0x130
    unsigned int PixelShaderPackageMap_uiLastFree;   // 0x134
    void *PixelShaderPackageMap_pTerminator;   // 0x138
    char pad140[0x8];
    void *PixelShaderPackageMap_pTable;   // 0x148
    unsigned int uiFrameID;   // 0x150
    char pad154[0x4];
};
}
