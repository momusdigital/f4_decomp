#include <string>
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > S;
// src: PC_PDB_2019 0x1414862c0
template<> template<> void std::_Wrap_alloc<std::allocator<S> >::construct<S, S&>(S* p, S& v)
{
	::new (p) S(v);
}
inline void keep()
{
	S s, s2;
	std::_Wrap_alloc<std::allocator<S> > a;
	a.construct(&s, s2);
}
void (*keep_ptr)() = &keep;
