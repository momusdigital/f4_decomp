#include "f4_common.h"
#include "TESObjectREFR.h"

class BGSChargenUtils;
class MemoryManager;
namespace LooksMenuUtils { void PreCacheCharGenData(); }
class BGSChargenUtils {
public:
    enum EditMode {};
public:
    void Initialize(::TESObjectREFR *, ::BGSChargenUtils::EditMode);
    void PreLoadAllPresetTextures();
};
class MemoryManager {
    friend void ::LooksMenuUtils::PreCacheCharGenData();
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t * LooksMenuUtils_pTarget1;
extern uint8_t * LooksMenuUtils_pVendor;
extern uint8_t * LooksMenuUtils_pChargenUtils;
extern uint32_t LooksMenuUtils_EditMode;
extern uint8_t * pPlayer_2;
extern __declspec(thread) uint32_t etMemContextS;
uint64_t BGSChargenUtils_ctor(uint8_t *, uint8_t *, bool);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140b42af0
void LooksMenuUtils::PreCacheCharGenData()
{
    uint8_t *v2;
    uint8_t *self;
    uint8_t *v3;
    uint8_t *v4;

    MemoryContextScope ctx0(0x42);
    v3 = LooksMenuUtils_pChargenUtils;
    if (v3 != (uint8_t *)0x0) goto LocalLAB;
    v3 = (uint8_t *)0x0;
    if (LooksMenuUtils_pTarget1 != (uint8_t *)0x0) {
        v2 = v3;
        if (LooksMenuUtils_pTarget1[0x1a] == (uint8_t)0x41) {
            v2 = LooksMenuUtils_pTarget1;
        }
        v4 = LooksMenuUtils_pTarget1;
        if (v2 == (uint8_t *)0x0) goto LAB;
    }
    else {
LAB:
        v4 = pPlayer_2;
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    self = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x548, 0, false)));
    if (self != (uint8_t *)0x0) {
        if (v4[0x1a] == (uint8_t)0x41) {
            v3 = v4;
        }
        v3 = (uint8_t *)BGSChargenUtils_ctor(self,v3,true);
    }
    LooksMenuUtils_pChargenUtils = v3;
    ((::BGSChargenUtils *)(v3))->Initialize((::TESObjectREFR *)(LooksMenuUtils_pVendor), (::BGSChargenUtils::EditMode)(LooksMenuUtils_EditMode));
    v3 = LooksMenuUtils_pChargenUtils;
LocalLAB:
    ((::BGSChargenUtils *)(v3))->PreLoadAllPresetTextures();
    return;
}
