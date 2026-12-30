#pragma once
// The members of TESFurniture by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESFurniture
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0x5];
    short BoundData_BoundMin_x;   // 0x20
    short BoundData_BoundMin_y;   // 0x22
    short BoundData_BoundMin_z;   // 0x24
    short BoundData_BoundMax_x;   // 0x26
    short BoundData_BoundMax_y;   // 0x28
    short BoundData_BoundMax_z;   // 0x2a
    char pad2c[0xc];
    void *ObjectTemplate_ItemA_pBuffer;   // 0x38
    unsigned int ObjectTemplate_ItemA_iAllocSize;   // 0x40
    char pad44[0x4];
    unsigned int ObjectTemplate_ItemA_iSize;   // 0x48
    char pad4c[0xc];
    void *PreviewTransform_pTransform;   // 0x58
    char pad60[0x10];
    void *strFullName_StringData_pData;   // 0x70
    char pad78[0x8];
    void *cModel_pData;   // 0x80
    void *pTexturesA;   // 0x88
    void *pMaterialsA;   // 0x90
    void *pAddonsA;   // 0x98
    unsigned char uiNumTextures;   // 0xa0
    unsigned char uiNumTexturesSRGB;   // 0xa1
    unsigned char uiNumAddons;   // 0xa2
    unsigned char NumMaterials;   // 0xa3
    unsigned char cFlags;   // 0xa4
    char pada5[0x3];
    void *pSwapForm;   // 0xa8
    float fColorRemappingIndex;   // 0xb0
    char padb4[0xc];
    void *pData;   // 0xc0
    char padc8[0x18];
    void *pKeywordsA;   // 0xe0
    unsigned int uiNumKeywords;   // 0xe8
    char padec[0xc];
    void *pProperties;   // 0xf8
    char pad100[0x8];
    void *pForcedType;   // 0x108
    char pad110[0x8];
    void *pTerminal;   // 0x118
    void *spEmbeddedNavmesh_pPtr;   // 0x120
    void *pSoundLoop;   // 0x128
    void *pSoundActivate;   // 0x130
    void *pWaterForm;   // 0x138
    unsigned short uiFlags;   // 0x140
    char pad142[0x6];
    void *EntryPointDataArray_pBuffer;   // 0x148
    unsigned int EntryPointDataArray_iAllocSize;   // 0x150
    char pad154[0x4];
    unsigned int EntryPointDataArray_iSize;   // 0x158
    char pad15c[0xc];
    void *AttachParents_pArray;   // 0x168
    unsigned int AttachParents_uiSize;   // 0x170
    char pad174[0x4];
    char WBData_cType;   // 0x178
    char pad179[0x3];
    unsigned int iFurnFlags;   // 0x17c
    void *pAssociatedForm;   // 0x180
    void *MarkersArray_pBuffer;   // 0x188
    unsigned int MarkersArray_iAllocSize;   // 0x190
    char pad194[0x4];
    unsigned int MarkersArray_iSize;   // 0x198
    char pad19c[0x4];
};
}
