// Functions of Scaleform/render/d3d1x/D3D1x_Shader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x14233a970  Scaleform/render/d3d1x/D3D1x_Shader.cpp:293
struct PoolOwner;

extern const void* Scaleform_Render_D3D1x_ShaderManager_vftable[];

// Slot links of a pooled entry.
struct PoolSlot {
    void* first;
    void* last;
    uint8_t payload[0x68];

    PoolSlot() : first(0), last(0) {}
};

struct SequencedPoolSlot {
    uint64_t sequence;
    PoolSlot slot;
};

struct PoolList {
    void* head;
    void* tail;
    PoolList() : head(0), tail(0) {}
};
struct PoolLink {
    void* next;
    PoolLink() : next(0) {}
};
struct PoolHeader {
    const void* const* dispatch;
    PoolList pending;
    PoolList active;
    PoolOwner* owner;
    PoolLink recycled;

    PoolHeader(PoolOwner* poolOwner) : owner(poolOwner) { dispatch = Scaleform_Render_D3D1x_ShaderManager_vftable; }
};

struct SlotPool : PoolHeader {
    SequencedPoolSlot large[0x507];
    PoolSlot small[0x1fb];
    void* current;
    uint32_t activeCount;

    SlotPool(PoolOwner* poolOwner);
};

SlotPool::SlotPool(PoolOwner* prof) : PoolHeader(prof) {
    current = 0;
    activeCount = 0;
    memset(small, 0, sizeof(small));
    memset(large, 0, sizeof(large));
}
