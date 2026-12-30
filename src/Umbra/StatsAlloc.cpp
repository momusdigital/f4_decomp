// Functions of Umbra/StatsAlloc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1429034e0
struct Arena {
    char pad00[8];
    char* top;  // 08
};

// Takes size + 0x20 bytes from the arena and returns the block past its 16-byte header.
void* Umbra_StatsAlloc_allocate(Arena* arena, size_t size)
{
    char* block = arena->top;
    arena->top = block + (size + 0x20);
    return block + 0x10;
}

// @f4 0x1429036f0
struct Object {
    char pad00[8];
    char* header;  // 08
};

// Stores the block header 16 bytes before data, unless that is null.
void Umbra_StatsAlloc_deallocate(Object* object, char* data)
{
    char* header = data - 0x10;
    if (header) {
        object->header = header;
    }
}
