#include <memory>
template<class T> struct FR2MatrixVTC { FR2MatrixVTC(); ~FR2MatrixVTC(); float f[8]; };
struct FanFgResidualS { int a, b; FR2MatrixVTC<float> m[4]; };
// src: PC_PDB_2019 0x142933d20
template<> void std::_Wrap_alloc<std::allocator<FanFgResidualS> >::construct(FanFgResidualS* _Ptr)
{
	::new (_Ptr) FanFgResidualS();
}
void (std::_Wrap_alloc<std::allocator<FanFgResidualS> >::*keep_construct)(FanFgResidualS*) = &std::_Wrap_alloc<std::allocator<FanFgResidualS> >::construct;
