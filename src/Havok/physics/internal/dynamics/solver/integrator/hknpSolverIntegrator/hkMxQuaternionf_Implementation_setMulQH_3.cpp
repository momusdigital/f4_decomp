#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

namespace hkMxQuaternionf_Implementation
{
// src: PC_PDB_2019 0x1419a0780
template void setMulQH<3>(hkQuaternionf* v, const hkQuaternionf* p, const hkQuaternionf* q);
}
