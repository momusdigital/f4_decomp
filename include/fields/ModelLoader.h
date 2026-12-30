#pragma once
// The members of ModelLoader by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ModelLoader
{
    char pad00[0x14];
    unsigned int QueuedReferences_uiSize;   // 0x14
    unsigned int QueuedReferences_uiFree;   // 0x18
    unsigned int QueuedReferences_uiLastFree;   // 0x1c
    void *QueuedReferences_pTerminator;   // 0x20
    char pad28[0x8];
    void *QueuedReferences_pTable;   // 0x30
    char pad38[0xc];
    unsigned int DelayedQueue_uiSize;   // 0x44
    unsigned int DelayedQueue_uiFree;   // 0x48
    unsigned int DelayedQueue_uiLastFree;   // 0x4c
    void *DelayedQueue_pTerminator;   // 0x50
    char pad58[0x8];
    void *DelayedQueue_pTable;   // 0x60
    unsigned int LockReferences_uiWriterThread;   // 0x68
    unsigned int LockReferences_uiLock;   // 0x6c
    char pad70[0x1010];
    unsigned int AttachDistant3DTaskQueue_AddQueue_uiQueueStart;   // 0x1080
    char pad1084[0x7c];
    unsigned int AttachDistant3DTaskQueue_AddQueue_uiQueueFetched;   // 0x1100
    char pad1104[0x7c];
    unsigned int AttachDistant3DTaskQueue_AddQueue_uiQueueEnd;   // 0x1180
    char pad1184[0x7c];
    unsigned int AttachDistant3DTaskQueue_AddQueue_uiQueueAlloced;   // 0x1200
    char pad1204[0xb4];
    void *AttachDistant3DTaskQueue_pMemoryRoot;   // 0x12b8
    void *AttachDistant3DTaskQueue_TaskA;   // 0x12c0
    void *AttachDistant3DTaskQueue_LinkA;   // 0x12c8
    unsigned int AttachDistant3DTaskQueue_Lock_uiLock;   // 0x12d0
    unsigned int AttachDistant3DTaskQueue_uiTableSize;   // 0x12d4
    unsigned int AttachDistant3DTaskQueue_uiTableAlloc;   // 0x12d8
    unsigned int AttachDistant3DTaskQueue_uiCount;   // 0x12dc
    char pad12e0[0x20];
    void *pBackgroundProcessThread;   // 0x1300
    bool bHasDelayedFree;   // 0x1308
    char pad1309[0x77];
};
}
