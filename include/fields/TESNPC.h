#pragma once
// The members of TESNPC by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESNPC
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
    int actorData_iActorBaseFlags;   // 0x70
    short actorData_sXPValueOffset;   // 0x74
    unsigned short actorData_sLevel;   // 0x76
    unsigned short actorData_usCalcLevelMin;   // 0x78
    unsigned short actorData_usCalcLevelMax;   // 0x7a
    unsigned short actorData_usBaseDisposition;   // 0x7c
    unsigned short actorData_sTemplateUseFlags;   // 0x7e
    short actorData_sBleedoutOverride;   // 0x80
    char pad82[0x2];
    int iChangeFlags;   // 0x84
    void *pDeathItem;   // 0x88
    void *pVoiceType;   // 0x90
    void *pBaseTemplateForm;   // 0x98
    void *ppTemplateFormA;   // 0xa0
    void *pLegendChance;   // 0xa8
    void *pLegendTemplate;   // 0xb0
    void *FactionsA_pBuffer;   // 0xb8
    unsigned int FactionsA_iAllocSize;   // 0xc0
    char padc4[0x4];
    unsigned int FactionsA_iSize;   // 0xc8
    char padcc[0xc];
    void *pContainerObjectsA;   // 0xd8
    unsigned int uiNumContainerObjects;   // 0xe0
    char pade4[0xc];
    void *pSpellData;   // 0xf0
    char padf8[0x18];
    void *AIPackList_listPackages_m_item;   // 0x110
    void *AIPackList_listPackages_m_pkNext;   // 0x118
    char pad120[0x8];
    void *strFullName_StringData_pData;   // 0x128
    char pad130[0x10];
    void *pData;   // 0x140
    char pad148[0x8];
    void *pFormSkin;   // 0x150
    char pad158[0x10];
    void *pKeywordsA;   // 0x168
    unsigned int uiNumKeywords;   // 0x170
    char pad174[0xc];
    void *spAttackDataMap_m_pObject;   // 0x180
    char pad188[0x8];
    void *pPerksA;   // 0x190
    unsigned int uiPerkCount;   // 0x198
    char pad19c[0xc];
    void *pProperties;   // 0x1a8
    char pad1b0[0x8];
    void *pFormRace;   // 0x1b8
    char pad1c0[0x8];
    void *pSpectatorOverRidePackList;   // 0x1c8
    void *pObserveCorpseOverRidePackList;   // 0x1d0
    void *pGuardWarnOverRidePackList;   // 0x1d8
    void *pEnterCombatOverRidePackList;   // 0x1e0
    void *pFollowerCommandPackList;   // 0x1e8
    void *pElevatorOverRidePackList;   // 0x1f0
    char pad1f8[0x8];
    void *pForcedType;   // 0x200
    char pad208[0x8];
    void *pTerminal;   // 0x210
    char pad218[0x10];
    void *AttachParents_pArray;   // 0x228
    unsigned int AttachParents_uiSize;   // 0x230
    char pad234[0x4];
    short data_sAutoCalcHealth;   // 0x238
    short data_sAutoCalcActionPoints;   // 0x23a
    unsigned short data_usFarDistance;   // 0x23c
    unsigned char data_cGearedUpWeapons;   // 0x23e
    char pad23f[0x1];
    void *pCl;   // 0x240
    void *pHeadRelatedData;   // 0x248
    void *pGiftFilter;   // 0x250
    void *pCombatStyle;   // 0x258
    unsigned int iFileOffset;   // 0x260
    char pad264[0x4];
    void *pOriginalRace;   // 0x268
    void *pFaceNPC;   // 0x270
    float MorphWeight_x;   // 0x278
    float MorphWeight_y;   // 0x27c
    float MorphWeight_z;   // 0x280
    float fHeight;   // 0x284
    float fHeightMax;   // 0x288
    char pad28c[0x4];
    void *pCreatureSounds;   // 0x290
    void *ShortName_StringData_pData;   // 0x298
    void *pFarSkin;   // 0x2a0
    void *pPowerArmorFurn;   // 0x2a8
    void *pDefOutfit;   // 0x2b0
    void *pSleepOutfit;   // 0x2b8
    void *pDefaultPackList;   // 0x2c0
    void *pCrimeFaction;   // 0x2c8
    void *pHeadPartsA;   // 0x2d0
    void *pMorphRegionSliderValuesA;   // 0x2d8
    void *pFacialBoneRegionSliderValues;   // 0x2e0
    unsigned char uiNumHeadParts;   // 0x2e8
    unsigned char ucSoundLevel;   // 0x2e9
    unsigned char uiBodyTintColorR;   // 0x2ea
    unsigned char uiBodyTintColorG;   // 0x2eb
    unsigned char uiBodyTintColorB;   // 0x2ec
    unsigned char uiBodyTintColorA;   // 0x2ed
    char pad2ee[0x2];
    void *pRelationshipA;   // 0x2f0
    void *pMorphSliderValues;   // 0x2f8
    void *pTintingData;   // 0x300
};
}
