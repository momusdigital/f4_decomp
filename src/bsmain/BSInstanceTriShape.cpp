// Functions of bsmain/BSInstanceTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142af57d0  bsmain/BSInstanceTriShape.cpp:19
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSInstanceTriShape_ms_RTTI;
extern TypeInfo BSTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSInstanceTriShape type by name.  src: STRING "BSInstanceTriShape"
void init_BSInstanceTriShape_ms_RTTI()
{
    NiRTTI_ctor(&BSInstanceTriShape_ms_RTTI, "BSInstanceTriShape", &BSTriShape_ms_RTTI);
}
