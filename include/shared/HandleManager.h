#pragma once
#include "f4_common.h"

// Owns the slot table BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries; the lookup is done in the interface below.
class HandleManager
{

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void KillSDM();
    static void WarnForUndestroyedHandles();
};
