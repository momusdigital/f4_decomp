// Functions of gamebryo/corelibs/nimain/NiProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "types/NiTimeController.h"
#include "types/NiProperty.h"

// @f4 0x141baaee0  gamebryo/corelibs/nimain/NiProperty.cpp:36
void NiObjectNET_CopyMembers();

void NiProperty_CopyMembers(void)
{
    NiObjectNET_CopyMembers();
    return;
}

// @f4 0x141baaef0  gamebryo/corelibs/nimain/NiProperty.cpp:45
void NiObjectNET_LoadBinary();

void NiProperty_LoadBinary(void)
{
    NiObjectNET_LoadBinary();
    return;
}

// @f4 0x141baaf00  gamebryo/corelibs/nimain/NiProperty.cpp:50
void NiObjectNET_LinkObject();

void NiProperty_LinkObject(void)
{
    NiObjectNET_LinkObject();
    return;
}

// @f4 0x141baaf10  gamebryo/corelibs/nimain/NiProperty.cpp:55
void NiObjectNET_RegisterStreamables();

void NiProperty_RegisterStreamables(void)
{
    NiObjectNET_RegisterStreamables();
    return;
}

// @f4 0x141baaf20  gamebryo/corelibs/nimain/NiProperty.cpp:60
void NiObjectNET_SaveBinary();

void NiProperty_SaveBinary(void)
{
    NiObjectNET_SaveBinary();
    return;
}

// @f4 0x141baaf30  gamebryo/corelibs/nimain/NiProperty.cpp:65
void NiObjectNET_IsEqual();

void NiProperty_IsEqual(void)
{
    NiObjectNET_IsEqual();
    return;
}

// @f4 0x141baaf40  gamebryo/corelibs/nimain/NiProperty.cpp:24


extern "C" void NiProperty_Update(NiProperty* self, void* UpdateData)
{
    NiTimeController* node = self->m_spControllers;
    if (node != nullptr) {
        do {
            void** vtable = *reinterpret_cast<void***>(node);
            typedef void (*Func)(NiTimeController*, void*);
            Func func = reinterpret_cast<Func>(vtable[0x150 / 8]);
            func(node, UpdateData);
            node = node->m_spNext;
        } while (node != nullptr);
    }
}

// @f4 0x142aeefa0  gamebryo/corelibs/nimain/NiProperty.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiProperty_ms_RTTI;
extern TypeInfo NiObjectNET_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiProperty type by name.  src: STRING "NiProperty"
void init_NiProperty_ms_RTTI()
{
    NiRTTI_ctor(&NiProperty_ms_RTTI, "NiProperty", &NiObjectNET_ms_RTTI);
}
