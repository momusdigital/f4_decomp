// Functions of gamebryo/corelibs/nimain/BSDynPosData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141bc69b0  gamebryo/corelibs/nimain/BSDynPosData.cpp:34
class BSDynPosData;

BSDynPosData* BSDynPosData_CreateClone(BSDynPosData* self)
{
    return self;
}

// @f4 0x142aefa10  gamebryo/corelibs/nimain/BSDynPosData.cpp:24
namespace ns_init_BSDynPosData_TagS {
class BSFixedString;

extern BSFixedString BSDynPosData_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSDynPosData_TagS();

// src: The initializer's string literal supplies the name.
void InitializeDynPosDataFixedString()
{
    BSFixedString_ctor_char(&BSDynPosData_TagS, "DynPosData");
    atexit_atonexit(atexit_BSDynPosData_TagS);
}
}   // namespace ns_init_BSDynPosData_TagS

// @f4 0x142aefa40  gamebryo/corelibs/nimain/BSDynPosData.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDynPosData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDynPosData type by name.  src: STRING "BSDynPosData"
void init_BSDynPosData_ms_RTTI()
{
    NiRTTI_ctor(&BSDynPosData_ms_RTTI, "BSDynPosData", &NiExtraData_ms_RTTI);
}

// @f4 0x142bfe0d0
namespace ns_atexit_BSDynPosData_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSDynPosData_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSDynPosData_TagS() { BSFixedString_dtor(&BSDynPosData_TagS); }
}   // namespace ns_atexit_BSDynPosData_TagS
