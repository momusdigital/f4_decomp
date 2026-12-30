#include <string>
#include <istream>

// src: PC_PDB_2019 0x141487440
template std::istream& std::getline<char, std::char_traits<char>, std::allocator<char> >(std::istream&& istr, std::string& str, const char delim);
