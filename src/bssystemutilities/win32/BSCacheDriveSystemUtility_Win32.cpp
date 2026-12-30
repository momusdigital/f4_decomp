// Functions of bssystemutilities/win32/BSCacheDriveSystemUtility_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d2d0  bssystemutilities/win32/BSCacheDriveSystemUtility_Win32.cpp:17
namespace ns_BSCacheDriveSystemUtility_QInstance {
extern int S1_BSCacheDriveSystemUtility_Win32;
extern unsigned char stCacheDriveSystemUtility[];
void BSCacheDriveSystemUtility_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSCacheDriveSystemUtility_QInstance_stCacheDriveSystemUtility();

void* BSCacheDriveSystemUtility_QInstance()
{
    if ((S1_BSCacheDriveSystemUtility_Win32 & 1) == 0)
    {
        S1_BSCacheDriveSystemUtility_Win32 = S1_BSCacheDriveSystemUtility_Win32 | 1;
        BSCacheDriveSystemUtility_ctor(stCacheDriveSystemUtility);
        atexit_atonexit(atexit_BSCacheDriveSystemUtility_QInstance_stCacheDriveSystemUtility);
    }
    return stCacheDriveSystemUtility;
}
}   // namespace ns_BSCacheDriveSystemUtility_QInstance

// @f4 0x142c0be20
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stCacheDriveSystemUtility;
void BSCacheDriveSystemUtility_dtor(void *object);

void atexit_BSCacheDriveSystemUtility_QInstance_stCacheDriveSystemUtility() { BSCacheDriveSystemUtility_dtor(&stCacheDriveSystemUtility); }
