#include "f4_common.h"

struct ImageSpaceBaseData;
class ImageSpaceManager;
class MemoryManager;
class ImageSpaceManager {
public:
    ::ImageSpaceBaseData * GetConsoleBaseData();
};
class MemoryManager {
    friend class ::ImageSpaceManager;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1427daaa0
::ImageSpaceBaseData * ImageSpaceManager::GetConsoleBaseData()
{
    uint8_t *self = (uint8_t *)this;
    uint32_t *v2;
    uint8_t *v3;
    uint32_t *v4;

    MemoryContextScope ctx0(0x1f);
    if (*(int64_t *)(self + 0x78) == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        v4 = (uint32_t *)(((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x58, 0, false))));
        if (v4 != (uint32_t *)0x0) {
            v2 = *(uint32_t **)(self + 0x60);
            *v4 = *v2;
            v4[1] = v2[1];
            v4[2] = v2[2];
            v4[3] = v2[3];
            v4[4] = v2[4];
            v4[5] = v2[5];
            v4[6] = v2[6];
            v4[7] = v2[7];
            v4[8] = v2[8];
            v4[9] = v2[9];
            v4[10] = v2[10];
            v4[0xb] = v2[0xb];
            v4[0xc] = v2[0xc];
            v4[0xd] = v2[0xd];
            v4[0xe] = v2[0xe];
            v4[0xf] = v2[0xf];
            v4[0x10] = v2[0x10];
            v4[0x11] = v2[0x11];
            v4[0x12] = v2[0x12];
            v4[0x13] = v2[0x13];
            v4[0x14] = v2[0x14];
            v4[0x15] = v2[0x15];
        }
        else {
            v4 = (uint32_t *)0x0;
        }
        *(uint32_t **)(self + 0x78) = v4;
    }
    v3 = *(uint8_t **)(self + 0x78);
    *(uint8_t **)(self + 0x68) = v3;
    return (::ImageSpaceBaseData *)(v3);
}
