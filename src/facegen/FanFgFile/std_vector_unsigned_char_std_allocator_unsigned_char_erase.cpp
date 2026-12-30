#include "f4_common.h"
#include <vector>
// std::vector<uchar>::erase(const_iterator, const_iterator)  // src: modding community (Buffout 4 PDB)
template std::vector<unsigned char>::iterator std::vector<unsigned char>::erase(std::vector<unsigned char>::const_iterator, std::vector<unsigned char>::const_iterator);
