#include "f4_common.h"
#include <algorithm>

namespace NVFlex {
struct compCharStar {
    bool operator()(const char* left, const char* right) const {
        return strcmp(left, right) < 0;
    }
};
}

// src: PC_PDB_2019 0x140272170
template<> void std::_Sort_heap(const char** _First, const char** _Last, NVFlex::compCharStar _Pred) {
    for (; _Last - _First > 1; --_Last)
        std::_Pop_heap(_First, _Last, _Pred);
}
