#include "f4_common.h"
#include <sstream>

// std::basic_stringbuf<char>'s constructor from an open mode (Visual C++ 2012 standard library, inlined here).
// src: RTTI (??_7?$basic_stringbuf@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@6B@)

template std::basic_stringbuf<char, std::char_traits<char>, std::allocator<char> >::basic_stringbuf(std::ios_base::openmode);
