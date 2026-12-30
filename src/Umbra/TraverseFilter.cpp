// Functions of Umbra/TraverseFilter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x142904c30
// Always true (a trivial override).
bool Umbra_TraverseFilter_Umbra_NoUserData_initialNode()
{
    return true;
}

// @f4 0x1429057e0
// mov eax, 3. // src: reasoned name

int Umbra_TraverseFilter_unsigned_int_splitNode(void)
{
    return 3;
}

// @f4 0x1429057f0
// mov eax, 3. // src: reasoned name

int Umbra_TraverseFilter_Umbra_NoUserData_splitNode(void)
{
    return 3;
}
