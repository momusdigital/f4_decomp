// Functions of gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c74f30  gamebryo/corelibs/niparticle/NiPSysModifierActiveCtlr.cpp:79

struct NiObject {
    void* vtable;
};

extern __declspec(thread) int etMemContextS;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char NiPSysModifierActiveCtlr_vftable;
void MemoryManager_UpdateInitState(char* manager, int* state);
void* MemoryManager_Allocate(char* manager, size_t size, unsigned int alignment, bool aligned);
void NiPSysModifierBoolCtlr_ctor(NiObject* object);

// Sets the thread allocation tag for the scope and restores it on exit.
struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = etMemContextS; etMemContextS = tag; }
    ~AllocationTagScope() { etMemContextS = previous; }
};

// Allocates and constructs an object under a temporary allocation tag.
NiObject* NiPSysModifierActiveCtlr_CreateObject()
{
    AllocationTagScope scope(0x3e);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NiObject* object = static_cast<NiObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false));    NiObject* result = 0;
    if (object) {
        NiPSysModifierBoolCtlr_ctor(object);
        object->vtable = &NiPSysModifierActiveCtlr_vftable;
        result = object;
    }
    return result;
}

