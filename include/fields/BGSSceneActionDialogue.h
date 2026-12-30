#pragma once
// The members of BGSSceneActionDialogue by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSSceneActionDialogue
{
    char pad00[0x8];
    unsigned int iActorID;   // 0x08
    unsigned short iStartPhase;   // 0x0c
    unsigned short iEndPhase;   // 0x0e
    unsigned int iFlags;   // 0x10
    char pad14[0xc];
    void *pTopic;   // 0x20
    float fMaxLoopTime;   // 0x28
    float fMinLoopTime;   // 0x2c
    void *iHeadTrackTargetA_pBuffer;   // 0x30
    unsigned int iHeadTrackTargetA_iAllocSize;   // 0x38
    char pad3c[0x4];
    unsigned int iHeadTrackTargetA_iSize;   // 0x40
    char pad44[0x4];
    float fCurrentLoopTimer;   // 0x48
    char pad4c[0x4];
    void *pAnimFaceArchType;   // 0x50
    void *pSubtypeKeyword;   // 0x58
    void *pOutputModel;   // 0x60
    void *pInputLayer_pPtr;   // 0x68
    unsigned int iHeadTargetValue;   // 0x70
    float fHeadTrackChangeTimer;   // 0x74
};
}
