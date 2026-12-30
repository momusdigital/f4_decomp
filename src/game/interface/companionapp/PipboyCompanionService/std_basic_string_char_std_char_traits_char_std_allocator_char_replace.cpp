#include <string>

std::string& std_basic_string_char_std_char_traits_char_std_allocator_char_erase(std::string*, size_t, size_t);
std::string& std_basic_string_char_std_char_traits_char_std_allocator_char_replace_PipboyCompanionService(std::string*, size_t, size_t, const char*, size_t);

namespace std {
template<> inline string& string::erase(size_t offset, size_t count)
{
    return std_basic_string_char_std_char_traits_char_std_allocator_char_erase(this, offset, count);
}
template<> inline string& string::replace(size_t offset, size_t count, const char* source, size_t length)
{
    return std_basic_string_char_std_char_traits_char_std_allocator_char_replace_PipboyCompanionService(this, offset, count, source, length);
}
}

// src: PC_PDB_2019 0x1409ff160
template std::string& std::string::replace(std::string::const_iterator _First, std::string::const_iterator _Last, std::string::iterator _First2, std::string::iterator _Last2);
