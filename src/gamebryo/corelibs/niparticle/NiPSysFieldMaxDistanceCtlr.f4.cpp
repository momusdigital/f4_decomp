// Functions of gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"

// @f4 0x141c724d0  gamebryo/corelibs/niparticle/NiPSysFieldMaxDistanceCtlr.cpp:73
struct Object {
    void* vtable;
};

extern __declspec(thread) int etMemContextS;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char NiPSysFieldMaxDistanceCtlr_vftable;
void MemoryManager_UpdateInitState(char* manager, int* state);
void* MemoryManager_Allocate(char* manager, size_t size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(Object* object);

// Sets the thread allocation tag for the scope and restores it on exit.
struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) { previous = etMemContextS; etMemContextS = tag; }
    ~AllocationTagScope() { etMemContextS = previous; }
};

// Allocates and constructs an object under a temporary allocation tag.
Object* NiPSysFieldMaxDistanceCtlr_CreateObject()
{
    AllocationTagScope scope(0x3e);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object* object = static_cast<Object*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false));    Object* result = 0;
    if (object) {
        NiPSysModifierFloatCtlr_ctor(object);
        object->vtable = &NiPSysFieldMaxDistanceCtlr_vftable;
        result = object;
    }
    return result;
}
