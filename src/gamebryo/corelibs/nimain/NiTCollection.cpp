// Functions of gamebryo/corelibs/nimain/NiTCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <winsock2.h>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <intrin.h>
#include "types/ScrapHeap.h"

// @f4 0x142971b60  gamebryo/corelibs/nimain/NiTCollection.cpp:18
namespace ns_NiBSScrapAdapter_AllocateFromBSScrap {
// Allocates a block of the given size (8-byte aligned) from the current thread's heap, after making sure the memory
// manager is initialised; returns null when there is no heap.


struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	ScrapHeap* MemoryManager_GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void* NiBSScrapAdapter_AllocateFromBSScrap(uint32_t auiSize)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	ScrapHeap* heap = MemoryManager_Instance_cbuffer.MemoryManager_GetThreadScrapHeap();
	if (heap)
		return heap->Allocate(auiSize, 8);
	return 0;
}
}   // namespace ns_NiBSScrapAdapter_AllocateFromBSScrap

// @f4 0x142971bc0  gamebryo/corelibs/nimain/NiTCollection.cpp:28
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ScrapHeap_Deallocate(void*, void*);

void NiBSScrapAdapter_DeallocateFromScrap(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    if (object != 0) {
        if (result != 0) {
            ScrapHeap_Deallocate(result, object);
        }
    }
}
