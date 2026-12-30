// Functions of bssystem/BSStreamParser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <winsock2.h>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x142971890  bssystem/BSStreamParser.cpp:17
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSStreamParserData_vftable[];
}

void BSStreamParserData_dtor(void* self)
{
    *(void**)self = BSStreamParserData_vftable;
}
