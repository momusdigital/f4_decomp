// Functions of bssystemutilities/win32/BSSaveDataSystemUtility_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "types/BSSaveDataSystemUtility.h"

// @f4 0x14292c110  bssystemutilities/win32/BSSaveDataSystemUtility_Win32.cpp:16
namespace ns_BSSaveDataSystemUtility_QInstance {
extern int S1_BSSaveDataSystemUtility_Win32;
extern BSSaveDataSystemUtility stsaveDataSystemUtility;
extern void* atexit_BSSaveDataSystemUtility_QInstance_stsaveDataSystemUtility;
void BSSaveDataSystemUtility_ctor(BSSaveDataSystemUtility* obj);
void atexit_atonexit(void* reg);
// Returns the singleton, constructing it on first use.
BSSaveDataSystemUtility* BSSaveDataSystemUtility_QInstance()
{
    if (!(S1_BSSaveDataSystemUtility_Win32 & 1)) {
        S1_BSSaveDataSystemUtility_Win32 |= 1;
        BSSaveDataSystemUtility_ctor(&stsaveDataSystemUtility);
        atexit_atonexit(&atexit_BSSaveDataSystemUtility_QInstance_stsaveDataSystemUtility);
    }
    return &stsaveDataSystemUtility;
}
}   // namespace ns_BSSaveDataSystemUtility_QInstance

// @f4 0x142c0bd50
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stsaveDataSystemUtility;
void BSSaveDataSystemUtility_dtor(void *object);

void atexit_BSSaveDataSystemUtility_QInstance_stsaveDataSystemUtility() { BSSaveDataSystemUtility_dtor(&stsaveDataSystemUtility); }
