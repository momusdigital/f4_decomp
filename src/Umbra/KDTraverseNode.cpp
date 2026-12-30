// Functions of Umbra/KDTraverseNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x142905910
struct Entry {
    char data[0x28];
};
struct Header {
    char pad00[0x30];
    int32_t count;              // 30
    char pad34[0x24];
    Entry entries[1]; // 58
};

// The end of the entry array of the header the holder points to.
Entry* Umbra_KDTraverseNode_unsigned_int_userData(Header** holder)
{
    Header* header = *holder;
    return &header->entries[header->count];
}
