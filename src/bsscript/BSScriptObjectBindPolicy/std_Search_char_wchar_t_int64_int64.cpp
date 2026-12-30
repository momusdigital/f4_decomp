#include "f4_common.h"
#include <algorithm>
// std::_Search<char*,wchar_t*,__int64,__int64>  // src: modding community (Buffout 4 PDB)
template char* std::_Search<char*, wchar_t*, __int64, __int64>(char*, char*, wchar_t*, wchar_t*, __int64*, __int64*);
