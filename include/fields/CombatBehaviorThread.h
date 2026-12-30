#pragma once
// The members of CombatBehaviorThread by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatBehaviorThread
{
    void *Stack_pBuffer;   // 0x00
    unsigned int Stack_uiBufferSize;   // 0x08
    unsigned int Stack_uiSize;   // 0x0c
    char pad10[0x108];
    unsigned int StackFrameArray_iSize;   // 0x118
    char pad11c[0x4];
    unsigned int uiStackPosition;   // 0x120
    char pad124[0x4];
    void *ContextPtr_pThread;   // 0x128
    unsigned int ContextPtr_uiStackIndex;   // 0x130
    char pad134[0x4];
    void *pCurrentNode;   // 0x138
    void *pPreviousNode;   // 0x140
    int eStatus;   // 0x148
    int eState;   // 0x14c
    int Flags_Flags;   // 0x150
    unsigned int uiThreadID;   // 0x154
    void *pController;   // 0x158
    void *pParentThread;   // 0x160
    char pad168[0x28];
    unsigned int ChildThreadArray_iSize;   // 0x190
    char pad194[0x4];
};
}
