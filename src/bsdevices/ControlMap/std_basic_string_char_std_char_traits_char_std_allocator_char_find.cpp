#include "f4_common.h"
#include <string>
// std::string::find(char, size_t)  // src: modding community (Buffout 4 PDB)
template std::string::size_type std::string::find(char, std::string::size_type) const;
