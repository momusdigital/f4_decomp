#pragma once
// The members of BGSBodyPartData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSBodyPartData
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0xd];
    void *cModel_pData;   // 0x28
    void *pTexturesA;   // 0x30
    void *pMaterialsA;   // 0x38
    void *pAddonsA;   // 0x40
    unsigned char uiNumTextures;   // 0x48
    unsigned char uiNumTexturesSRGB;   // 0x49
    unsigned char uiNumAddons;   // 0x4a
    unsigned char NumMaterials;   // 0x4b
    unsigned char cFlags;   // 0x4c
    char pad4d[0xdb];
    void *DefaultHitReactionData_ChainStart_pData;   // 0x128
    void *DefaultHitReactionData_ChainEnd_pData;   // 0x130
    void *DefaultHitReactionData_VariableX_pData;   // 0x138
    void *DefaultHitReactionData_VariableY_pData;   // 0x140
    void *DefaultHitReactionData_VariableZ_pData;   // 0x148
};
}
