// Address names for the two constant objects not yet in the shared symbol map.
#define g_vectordConstants g_vectordConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#include "hkPlanarPrelude.h"
#undef hkSse_floatTwo
#undef g_vectordConstants

// src: shared symbol map, 0x141ab1030
void hkMatrix3d::setInverse(const hkMatrix3d&)
{
    // This implementation inverts the receiver, not the argument.
    hkMatrix3d i;
    i.setInverseSymmetric(*this);
    setTranspose(i);
}
