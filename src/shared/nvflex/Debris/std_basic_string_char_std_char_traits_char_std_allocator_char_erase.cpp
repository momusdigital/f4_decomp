#include "f4_common.h"
#include <string>
// std::string::erase(size_t, size_t)  // src: modding community (Buffout 4 PDB)
template std::string& std::string::erase(std::string::size_type, std::string::size_type);
