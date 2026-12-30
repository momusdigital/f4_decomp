#include "f4_common.h"
#include <string>

// src: PC_PDB_2019 0x141482930
std::string operator+(const char* _Left, const std::string& _Right)
{
    std::string _Ans;
    _Ans.reserve(std::char_traits<char>::length(_Left) + _Right.size());
    _Ans.append(_Left);
    _Ans.append(_Right);
    return _Ans;
}
