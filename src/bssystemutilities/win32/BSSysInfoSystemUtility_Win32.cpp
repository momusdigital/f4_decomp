// Functions of bssystemutilities/win32/BSSysInfoSystemUtility_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14292cf20  bssystemutilities/win32/BSSysInfoSystemUtility_Win32.cpp:16
namespace ns_BSSysInfoSystemUtility_QInstance {
extern int S1_BSSysInfoSystemUtility_Win32;
extern unsigned char stsysInfoSystemUtility[];
void BSSysInfoSystemUtility_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSSysInfoSystemUtility_QInstance_stsysInfoSystemUtility();

void* BSSysInfoSystemUtility_QInstance()
{
    if ((S1_BSSysInfoSystemUtility_Win32 & 1) == 0)
    {
        S1_BSSysInfoSystemUtility_Win32 = S1_BSSysInfoSystemUtility_Win32 | 1;
        BSSysInfoSystemUtility_ctor(stsysInfoSystemUtility);
        atexit_atonexit(atexit_BSSysInfoSystemUtility_QInstance_stsysInfoSystemUtility);
    }
    return stsysInfoSystemUtility;
}
}   // namespace ns_BSSysInfoSystemUtility_QInstance

// @f4 0x142c0bdc0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stsysInfoSystemUtility;
void BSSysInfoSystemUtility_dtor(void *object);

void atexit_BSSysInfoSystemUtility_QInstance_stsysInfoSystemUtility() { BSSysInfoSystemUtility_dtor(&stsysInfoSystemUtility); }
