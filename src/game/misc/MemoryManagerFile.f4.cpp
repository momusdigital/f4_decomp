// Functions of game/misc/MemoryManagerFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/BSSystemFile.h"

// @f4 0x140d555c0  game/misc/MemoryManagerFile.cpp:170
class MemoryManager;
uint8_t MemoryManagerFileFactory_Create(uint64_t a1,char *a2,uint64_t *a3);
class MemoryManager {
    friend uint8_t MemoryManagerFileFactory_Create(uint64_t a1,char *a2,uint64_t *a3);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManagerFile_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

uint8_t BSSystemFile_ctor_char(uint8_t *, char *, uint32_t, uint32_t, bool, uint64_t, bool);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
uint8_t MemoryManagerFileFactory_Create(uint64_t self,char *apFileName,uint64_t *arpResult)
{
    uint64_t *v2;
    bool v4;

    v4 = MemoryManager_Instance_uiinitFence != 2;
    MemoryContextScope ctx0(9);
    if (v4) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    v2 = (uint64_t *)(((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x18, 0, false))));
    if (v2 != (uint64_t *)0x0) {
        *v2 = (uint64_t)(&MemoryManagerFile_vftable);
        BSSystemFile_ctor_char((uint8_t *)(v2 + 1),apFileName,BSSystemFile::AM_RDWR,BSSystemFile::OM_CREAT,false,0,false);
    }
    else {
        v2 = (uint64_t *)0x0;
    }
    *arpResult = (uint64_t)(v2);
    return v2 != (uint64_t *)0x0;
}
