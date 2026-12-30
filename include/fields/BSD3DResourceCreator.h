#pragma once
// The members of BSD3DResourceCreator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSD3DResourceCreator
{
    char pad00[0x8];
    void *CriticalSection_CriticalSection_DebugInfo;   // 0x08
    long CriticalSection_CriticalSection_LockCount;   // 0x10
    long CriticalSection_CriticalSection_RecursionCount;   // 0x14
    void *CriticalSection_CriticalSection_OwningThread;   // 0x18
    void *CriticalSection_CriticalSection_LockSemaphore;   // 0x20
    unsigned __int64 CriticalSection_CriticalSection_SpinCount;   // 0x28
    void *m_ThreadHandle;   // 0x30
    void *m_ParentHandle;   // 0x38
    unsigned int m_ThreadID;   // 0x40
    unsigned int m_ParentID;   // 0x44
    bool bThreadIsActive;   // 0x48
    char pad49[0x47];
    void *TextureCache_pAlloc;   // 0x90
    char pad98[0x48068];
    unsigned int ResourceRequestQueue_Queued_uiQueueStart;   // 0x48100
    char pad48104[0x7c];
    unsigned int ResourceRequestQueue_Queued_uiQueueFetched;   // 0x48180
    char pad48184[0x7c];
    unsigned int ResourceRequestQueue_Queued_uiQueueEnd;   // 0x48200
    char pad48204[0x7c];
    unsigned int ResourceRequestQueue_Queued_uiQueueAlloced;   // 0x48280
    char pad48284[0x1007c];
    unsigned int ResourceRequestQueue_Free_uiQueueStart;   // 0x58300
    char pad58304[0x7c];
    unsigned int ResourceRequestQueue_Free_uiQueueFetched;   // 0x58380
    char pad58384[0x7c];
    unsigned int ResourceRequestQueue_Free_uiQueueEnd;   // 0x58400
    char pad58404[0x7c];
    unsigned int ResourceRequestQueue_Free_uiQueueAlloced;   // 0x58480
    char pad58484[0x47c];
    unsigned int EscalatedResourceQueue_Queued_uiQueueStart;   // 0x58900
    char pad58904[0x7c];
    unsigned int EscalatedResourceQueue_Queued_uiQueueFetched;   // 0x58980
    char pad58984[0x7c];
    unsigned int EscalatedResourceQueue_Queued_uiQueueEnd;   // 0x58a00
    char pad58a04[0x7c];
    unsigned int EscalatedResourceQueue_Queued_uiQueueAlloced;   // 0x58a80
    char pad58a84[0x27c];
    unsigned int EscalatedResourceQueue_Free_uiQueueStart;   // 0x58d00
    char pad58d04[0x7c];
    unsigned int EscalatedResourceQueue_Free_uiQueueFetched;   // 0x58d80
    char pad58d84[0x7c];
    unsigned int EscalatedResourceQueue_Free_uiQueueEnd;   // 0x58e00
    char pad58e04[0x7c];
    unsigned int EscalatedResourceQueue_Free_uiQueueAlloced;   // 0x58e80
    char pad58e84[0x4007c];
    unsigned int DeferredTextureCopyQueue_uiQueueStart;   // 0x98f00
    char pad98f04[0x7c];
    unsigned int DeferredTextureCopyQueue_uiQueueEnd;   // 0x98f80
    char pad98f84[0xbc];
    void *BufferCache_pAlloc;   // 0x99040
    char pad99048[0x40];
    void *ImmutableConstantBufferCache_pAlloc;   // 0x99088
    char pad99090[0x40];
    void *StructuredBufferCache_pAlloc;   // 0x990d0
    char pad990d8[0x40];
    void *DeferredTextureCopyCache_pAlloc;   // 0x99118
    void *pBufferAllocator;   // 0x99120
    void *pEventFlagsA;   // 0x99128
    void *pIssueCopyHead;   // 0x99130
    void *ppIssueCopyTail;   // 0x99138
    void *pCopyBuffer;   // 0x99140
    void *RequestAvailable_hSemaphore;   // 0x99148
    void *RequestAdded_hEvent;   // 0x99150
    unsigned __int64 CurrentEventFlagIndex_Value;   // 0x99158
    unsigned int IssueCopyLock_uiLock;   // 0x99160
    unsigned int CopyBufferPos;   // 0x99164
    bool bRunThread;   // 0x99168
    bool bActive;   // 0x99169
    char pad9916a[0x16];
};
}
