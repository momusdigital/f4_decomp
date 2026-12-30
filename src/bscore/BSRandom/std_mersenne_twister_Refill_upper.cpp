#include <random>

// std::mt19937's upper-half block refill.  The game emits the shared base
// class's out-of-line copy; the explicit instantiation produces it.  src: PC_PDB_2019 0x141b13690
template class std::mersenne_twister<unsigned int, 32, 624, 397, 31,
    0x9908b0df, 11, 7, 0x9d2c5680, 15, 0xefc60000, 18>;
