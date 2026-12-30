// Functions of Umbra/DepthBuffer/CachedBlockRow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1428fe4b0
namespace ns_Umbra_DepthBuffer_CachedBlockRow_ctor {
struct PositionHolder
{
    uint32_t unk00;
    int position;   // 0x04
};

struct PositionScope
{
    uint64_t unk00;
    PositionHolder* holder;   // 0x08
    int savedPosition;        // 0x10
};

// Prepares an unused scope: no holder and no saved position.
PositionScope* Umbra_DepthBuffer_CachedBlockRow_ctor(PositionScope* scope)
{
    scope->holder = NULL;
    scope->savedPosition = -1;
    return scope;
}
}   // namespace ns_Umbra_DepthBuffer_CachedBlockRow_ctor

// @f4 0x1428fea10
namespace ns_Umbra_DepthBuffer_CachedBlockRow_dtor {
struct PositionHolder
{
    uint32_t unk00;
    int position;   // 0x04
};

struct PositionScope
{
    uint64_t unk00;
    PositionHolder* holder;   // 0x08
    int savedPosition;        // 0x10
};

// Ends a scope: puts the saved position back into its holder.
void Umbra_DepthBuffer_CachedBlockRow_dtor(PositionScope* scope)
{
    if (scope->holder)
        scope->holder->position = scope->savedPosition;
}
}   // namespace ns_Umbra_DepthBuffer_CachedBlockRow_dtor
