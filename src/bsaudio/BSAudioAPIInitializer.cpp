// Functions of bsaudio/BSAudioAPIInitializer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x141aee540  bsaudio/BSAudioAPIInitializer.cpp:22
void BSXAudio2Audio_InitSDM();

void BSAudioAPIInitializer_InitSDM(void)
{
    BSXAudio2Audio_InitSDM();
    return;
}

// @f4 0x141aee550  bsaudio/BSAudioAPIInitializer.cpp:32
void BSXAudio2Audio_KillSDM();

void BSAudioAPIInitializer_KillSDM(void)
{
    BSXAudio2Audio_KillSDM();
    return;
}
