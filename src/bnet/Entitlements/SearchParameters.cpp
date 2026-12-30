// Functions of bnet/Entitlements/SearchParameters in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <algorithm>
#include <cstring>
#include <stdlib.h>

// @f4 0x1426cd060
struct Source
{
    uint8_t pad0[8];
    int value; // +0x8
    uint8_t valid; // +0xc
};

struct Dest
{
    int value; // +0x0
    uint8_t flag; // +0x4
};

struct DeadLocal
{
    volatile int value; // +0x0
    uint64_t other; // +0x8
};

Dest* bnet_Entitlements_SearchParameters_GetCategoryId(Source* src, Dest* dst)
{
    DeadLocal dead;
    dead.value = 0;
    dst->flag = src->valid;
    if (src->valid != 0)
    {
        dst->value = src->value;
    }
    return dst;
}

// @f4 0x1426cd0c0
namespace ns_bnet_Entitlements_SearchParameters_GetFranchiseId {
class Src
{
public:
    uint8_t pad0[0x10];
    int value;
    uint8_t flag;
};

class Dst
{
public:
    int value;
    uint8_t flag;
};

struct Local
{
    volatile int value; // +0x0
    int f4; // +0x4
    int f8; // +0x8
    int fc; // +0xc
};

Dst* bnet_Entitlements_SearchParameters_GetFranchiseId(Src* src, Dst* dst)
{
    uint8_t flag = src->flag;
    Local local;
    local.value = 0;
    dst->flag = flag;
    if (src->flag != 0)
    {
        dst->value = src->value;
    }
    return dst;
}
}   // namespace ns_bnet_Entitlements_SearchParameters_GetFranchiseId

// @f4 0x1426cd120
namespace ns_bnet_Entitlements_SearchParameters_GetPage {
// src: PDB 1.10.155 0x1426cd120
struct Src { char pad[0x260]; uint32_t value; uint8_t has; };

struct Opt { volatile uint32_t value; uint8_t has; };
Opt* bnet_Entitlements_SearchParameters_GetPage(Src* src, Opt* out) {
    Opt tmp[2]; tmp[0].value = 0;
    out->has = src->has;
    if (src->has) out->value = src->value;
    return out;
}
}   // namespace ns_bnet_Entitlements_SearchParameters_GetPage

// @f4 0x1426cd150
namespace ns_bnet_Entitlements_SearchParameters_GetPageSize {
// src: PDB 1.10.155 0x1426cd150
struct Src { char pad[0x268]; uint32_t value; uint8_t has; };

struct Opt { volatile uint32_t value; uint8_t has; };
Opt* bnet_Entitlements_SearchParameters_GetPageSize(Src* src, Opt* out) {
    Opt tmp[2]; tmp[0].value = 0;
    out->has = src->has;
    if (src->has) out->value = src->value;
    return out;
}
}   // namespace ns_bnet_Entitlements_SearchParameters_GetPageSize

// @f4 0x1426cd180
struct OptionalValue {
  volatile int value;
  uint64_t reserved1;
  OptionalValue() : value(0) {}
};

uint32_t * bnet_Entitlements_SearchParameters_GetPlatformId(int64_t argument1,uint32_t *argument2)
{
  OptionalValue result;
  *(uint8_t *)(argument2 + 1) = *(uint8_t *)(argument1 + 0x1c);
  if (*(char *)(argument1 + 0x1c) != '\0') {
    *argument2 = *(uint32_t *)(argument1 + 0x18);
  }
  return argument2;
}

// @f4 0x1426cd1b0
class Optional
{
public:
    int value;
    uint8_t has;
};

struct ZeroCell
{
    volatile int value;
    int a;
    int b;
};

Optional* bnet_Entitlements_SearchParameters_GetProductId(Optional* source, Optional* target)
{
    uint8_t flag = source->has;
    ZeroCell cell;
    cell.value = 0;
    target->has = flag;
    if (source->has != 0)
    {
        target->value = source->value;
    }
    return target;
}
