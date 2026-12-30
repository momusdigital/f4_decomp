// Functions of game/interface/PipboyInventoryData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x142bd2900
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ValueKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_ValueKeySC() { BSFixedString_dtor(&PipboyInventoryData_ValueKeySC); }

// @f4 0x142bd2910
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_ValueTypeKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_ValueTypeKeySC() { BSFixedString_dtor(&PipboyInventoryData_ValueTypeKeySC); }

// @f4 0x142bd2920
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyInventoryData_VersionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyInventoryData_VersionKeySC() { BSFixedString_dtor(&PipboyInventoryData_VersionKeySC); }
