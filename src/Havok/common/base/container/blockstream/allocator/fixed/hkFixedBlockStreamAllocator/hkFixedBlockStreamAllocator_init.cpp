#include "f4_common.h"

class hkFixedBlockStreamAllocator;
class hkFixedBlockStreamAllocator {
public:
    void init(void * buffer, int byteSize);
private:
    void rebuildFreelist();
};

// src: PC_PDB_2019 0x1419bf2d0
void hkFixedBlockStreamAllocator::init(void * buffer, int byteSize)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)buffer;
    uint64_t v1;

    v1 = (int64_t)a1 + 0x7fU & 0xffffffffffffff80;
    *(int *)(self + 0x58) = (int)((uint64_t)(int64_t)(byteSize + ((int)a1 - (int)v1)) >> 0xc) ;
    *(uint64_t *)(self + 0x40) = v1;
    ((::hkFixedBlockStreamAllocator *)(self))->rebuildFreelist();
    self[0x60] = (uint8_t)0x1;
    return;
}
