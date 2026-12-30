// Functions of Umbra/MappedTile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x1429049d0
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* Umbra_MappedTile_getTile(UnkObject* self) {
    return self->unk30;
}
