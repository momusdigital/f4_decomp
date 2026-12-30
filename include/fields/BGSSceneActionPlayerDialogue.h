#pragma once
// The members of BGSSceneActionPlayerDialogue by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSSceneActionPlayerDialogue
{
    char pad00[0x8];
    unsigned int iActorID;   // 0x08
    unsigned short iStartPhase;   // 0x0c
    unsigned short iEndPhase;   // 0x0e
    unsigned int iFlags;   // 0x10
    char pad14[0x4c];
    void *pOutputModel;   // 0x60
    void *iHeadTrackTargetA_pBuffer;   // 0x68
    unsigned int iHeadTrackTargetA_iAllocSize;   // 0x70
    char pad74[0x4];
    unsigned int iHeadTrackTargetA_iSize;   // 0x78
    char pad7c[0x4];
    unsigned int iHeadTargetValue;   // 0x80
    float fHeadTrackChangeTimer;   // 0x84
    void *pCurrentTopic;   // 0x88
    unsigned int iDialogueTarget;   // 0x90
    char pad94[0x44];
    void *pTopic;   // 0xd8
    int ePlayerInput;   // 0xe0
    char pade4[0x4];
};
}
