#include <set>
#include <string>
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > S;
typedef std::_Tree_val<std::_Tree_simple_types<S> > V;
typedef std::pair<std::_Tree_const_iterator<V>, bool> Ret;
typedef std::_Tree<std::_Tset_traits<S, std::less<S>, std::allocator<S>, 0> > T;
// src: PC_PDB_2019 0x141484250
template Ret T::_Insert_nohint<S, std::_Nil>(bool, S&&, std::_Nil);
