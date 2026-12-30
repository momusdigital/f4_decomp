// Functions of facegen/assert in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1429367a0  facegen/assert.cpp:39
// Does nothing (an empty override or callback).
void fr2Error()
{
}

// @f4 0x1429367b0  facegen/assert.cpp:22
typedef uint64_t code_t(...);

void fr2Assert(void)
{
  return;
}
