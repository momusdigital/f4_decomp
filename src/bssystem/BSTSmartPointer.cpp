// Functions of bssystem/BSTSmartPointer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x141b45660  bssystem/BSTSmartPointer.cpp:14
extern "C" __declspec(dllimport) void __stdcall DebugBreak();
struct BSTSmartPointerPrivate_IfHelperDummy_Log;
extern BSTSmartPointerPrivate_IfHelperDummy_Log str_Why_did_you_call_s;
void BSprintf(BSTSmartPointerPrivate_IfHelperDummy_Log* log, const char* text);

// Reasoned: the BSTSmartPointer "if helper" dummy: should never be called.
void BSTSmartPointerPrivate_IfHelperDummy()
{
    BSprintf(&str_Why_did_you_call_s, "BSTSmartPointerPrivate::IfHelperDummy");
    DebugBreak();
}
