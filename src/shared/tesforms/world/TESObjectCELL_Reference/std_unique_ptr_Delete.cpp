#include <memory>
#include <intrin.h>
#include "types/MemoryManager.h"
#include "types/NiNode.h"

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);
extern void BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(void*);


namespace {
class QueuedNodeAttaches {
    NiNode* node;
    void* context;
    struct AttachQueue {
        void* data;
    } attaches;
public:
    ~QueuedNodeAttaches() throw()
    {
        BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(&attaches);
        if (node)
            node->DecRefCount();
    }
    void operator delete(void* storage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
    }
};
}

// src: PC_PDB_2019 0x1403eae40
template void std::unique_ptr<QueuedNodeAttaches>::_Delete();

