#pragma once
// The members of MissileProjectile by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct MissileProjectile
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
    void *ImpactsA_pBuffer;   // 0x110
    unsigned int ImpactsA_iAllocSize;   // 0x118
    char pad11c[0x4];
    unsigned int ImpactsA_iSize;   // 0x120
    char pad124[0x3c];
    float kFollowOffset_m_Translate_x;   // 0x160
    float kFollowOffset_m_Translate_y;   // 0x164
    float kFollowOffset_m_Translate_z;   // 0x168
    float kFollowOffset_m_fScale;   // 0x16c
    void *spCollisionObject_m_pObject;   // 0x170
    void *spDroppedRefr_m_pObject;   // 0x178
    float MovementDirection_x;   // 0x180
    float MovementDirection_y;   // 0x184
    float MovementDirection_z;   // 0x188
    float Velocity_x;   // 0x18c
    float Velocity_y;   // 0x190
    float Velocity_z;   // 0x194
    void *spLight_m_pObject;   // 0x198
    void *spActorCause_m_pObject;   // 0x1a0
    unsigned int hShooter_iBits;   // 0x1a8
    unsigned int hDesiredTarget_iBits;   // 0x1ac
    unsigned int hSndHandle_iSoundID;   // 0x1b0
    bool hSndHandle_bAssumeSuccess;   // 0x1b4
    unsigned char hSndHandle_eState;   // 0x1b5
    char pad1b6[0x2];
    unsigned int hSndCountdown_iSoundID;   // 0x1b8
    bool hSndCountdown_bAssumeSuccess;   // 0x1bc
    unsigned char hSndCountdown_eState;   // 0x1bd
    char pad1be[0x2];
    void *pExplosion;   // 0x1c0
    void *pSpell;   // 0x1c8
    int eCastingSource;   // 0x1d0
    char pad1d4[0x4];
    void *pAVEffect;   // 0x1d8
    void *spProjectileDBFiles_m_pObject;   // 0x1e0
    void *hMuzzleFlashDBHandle_pEntry;   // 0x1e8
    void *spMuzzleFlashArt_m_pObject;   // 0x1f0
    void *pParticles;   // 0x1f8
    int eTargetLimb;   // 0x200
    char pad204[0x4];
    void *spTargetLimbObj_m_pObject;   // 0x208
    void *pClonePoolKey;   // 0x210
    float fPower;   // 0x218
    float fSpeedMult;   // 0x21c
    float fRange;   // 0x220
    float fAge;   // 0x224
    float fDamage;   // 0x228
    float fAlpha;   // 0x22c
    float fExplosionTimer;   // 0x230
    float fBlinkTimer;   // 0x234
    void *WeaponSource_pObject;   // 0x238
    void *WeaponSource_spInstanceData_pPtr;   // 0x240
    void *pAmmoSource;   // 0x248
    unsigned int EquipIndex_uiIndex;   // 0x250
    float fDistanceMoved;   // 0x254
    float fMovementDelta;   // 0x258
    float fScale;   // 0x25c
    unsigned __int64 uiFlags;   // 0x260
    bool bArtRequested;   // 0x268
    bool bAnimationsLoaded;   // 0x269
    char pad26a[0x36];
    float DismemberedLimbOffset_x;   // 0x2a0
    float DismemberedLimbOffset_y;   // 0x2a4
    float DismemberedLimbOffset_z;   // 0x2a8
    char pad2ac[0x4];
    void *spModelCollision_m_pObject;   // 0x2b0
    int eImpactResult;   // 0x2b8
    bool bWaitingToInitialize3D;   // 0x2bc
    bool bDeferProcessImpale;   // 0x2bd
    char pad2be[0x2];
};
}
