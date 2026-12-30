// Functions of shared/misc/BSTransformExtra in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1429af9f0  shared/misc/BSTransformExtra.cpp:15
namespace ns_init_BSTransformExtra_TagS {
struct BSFixedString;
extern BSFixedString BSTransformExtra_TagS;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSTransformExtra_TagS();
int atexit_atonexit(void (*function)());

// Builds the global "TFM" string and schedules its release.  src: STRING "TFM"
int init_BSTransformExtra_TagS()
{
    BSFixedString_ctor_char(&BSTransformExtra_TagS, "TFM");
    return atexit_atonexit(atexit_BSTransformExtra_TagS);
}
}   // namespace ns_init_BSTransformExtra_TagS

// @f4 0x1429afa20  shared/misc/BSTransformExtra.cpp:13
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSTransformExtra_ms_RTTI;
extern uint8_t NiExtraData_ms_RTTI;
}

// src: string BSTransformExtra; registers this Gamebryo type.
void RegisterType_BSTransformExtra()
{
    NiRTTI_ctor(&BSTransformExtra_ms_RTTI, "BSTransformExtra", &NiExtraData_ms_RTTI);
}

// @f4 0x142b59bf0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTransformExtra_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSTransformExtra_TagS() { BSFixedString_dtor(&BSTransformExtra_TagS); }
