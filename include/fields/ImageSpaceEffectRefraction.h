#pragma once
// The members of ImageSpaceEffectRefraction by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ImageSpaceEffectRefraction
{
    char pad00[0x8];
    bool bIsActive;   // 0x08
    bool bParamsChanged;   // 0x09
    char pad0a[0xe];
    void *pEffectList_m_pBase;   // 0x18
    unsigned short pEffectList_m_usMaxSize;   // 0x20
    unsigned short pEffectList_m_usSize;   // 0x22
    unsigned short pEffectList_m_usESize;   // 0x24
    unsigned short pEffectList_m_usGrowBy;   // 0x26
    char pad28[0x8];
    void *pEffectParamList_m_pBase;   // 0x30
    unsigned short pEffectParamList_m_usMaxSize;   // 0x38
    unsigned short pEffectParamList_m_usSize;   // 0x3a
    unsigned short pEffectParamList_m_usESize;   // 0x3c
    unsigned short pEffectParamList_m_usGrowBy;   // 0x3e
    char pad40[0x8];
    void *pTextures_m_pBase;   // 0x48
    unsigned short pTextures_m_usMaxSize;   // 0x50
    unsigned short pTextures_m_usSize;   // 0x52
    unsigned short pTextures_m_usESize;   // 0x54
    unsigned short pTextures_m_usGrowBy;   // 0x56
    char pad58[0x8];
    void *pVSTextures_m_pBase;   // 0x60
    unsigned short pVSTextures_m_usMaxSize;   // 0x68
    unsigned short pVSTextures_m_usSize;   // 0x6a
    unsigned short pVSTextures_m_usESize;   // 0x6c
    unsigned short pVSTextures_m_usGrowBy;   // 0x6e
    char pad70[0x8];
    void *pEffectInputs_m_pBase;   // 0x78
    unsigned short pEffectInputs_m_usMaxSize;   // 0x80
    unsigned short pEffectInputs_m_usSize;   // 0x82
    unsigned short pEffectInputs_m_usESize;   // 0x84
    unsigned short pEffectInputs_m_usGrowBy;   // 0x86
    char pad88[0x8];
    void *pEffectOutput_m_pBase;   // 0x90
    unsigned short pEffectOutput_m_usMaxSize;   // 0x98
    unsigned short pEffectOutput_m_usSize;   // 0x9a
    unsigned short pEffectOutput_m_usESize;   // 0x9c
    unsigned short pEffectOutput_m_usGrowBy;   // 0x9e
    bool bIsComputeShader;   // 0xa0
    char pada1[0x3];
    unsigned int iNbOutput;   // 0xa4
    bool bUseDynamicResolution;   // 0xa8
    char pada9[0x7];
    bool spRefractionNormalBuffer_bForceAniso;   // 0xb0
    char padb1[0x7];
    void *spRefractionNormalBuffer_pTexture;   // 0xb8
    int spRefractionNormalBuffer_iRenderTarget;   // 0xc0
    int spRefractionNormalBuffer_iDepthBuffer;   // 0xc4
    int spRefractionNormalBuffer_iStencilBuffer;   // 0xc8
    int spRefractionNormalBuffer_iFilterMode;   // 0xcc
    int spRefractionNormalBuffer_iClampMode;   // 0xd0
    bool spRefractionNormalBuffer_AcquiredTarget;   // 0xd4
    char padd5[0x3];
};
}
