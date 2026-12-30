#pragma once
// The members of ImageSpaceEffectDepthOfField by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ImageSpaceEffectDepthOfField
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
    char pada9[0xf];
    void *pEffectOn_m_pBase;   // 0xb8
    unsigned short pEffectOn_m_usMaxSize;   // 0xc0
    unsigned short pEffectOn_m_usSize;   // 0xc2
    unsigned short pEffectOn_m_usESize;   // 0xc4
    unsigned short pEffectOn_m_usGrowBy;   // 0xc6
    bool MaskBuffer_bForceAniso;   // 0xc8
    char padc9[0x7];
    void *MaskBuffer_pTexture;   // 0xd0
    int MaskBuffer_iRenderTarget;   // 0xd8
    int MaskBuffer_iDepthBuffer;   // 0xdc
    int MaskBuffer_iStencilBuffer;   // 0xe0
    int MaskBuffer_iFilterMode;   // 0xe4
    int MaskBuffer_iClampMode;   // 0xe8
    bool MaskBuffer_AcquiredTarget;   // 0xec
    char paded[0x7b];
    bool UseFog;   // 0x168
    char pad169[0x7];
};
}
