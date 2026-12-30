#include "f4_common.h"
#include <map>
// std::_Tree_unchecked_const_iterator<...pair<char*,double>...>::operator--  // src: modding community (Buffout 4 PDB)
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<char* const, double> > > CharDoubleTreeVal;
template std::_Tree_unchecked_const_iterator<CharDoubleTreeVal, std::_Iterator_base0>& std::_Tree_unchecked_const_iterator<CharDoubleTreeVal, std::_Iterator_base0>::operator--();
