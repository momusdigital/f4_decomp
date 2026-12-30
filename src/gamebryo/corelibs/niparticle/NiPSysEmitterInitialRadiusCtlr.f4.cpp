// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c70b10  gamebryo/corelibs/niparticle/NiPSysEmitterInitialRadiusCtlr.cpp:73

struct NiObject {
    void* vtable;
};

extern __declspec(thread) int etMemContextS;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char NiPSysEmitterInitialRadiusCtlr_vftable;
void MemoryManager_UpdateInitState(char* manager, int* state);
void* MemoryManager_Allocate(char* manager, size_t size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(NiObject* object);

// Sets the thread allocation tag for the scope and restores it on exit.
struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = etMemContextS; etMemContextS = tag; }
    ~AllocationTagScope() { etMemContextS = previous; }
};

// Allocates and constructs an object under a temporary allocation tag.
NiObject* NiPSysEmitterInitialRadiusCtlr_CreateObject()
{
    AllocationTagScope scope(0x3e);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NiObject* object = static_cast<NiObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false));    NiObject* result = 0;
    if (object) {
        NiPSysModifierFloatCtlr_ctor(object);
        object->vtable = &NiPSysEmitterInitialRadiusCtlr_vftable;
        result = object;
    }
    return result;
}

