#include "f4_common.h"
#include "BSTSmallArrayHeapAllocator_16.h"

// src: PC_PDB_2019 0x14014bc00
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
};

// src: PC_PDB_2019 0x14014bc00
template <>
class BSTSmallArrayHeapAllocator<1024>
{
public:
    void Deallocate();

private:
    // src: reasoned from the shared core and the space for inline elements
    union
    {
        BSTSmallArrayHeapAllocatorCore core;
        struct
        {
            unsigned int capacityAndFlags;
            __declspec(align(8)) unsigned char storage[1024];
        } local;
    } ExtendedBuffer;
};

// src: PC_PDB_2019 0x14014bc00
void BSTSmallArrayHeapAllocator<1024>::Deallocate()
{
    ExtendedBuffer.core.Deallocate();
}
