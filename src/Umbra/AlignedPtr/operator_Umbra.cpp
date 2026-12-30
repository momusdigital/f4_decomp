// Functions of Umbra/AlignedPtr/operator_Umbra in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>

// @f4 0x1428a3280
struct Holder
{
    void* unk00;
};

// Returns the pointer stored at the start of the object.
void* Umbra_AlignedPtr_operator_Umbra_ImpTile_const_ptr64(Holder* self)
{
    return self->unk00;
}

// @f4 0x1428a3290
struct UnkObject {
    void* unk00;
};

void* Umbra_AlignedPtr_operator_Umbra_ImpTome_const_ptr64(UnkObject* self) {
    return self->unk00;
}
