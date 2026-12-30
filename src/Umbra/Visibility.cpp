// Functions of Umbra/Visibility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <math.h>
#include <cmath>
#include <cstdint>
#include "NiPoint3.h"

// @f4 0x1428a8930
void* Umbra_Visibility_ctor(void* ptr)
{
    if (ptr != 0)
    {
        uint64_t* aligned = (uint64_t*)(((uintptr_t)ptr + 7) & ~(uintptr_t)7);
        if (aligned != 0)
        {
            aligned[0] = 0;
            aligned[1] = 0;
            aligned[2] = 0;
            aligned[3] = 0;
            aligned[4] = 0;
            aligned[5] = 0;
            aligned[6] = 0;
            aligned[7] = 0;
        }
    }
    return ptr;
}

// @f4 0x1428b8620
// Writes value at +0x20 of the pointer rounded up to 8 bytes.
void Umbra_Visibility_setInputBuffer(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x20) = value;
}

// @f4 0x1428b8640
// Writes value at +0x18 of the pointer rounded up to 8 bytes.
void Umbra_Visibility_setInputObjects(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x18) = value;
}

// @f4 0x1428b86e0
// Writes value at +0x10 of the pointer rounded up to 8 bytes.
void Umbra_Visibility_setOutputBuffer(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x10) = value;
}

// @f4 0x1428b8700
// Writes value at +0x8 of the pointer rounded up to 8 bytes.
void Umbra_Visibility_setOutputClusters(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x8) = value;
}

// @f4 0x1428b8720
// Writes value at +0x38 of the pointer rounded up to 8 bytes.
void Umbra_Visibility_setOutputContributions(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x38) = value;
}

// @f4 0x1428b8740
// Writes value at +0x28 of the pointer rounded up to 8 bytes.
void Umbra_Visibility_setOutputObjectDistances(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x28) = value;
}

// @f4 0x1428b8760
// Writes value at +0x30 of the pointer rounded up to 8 bytes.
void Umbra_Visibility_setOutputObjectMask(char* pointer, void* value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<void**>(base + 0x30) = value;
}

// @f4 0x1428b8780
// Writes the 8-byte value at the pointer rounded up to 8 bytes.
void Umbra_Visibility_setOutputObjects(char* pointer, void* value)
{
    void** slot = !pointer ? 0 : reinterpret_cast<void**>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *slot = value;
}
