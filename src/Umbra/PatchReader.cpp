// Functions of Umbra/PatchReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
namespace Umbra { class OutOfMemoryException {}; }

// @f4 0x1428f60e0
namespace ns_Umbra_PatchReader_init_unsigned_char_void {
namespace Umbra
{
// src: reasoned name for the stream read interface
class InputStream
{
public:
    virtual ~InputStream();
    virtual int read(void* buffer, int size);
};
}

// src: reasoned name for the serialized pointer fixup
struct PointerFixup
{
    int blockIndex;
    uint32_t targetOffset;
    uint32_t pointerOffset;
};

// src: reasoned parameter names from the relocation loop
bool Umbra_PatchReader_init_unsigned_char_void(void*, Umbra::InputStream* stream, char* base, char* const* blocks)
{
    PointerFixup fixup;
    while (stream->read(&fixup, sizeof(fixup)) == sizeof(fixup))
    {
        int blockIndex = fixup.blockIndex;
        if (blockIndex == -2)
            return true;

        uintptr_t target = fixup.targetOffset;
        if (blockIndex == -1)
            target += reinterpret_cast<uintptr_t>(base);
        else
            target += reinterpret_cast<uintptr_t>(blocks[blockIndex]);

        memcpy(base + fixup.pointerOffset, &target, sizeof(target));
    }
    return false;
}
}   // namespace ns_Umbra_PatchReader_init_unsigned_char_void
