#include "f4_common.h"

class BSShaderUtil;
class MemoryManager;
class BSShaderUtil {
public:
    static void InitSDM();
};
class MemoryManager {
    friend class ::BSShaderUtil;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint64_t BSShaderUtil_pConvertedTextureName;
extern uint64_t BSShaderUtil_pBGConvertedTextureName;
extern __declspec(thread) uint32_t etMemContextS;

uint64_t BSFixedString_ctor_char(uint8_t *, char *);

// src: PC_PDB_2019 0x14281a8f0
void BSShaderUtil::InitSDM()
{
    struct { uint32_t v; } w_v1;
    uint8_t *v2;
    bool v4;

    v4 = MemoryManager_Instance_uiinitFence != 2;
    w_v1.v = etMemContextS;
    etMemContextS = 0x18;
    if (v4) {
        ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    v2 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(8, 0, false)));
    if (v2 != (uint8_t *)0x0) {
        BSShaderUtil_pConvertedTextureName = BSFixedString_ctor_char(v2,"ConvertedTexture");
    }
    else {
        BSShaderUtil_pConvertedTextureName = 0;
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    v2 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(8, 0, false)));
    if (v2 != (uint8_t *)0x0) {
        BSShaderUtil_pBGConvertedTextureName = BSFixedString_ctor_char(v2,"BackgroundConvertedTexture");
        etMemContextS = w_v1.v;
        return;
    }
    etMemContextS = w_v1.v;
    BSShaderUtil_pBGConvertedTextureName = 0;
    return;
}
