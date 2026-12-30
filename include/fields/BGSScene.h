#pragma once
// The members of BGSScene by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSScene
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0xd];
    unsigned int m_uFlags_Flags;   // 0x28
    char pad2c[0x4];
    void *PhasesA_pBuffer;   // 0x30
    unsigned int PhasesA_iAllocSize;   // 0x38
    char pad3c[0x4];
    unsigned int PhasesA_iSize;   // 0x40
    char pad44[0x4];
    void *ActorsA_pBuffer;   // 0x48
    unsigned int ActorsA_iAllocSize;   // 0x50
    char pad54[0x4];
    unsigned int ActorsA_iSize;   // 0x58
    char pad5c[0x4];
    void *ActorFlagsA_pBuffer;   // 0x60
    unsigned int ActorFlagsA_iAllocSize;   // 0x68
    char pad6c[0x4];
    unsigned int ActorFlagsA_iSize;   // 0x70
    char pad74[0x4];
    void *ActorProgressionFlagsA_pBuffer;   // 0x78
    unsigned int ActorProgressionFlagsA_iAllocSize;   // 0x80
    char pad84[0x4];
    unsigned int ActorProgressionFlagsA_iSize;   // 0x88
    char pad8c[0x4];
    void *ActionsA_pBuffer;   // 0x90
    unsigned int ActionsA_iAllocSize;   // 0x98
    char pad9c[0x4];
    unsigned int ActionsA_iSize;   // 0xa0
    char pada4[0x4];
    void *pParentQuest;   // 0xa8
    void *pTemplateScene;   // 0xb0
    unsigned int uiFlags;   // 0xb8
    char padbc[0x4];
    void *RepeatConditions_pHead;   // 0xc0
    unsigned int iSpeakerID;   // 0xc8
    unsigned int iCurrentActivePhase;   // 0xcc
    unsigned int iStartPhase;   // 0xd0
    float fRandomSceneTimer;   // 0xd4
    float fMaxREFDistanceCenter;   // 0xd8
    unsigned int hTargetRef_iBits;   // 0xdc
    bool bShouldNotRotateToTrack;   // 0xe0
    char pade1[0x7];
};
}
