#include <memory>

template <class T>
struct FR2MatrixVTC
{
	FR2MatrixVTC();
	~FR2MatrixVTC();

	T m_value[8];
};

typedef FR2MatrixVTC<float> VectorStateStorage;

struct FanFgResidualS
{
	float resOffset;
	float resScale;
	VectorStateStorage resMode[4];
};

struct MyAlloc
{
};

namespace std
{
template <> struct allocator_traits<MyAlloc>
{
	typedef FanFgResidualS value_type;

	template <class T> static void construct(MyAlloc&, T* _Ptr)
	{
		::new (_Ptr) T();
	}
};
}

// src: PC_PDB_2019 0x142932a20
template void std::allocator_traits<MyAlloc>::construct<FanFgResidualS>(MyAlloc&, FanFgResidualS*);
