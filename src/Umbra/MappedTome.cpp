// Functions of Umbra/MappedTome in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <emmintrin.h>

// @f4 0x1428adec0
struct TomeInfo
{
    uint8_t pad[0x18];
    uint32_t count; // +0x18
};

struct TomeSource
{
    uint8_t pad0[8];
    TomeInfo* info; // +8
    void* arg; // +0x10
    void* base; // +0x18
    uint8_t pad1[8];
    uint32_t total; // +0x28
};

struct TomeMetrics
{
    uint32_t count;
    uint32_t size;
};

struct ExtPortals
{
    void* base; // +0
    TomeMetrics metrics; // +8
    uint32_t offset; // +0x10
};

uint32_t Umbra_ImpTome_getNumClusterPortals(void* arg); // src: reasoned

ExtPortals* Umbra_MappedTome_getExtPortals(TomeSource* source, ExtPortals* result) // src: PDB 1.10.155
{
    TomeInfo* info = source->info;
    if (info == nullptr)
    {
        result->base = nullptr;
        result->metrics.count = 0;
        result->metrics.size = 0;
        result->offset = 0;
        return result;
    }

    uint32_t count = info->count;
    void* base = source->base;
    uint32_t delta = source->total - Umbra_ImpTome_getNumClusterPortals(source->arg);

    ExtPortals tmp;
    tmp.base = base;
    tmp.metrics.count = count;
    tmp.metrics.size = 16;
    tmp.offset = delta;
    *result = tmp;
    return result;
}

// @f4 0x1428aedf0
// Returns the pointer stored at offset 0x10 of the object.
uint64_t Umbra_MappedTome_getTome(uint64_t* self)
{
    return self[2];
}
