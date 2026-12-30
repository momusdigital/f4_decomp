// Bind the Havok normalization constants for this unit.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
#undef hkSse_floatHalf
#undef hkSse_floatThree

// src: Havok SDK declaration
void hkRotationd::renormalize()
{
    hkQuaterniond q;
    q.setAndNormalize(*this);
    set(q);
}
