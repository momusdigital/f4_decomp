#include "f4_common.h"

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void* bhkSystemMalloc(int nbytes, int align);

class MemoryManager
{
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned) throw();
    friend void* ::bhkSystemMalloc(int nbytes, int align);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

// src: PC_PDB_2019 0x141d73940
void* bhkSystemMalloc(int nbytes, int align)
{
    ScopedMemoryContext scope(0x32);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(nbytes, align, true);
}
