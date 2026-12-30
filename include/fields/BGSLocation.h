#pragma once
// The members of BGSLocation by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSLocation
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0xd];
    void *strFullName_StringData_pData;   // 0x28
    char pad30[0x10];
    void *pKeywordsA;   // 0x40
    unsigned int uiNumKeywords;   // 0x48
    char pad4c[0x4];
    void *pParentLoc;   // 0x50
    void *pUnreportedCrimeFaction;   // 0x58
    void *pMusicType;   // 0x60
    void *pZone;   // 0x68
    unsigned int hWorldLocMarker_iBits;   // 0x70
    float fWorldLocRadius;   // 0x74
    float fActorFadeMult;   // 0x78
    unsigned int hHorseLocMarker_iBits;   // 0x7c
    void *SpecialRefsA_pBuffer;   // 0x80
    unsigned int SpecialRefsA_iAllocSize;   // 0x88
    char pad8c[0x4];
    unsigned int SpecialRefsA_iSize;   // 0x90
    char pad94[0x4];
    void *UniqueNPCsA_pBuffer;   // 0x98
    unsigned int UniqueNPCsA_iAllocSize;   // 0xa0
    char pada4[0x4];
    unsigned int UniqueNPCsA_iSize;   // 0xa8
    char padac[0x4];
    void *pOverrideData;   // 0xb0
    void *NewUnloadedRefsA_pBuffer;   // 0xb8
    unsigned int NewUnloadedRefsA_iAllocSize;   // 0xc0
    char padc4[0x4];
    unsigned int NewUnloadedRefsA_iSize;   // 0xc8
    char padcc[0x4];
    void *NewSpecialRefsA_pBuffer;   // 0xd0
    unsigned int NewSpecialRefsA_iAllocSize;   // 0xd8
    char paddc[0x4];
    unsigned int NewSpecialRefsA_iSize;   // 0xe0
    char pade4[0x4];
    void *spPromoteRefsTask_m_pObject;   // 0xe8
    void *PromotedRefsArray_pBuffer;   // 0xf0
    unsigned int PromotedRefsArray_iAllocSize;   // 0xf8
    char padfc[0x4];
    unsigned int PromotedRefsArray_iSize;   // 0x100
    char pad104[0x4];
    int iLoadedCount;   // 0x108
    unsigned int uiFileOffset;   // 0x10c
    void *KeywordDataA_pBuffer;   // 0x110
    unsigned int KeywordDataA_iAllocSize;   // 0x118
    char pad11c[0x4];
    unsigned int KeywordDataA_iSize;   // 0x120
    char pad124[0x4];
    unsigned int LocLoadedLock_OwningThread;   // 0x128
    unsigned int LocLoadedLock_uiLockCount;   // 0x12c
    unsigned int uiLastChecked;   // 0x130
    bool bCleared;   // 0x134
    bool bEverCleared;   // 0x135
    char pad136[0x2];
    unsigned int kLocker_uiWriterThread;   // 0x138
    unsigned int kLocker_uiLock;   // 0x13c
};
}
