#pragma once
// The members of TESFaction by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESFaction
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0xd];
    void *strFullName_StringData_pData;   // 0x28
    char pad30[0x8];
    void *m_reactionList_m_item;   // 0x38
    void *m_reactionList_m_pkNext;   // 0x40
    unsigned char m_cGroupFormType;   // 0x48
    char pad49[0x7];
    void *pCrimeGoldMap;   // 0x50
    unsigned int data_iFlags;   // 0x58
    char pad5c[0x4];
    void *CrimeData_pFactionJailMarker;   // 0x60
    void *CrimeData_pFactionWaitMarker;   // 0x68
    void *CrimeData_pFactionStolenContainer;   // 0x70
    void *CrimeData_pFactionPlayerInventoryContainer;   // 0x78
    void *CrimeData_pCrimeGroup;   // 0x80
    void *CrimeData_pJailOutfit;   // 0x88
    bool CrimeData_Crimevalues_bArrest;   // 0x90
    bool CrimeData_Crimevalues_bAttackOnSight;   // 0x91
    unsigned short CrimeData_Crimevalues_iMurderCrimeGold;   // 0x92
    unsigned short CrimeData_Crimevalues_iAssaultCrimeGold;   // 0x94
    unsigned short CrimeData_Crimevalues_iTrespassCrimeGold;   // 0x96
    unsigned short CrimeData_Crimevalues_iPickpocketCrimeGold;   // 0x98
    char pad9a[0x2];
    float CrimeData_Crimevalues_fStealCrimeGoldMult;   // 0x9c
    unsigned short CrimeData_Crimevalues_iEscapeCrimeGold;   // 0xa0
    unsigned short CrimeData_Crimevalues_iUnused;   // 0xa2
    char pada4[0x4];
    unsigned short VendorData_VendorValues_iStartHour;   // 0xa8
    unsigned short VendorData_VendorValues_iEndHour;   // 0xaa
    unsigned int VendorData_VendorValues_iLocationRadius;   // 0xac
    bool VendorData_VendorValues_bBuysStolen;   // 0xb0
    bool VendorData_VendorValues_bNotBuySell;   // 0xb1
    bool VendorData_VendorValues_bBuysNonStolen;   // 0xb2
    char padb3[0x5];
    void *VendorData_pVendorLocation;   // 0xb8
    void *VendorData_pVendorConditions;   // 0xc0
    void *VendorData_pVendorSellBuyList;   // 0xc8
    void *VendorData_pMerchantContainer;   // 0xd0
    unsigned int VendorData_uiLastDayReset;   // 0xd8
    char paddc[0x4];
    void *m_rankDataList_m_item;   // 0xe0
    void *m_rankDataList_m_pkNext;   // 0xe8
    int iMajorCrime;   // 0xf0
    int iMinorCrime;   // 0xf4
    float fResistArrestTimeStamp_fTimeStamp;   // 0xf8
    float fPCEnemyFlagTimeStamp;   // 0xfc
};
}
