// Functions of bnet/ArrayView in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <string.h>

// @f4 0x1426b6620
// Object whose second field is read by the accessor below.
struct Unk_Obj {
    void* unk00;
    uint64_t unk08;
};

// Returns the 64-bit value stored at offset 8 of the object.
uint64_t bnet_ArrayView_bnet_Thread_size(Unk_Obj* obj) {
    return obj->unk08;
}
