#include "f4_common.h"
#include <sstream>

// The basic_stringstream virtual table carries compiler-generated vtordisp thunks
// for the inherited basic_istream::_Add_vtordisp1 (slot 1) and
// basic_ostream::_Add_vtordisp2 (slot 2).  // src: RTTI
template <class T>
void EmitStringStreamVTable()
{
    std::basic_stringstream<char> stream;
    (void)stream;
}
template void EmitStringStreamVTable<int>();
