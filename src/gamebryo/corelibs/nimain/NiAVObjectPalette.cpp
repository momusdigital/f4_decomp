// Functions of gamebryo/corelibs/nimain/NiAVObjectPalette in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bc9a70  gamebryo/corelibs/nimain/NiAVObjectPalette.cpp:31
void NiObject_CopyMembers();

void NiAVObjectPalette_CopyMembers(void)
{
    NiObject_CopyMembers();
    return;
}

// @f4 0x141bc9a80  gamebryo/corelibs/nimain/NiAVObjectPalette.cpp:40
void NiObject_LoadBinary();

void NiAVObjectPalette_LoadBinary(void)
{
    NiObject_LoadBinary();
    return;
}

// @f4 0x141bc9a90  gamebryo/corelibs/nimain/NiAVObjectPalette.cpp:45
void NiObject_LinkObject();

void NiAVObjectPalette_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141bc9aa0  gamebryo/corelibs/nimain/NiAVObjectPalette.cpp:50
char NiObject_RegisterStreamables();

bool NiAVObjectPalette_RegisterStreamables()
{
    return NiObject_RegisterStreamables() != 0;
}

// @f4 0x141bc9ac0  gamebryo/corelibs/nimain/NiAVObjectPalette.cpp:59
void NiObject_SaveBinary();

void NiAVObjectPalette_SaveBinary(void)
{
    NiObject_SaveBinary();
    return;
}

// @f4 0x141bc9ad0  gamebryo/corelibs/nimain/NiAVObjectPalette.cpp:64
unsigned char NiObject_IsEqual();

bool NiAVObjectPalette_IsEqual()
{
    unsigned char result = NiObject_IsEqual();
    return result != 0;
}

// @f4 0x142aefad0  gamebryo/corelibs/nimain/NiAVObjectPalette.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiAVObjectPalette_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAVObjectPalette type by name.  src: STRING "NiAVObjectPalette"
void init_NiAVObjectPalette_ms_RTTI()
{
    NiRTTI_ctor(&NiAVObjectPalette_ms_RTTI, "NiAVObjectPalette", &NiObject_ms_RTTI);
}
