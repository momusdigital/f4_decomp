// Functions of bnet/FixedVectorTraits/FakeVector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>

// @f4 0x1425ac8d0
// Returns zero.
int bnet_impl_FixedVectorTraits_FakeVector_capacity() { return 0; }

// @f4 0x1425ac8f0
// Does nothing (an empty override or callback).
void bnet_impl_FixedVectorTraits_FakeVector_clear()
{
}

// @f4 0x1425ac910
// Returns zero.
int bnet_impl_FixedVectorTraits_FakeVector_data() { return 0; }

// @f4 0x1425ac920
// Returns zero.
int bnet_impl_FixedVectorTraits_FakeVector_data_2() { return 0; }

// @f4 0x1425ac930
// Always true (a trivial override).
bool bnet_impl_FixedVectorTraits_FakeVector_empty()
{
    return true;
}

// @f4 0x1425ac9a0
// Does nothing (an empty override or callback).
void bnet_impl_FixedVectorTraits_FakeVector_push_back()
{
}

// @f4 0x1425ac9b0
// Does nothing (an empty override or callback).
void bnet_impl_FixedVectorTraits_FakeVector_reserve()
{
}

// @f4 0x1425ac9e0
// Returns zero.
int bnet_impl_FixedVectorTraits_FakeVector_size() { return 0; }
