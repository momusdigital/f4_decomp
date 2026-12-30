// Functions of bssystemutilities/win32/BSDiscBootSystemUtility_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d470  bssystemutilities/win32/BSDiscBootSystemUtility_Win32.cpp:16
namespace ns_BSDiscBootSystemUtility_QInstance {
extern int S1_BSDiscBootSystemUtility_Win32;
extern unsigned char stdiscBootSystemUtility[];
void BSDiscBootSystemUtility_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSDiscBootSystemUtility_QInstance_stdiscBootSystemUtility();

void* BSDiscBootSystemUtility_QInstance()
{
    if ((S1_BSDiscBootSystemUtility_Win32 & 1) == 0)
    {
        S1_BSDiscBootSystemUtility_Win32 = S1_BSDiscBootSystemUtility_Win32 | 1;
        BSDiscBootSystemUtility_ctor(stdiscBootSystemUtility);
        atexit_atonexit(atexit_BSDiscBootSystemUtility_QInstance_stdiscBootSystemUtility);
    }
    return stdiscBootSystemUtility;
}
}   // namespace ns_BSDiscBootSystemUtility_QInstance

// @f4 0x142c0be30
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stdiscBootSystemUtility;
void BSDiscBootSystemUtility_dtor(void *object);

void atexit_BSDiscBootSystemUtility_QInstance_stdiscBootSystemUtility() { BSDiscBootSystemUtility_dtor(&stdiscBootSystemUtility); }
