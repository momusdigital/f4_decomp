// Functions of game/ai/combat/CombatBehaviorFindAttackLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <float.h>

// @f4 0x14110a630  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFindAllyAttackLocation {
// An offset into a RangeStream.
struct RangeStreamRef {
    struct RangeStream* stream;
    uint32_t offset;
};

// A float range initialised to an empty (inverted) interval.
struct RangeStreamEntry {
    RangeStreamEntry() : link(0), min(-3.402823466e+38f), max(-3.402823466e+38f) {}

    void* link;
    float min;
    float max;
};

// A growable byte stream that hands out offsets into its storage.
struct RangeStream {
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    RangeStreamRef AppendEntry();

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// src: reasoned name (appends a 16-byte range entry to the stream and returns a reference to it)
RangeStreamRef RangeStream::AppendEntry()
{
    uint32_t newSize = size + sizeof(RangeStreamEntry);
    CombatBehaviorStack_CheckBuffer(newSize);
    RangeStreamRef ref;
    ref.stream = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) RangeStreamEntry;
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFindAllyAttackLocation

// @f4 0x14110a6f0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFindHoldPositionAttackLocation {
// An offset into a RangeStream.
struct RangeStreamRef {
    struct RangeStream* stream;
    uint32_t offset;
};

// A float range initialised to an empty (inverted) interval.
struct RangeStreamEntry {
    RangeStreamEntry() : link(0), min(-3.402823466e+38f), max(-3.402823466e+38f) {}

    void* link;
    float min;
    float max;
};

// A growable byte stream that hands out offsets into its storage.
struct RangeStream {
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    RangeStreamRef AppendEntry();

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// src: reasoned name (appends a 16-byte range entry to the stream and returns a reference to it)
RangeStreamRef RangeStream::AppendEntry()
{
    uint32_t newSize = size + sizeof(RangeStreamEntry);
    CombatBehaviorStack_CheckBuffer(newSize);
    RangeStreamRef ref;
    ref.stream = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) RangeStreamEntry;
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFindHoldPositionAttackLocation
