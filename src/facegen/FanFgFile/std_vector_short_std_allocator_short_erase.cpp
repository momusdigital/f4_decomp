#include "f4_common.h"
#include <vector>

// src: PC_PDB_2019 0x142933f00
// Force emission of the exact std::vector<short>::erase instantiation.
typedef std::_Vector_iterator<std::_Vector_val<std::_Simple_types<short> > > RetIter;
typedef std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<short> > > ArgIter;

template RetIter std::vector<short, std::allocator<short> >::erase(ArgIter, ArgIter);

static void use_erase(std::vector<short>& v, short* first, short* last) {
    v.erase(v.begin() + (first - &*v.begin()), v.begin() + (last - &*v.begin()));
}
