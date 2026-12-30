#include "f4_common.h"
#include <string>
#include <new>

// src: PC_PDB_2019 0x141486400
template <>
template <>
void std::allocator_traits<std::allocator<std::string> >::construct<std::string, const std::string&>(
    std::allocator<std::string>& _Al, std::string* _Ptr, const std::string& _V0)
{
    ::new (_Ptr) std::string(_V0);
}
