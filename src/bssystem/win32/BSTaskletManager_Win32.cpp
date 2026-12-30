// Functions of bssystem/win32/BSTaskletManager_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x141b673b0  bssystem/win32/BSTaskletManager_Win32.cpp:13
namespace ns_BSTaskletManager_QInstance {
extern int S1_BSTaskletManager_Win32;
extern unsigned char Instance_BSTaskletManager_Win32[];
void BSWin32TaskletManager_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_BSTaskletManager_QInstance_Instance();

void* BSTaskletManager_QInstance()
{
    if ((S1_BSTaskletManager_Win32 & 1) == 0)
    {
        S1_BSTaskletManager_Win32 = S1_BSTaskletManager_Win32 | 1;
        BSWin32TaskletManager_ctor(Instance_BSTaskletManager_Win32, 6);
        atexit_atonexit(atexit_BSTaskletManager_QInstance_Instance);
    }
    return Instance_BSTaskletManager_Win32;
}
}   // namespace ns_BSTaskletManager_QInstance

// @f4 0x142bfdef0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Instance_BSTaskletManager_Win32;
void BSWin32TaskletManager_dtor(void *object);

void atexit_BSTaskletManager_QInstance_Instance() { BSWin32TaskletManager_dtor(&Instance_BSTaskletManager_Win32); }
