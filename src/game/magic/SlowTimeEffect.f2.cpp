// Functions of game/magic/SlowTimeEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140c835e0  game/magic/SlowTimeEffect.cpp:42
extern "C" void* BSTSingletonSDMBase_pinstanceS_VATS;
extern "C" int uiSlowTimeNoRecastReason;
extern "C" char SlowTimeEffect_GetNoRecastString;
extern "C" int MagicSystem_RegisterNoCastReason(const char* name);

extern "C" bool TimeNotAlreadySlowed(void* a, void* b, void* c, int* auiReason)
{
    void* p = BSTSingletonSDMBase_pinstanceS_VATS;
    if (0.0f == *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p) + 0x84)) {
        return true;
    }
    int id = uiSlowTimeNoRecastReason;
    if (id == -1) {
        id = MagicSystem_RegisterNoCastReason(&SlowTimeEffect_GetNoRecastString);
        uiSlowTimeNoRecastReason = id;
    }
    *auiReason = id;
    return false;
}
