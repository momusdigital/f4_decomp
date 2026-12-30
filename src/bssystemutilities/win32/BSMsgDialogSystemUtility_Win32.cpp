// Functions of bssystemutilities/win32/BSMsgDialogSystemUtility_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d190  bssystemutilities/win32/BSMsgDialogSystemUtility_Win32.cpp:16
namespace ns_BSMsgDialogSystemUtility_QInstance {
extern int S1_BSMsgDialogSystemUtility_Win32;
extern unsigned char stmsgDialogSystemUtility[];
void BSMsgDialogSystemUtility_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSMsgDialogSystemUtility_QInstance_stmsgDialogSystemUtility();

void* BSMsgDialogSystemUtility_QInstance()
{
    if ((S1_BSMsgDialogSystemUtility_Win32 & 1) == 0)
    {
        S1_BSMsgDialogSystemUtility_Win32 = S1_BSMsgDialogSystemUtility_Win32 | 1;
        BSMsgDialogSystemUtility_ctor(stmsgDialogSystemUtility);
        atexit_atonexit(atexit_BSMsgDialogSystemUtility_QInstance_stmsgDialogSystemUtility);
    }
    return stmsgDialogSystemUtility;
}
}   // namespace ns_BSMsgDialogSystemUtility_QInstance

// @f4 0x142c0bde0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stmsgDialogSystemUtility;
void BSMsgDialogSystemUtility_dtor(void *object);

void atexit_BSMsgDialogSystemUtility_QInstance_stmsgDialogSystemUtility() { BSMsgDialogSystemUtility_dtor(&stmsgDialogSystemUtility); }
