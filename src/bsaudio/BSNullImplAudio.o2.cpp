// Functions of bsaudio/BSNullImplAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <math.h>
#include <string.h>
#include "hkPlanarPrelude.h"
#include "shared/FixedString.h"

// @f4 0x141af1140  bsaudio/BSNullImplAudio.cpp:38
namespace ns_BSNullImplAudio_GetSystemName {
extern char NullAudioName;

class BGSProcedureRangeExecState
{
public:
    const void* BSNullImplAudio_GetSystemName() const;
};

const void* BGSProcedureRangeExecState::BSNullImplAudio_GetSystemName() const
{
    return &NullAudioName;
}
}   // namespace ns_BSNullImplAudio_GetSystemName

// @f4 0x141af1150  bsaudio/BSNullImplAudio.cpp:31
namespace ns_BSNullImplAudio_GetNullImplSystemName {
extern char NullAudioName;

class BGSProcedureRangeExecState
{
public:
    const void* BSNullImplAudio_GetNullImplSystemName() const;
};

const void* BGSProcedureRangeExecState::BSNullImplAudio_GetNullImplSystemName() const
{
    return &NullAudioName;
}
}   // namespace ns_BSNullImplAudio_GetNullImplSystemName

// @f4 0x142aebd90  bsaudio/BSNullImplAudio.cpp:21
namespace ns_init_NullAudioName {
extern FixedString NullAudioName;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_NullAudioName();

// Dynamic initializer: interns "NullAudio" into the global string and registers its release at exit.
void init_NullAudioName()
{
    BSFixedString_ctor_char(&NullAudioName, "NullAudio");
    atexit_atonexit(atexit_NullAudioName);
}
}   // namespace ns_init_NullAudioName

// @f4 0x142bfcdf0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NullAudioName;
void BSFixedString_dtor(void *object);

void atexit_NullAudioName() { BSFixedString_dtor(&NullAudioName); }
