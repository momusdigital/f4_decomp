#include "f4_common.h"
#define _HAS_EXCEPTIONS 0
#include <vector>

namespace std {
template <> vector<char>::iterator vector<char>::erase(const_iterator first, const_iterator last);
template <> void vector<char>::_Reallocate(size_type capacity);
}

// src: PC_PDB_2019 0x14066b320
template void std::vector<char>::resize(size_type);
