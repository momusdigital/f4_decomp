// Functions of gamebryo/corelibs/nimain/NiObjectGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include "types/NiObjectGroup.h"

// @f4 0x141bc9a10  gamebryo/corelibs/nimain/NiObjectGroup.cpp:22
extern "C" void* NiMalloc_uint64(uint32_t size);


extern "C" NiObjectGroup* NiObjectGroup_ctor(NiObjectGroup* self, uint32_t uiBytes)
{
    self->m_uiSize = uiBytes;
    if (uiBytes != 0) {
        self->m_pvBuffer = NiMalloc_uint64(uiBytes);
    } else {
        self->m_pvBuffer = nullptr;
    }
    void* data = self->m_pvBuffer;
    self->m_uiRefCount = 0;
    self->m_pvFree = data;
    return self;
}

// @f4 0x141bc9a60  gamebryo/corelibs/nimain/NiObjectGroup.cpp:35
class PinnedArrayAllocator;
void NiFree_NiMemoryDefines(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void NiObjectGroup_dtor();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::NiObjectGroup_dtor()
{
    NiFree_NiMemoryDefines(allocator);
}
