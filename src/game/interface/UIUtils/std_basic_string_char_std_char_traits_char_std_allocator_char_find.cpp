#include "f4_common.h"
#include <string>

// src: VS2012 <xstring>. std::basic_string<char>::find(const char* ptr, size_type off, size_type count) const,
// instantiated in the game's code.
template std::string::size_type std::string::find(const char* ptr, std::string::size_type off,
                                                  std::string::size_type count) const;
