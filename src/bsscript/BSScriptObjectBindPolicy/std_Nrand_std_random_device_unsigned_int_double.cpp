#include "f4_common.h"
#include <random>
// std::_Nrand<std::random_device,uint,double>  // src: modding community (Buffout 4 PDB)
template double std::_Nrand<std::random_device, unsigned int, double>(std::random_device&, unsigned int, double);
