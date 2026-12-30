// Functions of gamebryo/corelibs/nisystem/win32/NiMessageBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <winsock2.h>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x142971780  gamebryo/corelibs/nisystem/win32/NiMessageBox.cpp:26
// Reference: saved FNV message-box helper; actual IAT, argument order and MB_TOPMOST value verified against target.
int NiMessageBox_DefaultMessageBox(const char* pcText,const char* pcCaption){MessageBoxA(0,pcText,pcCaption,MB_TOPMOST);return 0;}
