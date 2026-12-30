#pragma once
// The members of BGSProcedureDialogueActivateExecState by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSProcedureDialogueActivateExecState
{
    char pad00[0x8];
    void *pWaitLocation;   // 0x08
    void *pTargetTriggerLocation;   // 0x10
    void *spPathRequest_pPtr;   // 0x18
    unsigned int hActorToSpeakTo_iBits;   // 0x20
    float fEventWaitTimer;   // 0x24
    int TopicSelection_eMode;   // 0x28
    unsigned int TopicSelection_uiSpecificTopicID;   // 0x2c
    void *pDialogueExecState;   // 0x30
    bool bHeadTrackTarget;   // 0x38
    bool bSceneRequested;   // 0x39
    bool bScenePlaying;   // 0x3a
    char pad3b[0x5];
};
}
