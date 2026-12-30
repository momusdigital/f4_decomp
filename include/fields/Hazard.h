#pragma once
// The members of Hazard by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct Hazard
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0xd];
    unsigned int m_uiRefCount;   // 0x28
    char pad2c[0x34];
    unsigned int mLock_OwningThread;   // 0x60
    unsigned int mLock_uiLockCount;   // 0x64
    void *pSinksA_pBuffer;   // 0x68
    unsigned int pSinksA_iAllocSize;   // 0x70
    char pad74[0x4];
    unsigned int pSinksA_iSize;   // 0x78
    char pad7c[0x4];
    void *pPendingRegistersA_pBuffer;   // 0x80
    unsigned int pPendingRegistersA_iAllocSize;   // 0x88
    char pad8c[0x4];
    unsigned int pPendingRegistersA_iSize;   // 0x90
    char pad94[0x4];
    void *pPendingUnregistersA_pBuffer;   // 0x98
    unsigned int pPendingUnregistersA_iAllocSize;   // 0xa0
    char pada4[0x4];
    unsigned int pPendingUnregistersA_iSize;   // 0xa8
    char padac[0x4];
    unsigned char cNotifying;   // 0xb0
    char padb1[0x7];
    void *pParentCell;   // 0xb8
    float data_Angle_x;   // 0xc0
    float data_Angle_y;   // 0xc4
    float data_Angle_z;   // 0xc8
    char padcc[0x4];
    float data_Location_x;   // 0xd0
    float data_Location_y;   // 0xd4
    float data_Location_z;   // 0xd8
    char paddc[0x4];
    void *data_pObjectReference;   // 0xe0
    char pade8[0x8];
    void *pLoadedData;   // 0xf0
    void *pInventoryList;   // 0xf8
    void *spExtraList_pPtr;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
    char pad10c[0x4];
    void *hHazardDBHandle_pEntry;   // 0x110
    unsigned int hOwnerActor_iBits;   // 0x118
    float fAge;   // 0x11c
    float fLifetime;   // 0x120
    float fTargetTimer;   // 0x124
    float fRadius;   // 0x128
    float fMagnitude;   // 0x12c
    void *pHazard;   // 0x130
    void *spLight_m_pObject;   // 0x138
    unsigned int hSound_iSoundID;   // 0x140
    bool hSound_bAssumeSuccess;   // 0x144
    unsigned char hSound_eState;   // 0x145
    char pad146[0x2];
    unsigned int uiFlags;   // 0x148
    char pad14c[0x4];
};
}
