#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

namespace hkMxQuaternionf_Implementation
{
// src: PC_PDB_2019 0x1419a0680
template void setMulQH<2>(hkQuaternionf* v, const hkQuaternionf* p, const hkQuaternionf* q);
}
