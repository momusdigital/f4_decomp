#include "f4_common.h"
#include <random>
// std::mersenne_twister<...>::_Refill_lower  // src: modding community (Buffout 4 PDB)
template void std::mersenne_twister<unsigned int, 32, 624, 397, 31, 2567483615, 11, 7, 2636928640, 15, 4022730752, 18>::_Refill_lower();
