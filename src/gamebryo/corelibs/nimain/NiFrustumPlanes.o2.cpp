// Functions of gamebryo/corelibs/nimain/NiFrustumPlanes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include "types/NiFrustumPlanes.h"

// @f4 0x141bab550  gamebryo/corelibs/nimain/NiFrustumPlanes.cpp:19
void* NiFrustumPlanes_Set_NiFrustum(void* a, void* first, void* second);

struct NiCamera {
    char unk000[0x70];
    char second[0xf0];  // 70
    char first[8];      // 160
};

// src: reasoned; NiFrustumPlanes_Set_NiFrustum with the object +0x160 and +0x70 parts. Name unknown.
void* NiFrustumPlanes_Set_NiCamera(NiFrustumPlanes* a, NiCamera* kCam)
{
    return NiFrustumPlanes_Set_NiFrustum(a, kCam->first, kCam->second);
}
