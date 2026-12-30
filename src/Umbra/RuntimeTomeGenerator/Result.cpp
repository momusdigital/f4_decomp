// Functions of Umbra/RuntimeTomeGenerator/Result in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <float.h>
#include <cstdint>
#include <cstddef>
#include <emmintrin.h>
#include <limits.h>

// @f4 0x1428a31a0
void Umbra_RuntimeTomeGenerator_Result_clear(void*, int);

void Umbra_RuntimeTomeGenerator_Result_dtor(void* first)
{
    Umbra_RuntimeTomeGenerator_Result_clear(first, 0);
}

// @f4 0x1428e57e0
namespace Umbra {

class Tome;

// RuntimeTomeGenerator: builds a tome while the game runs.
class RuntimeTomeGenerator {
public:
    // Result: the output of one generation.
    struct Result {
        Result();  // src: modding community (Buffout 4 PDB)

        Tome* tome;
        void* data;
        size_t size;
        int error;
    };
};

// Constructs an empty result.
RuntimeTomeGenerator::Result::Result() : tome(nullptr), data(nullptr), size(0), error(0)
{
}

}  // namespace Umbra

// @f4 0x1428e7690
namespace ns_Umbra_RuntimeTomeGenerator_Result_clear {
// A block allocator with a virtual free.  src: reasoned name
struct BlockAllocator {
    void** vtable;  // +0x00
};

// The owning block.  src: reasoned name
struct Block {
    BlockAllocator* alloc;  // +0x00
    void* data;             // +0x08
    uint32_t count;         // +0x10
    uint32_t field14;       // +0x14
    uint32_t field18;       // +0x18
};

typedef void (*FreeBlock)(BlockAllocator* alloc, void* base);

// Releases the block's memory and clears the block.  src: reasoned name
void Umbra_RuntimeTomeGenerator_Result_clear(Block* self, bool release)
{
    if (release) {
        void* data = self->data;
        BlockAllocator* alloc = self->alloc;
        if (data != NULL) {
            uint32_t header = ((uint32_t*)data)[-1];
            ((FreeBlock)alloc->vtable[2])(alloc, (char*)data - header);
        }
    }
    self->field14 = 0;
    self->field18 = 0;
    self->data = 0;
    self->count = 0;
    self->alloc = 0;
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_Result_clear
