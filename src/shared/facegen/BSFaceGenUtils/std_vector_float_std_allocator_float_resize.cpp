#include "f4_common.h"
#define _HAS_EXCEPTIONS 0
#include <vector>

namespace std {
template <> vector<float>::iterator vector<float>::erase(const_iterator first, const_iterator last);
template <> void vector<float>::_Reallocate(size_type capacity);
}

// src: PC_PDB_2019 0x140694cf0
template void std::vector<float>::resize(size_type);
