// Functions of bnet/UgcPagedContentListResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x142622c70
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UgcPagedContentListResult_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
