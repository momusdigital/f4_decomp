#include "f4_common.h"

// src: PC_PDB_2019 0x142180400
// Scaleform::AllocatorBaseGH<328>::Alloc
// Routes the allocation through the global allocator with this class's flag value.

namespace Scaleform
{

// The allocator interface the flag value is handed to.
class Allocator
{
public:
	virtual void* s0();
	virtual void* s1();
	virtual void* s2();
	virtual void* s3();
	virtual void* s4();
	virtual void* s5();
	virtual void* s6();
	virtual void* s7();
	virtual void* s8();
	virtual void* s9();
	virtual void* Alloc(unsigned __int64 size, int* pFlags, unsigned int line);   // 0x50
};

// The global allocator instance.
extern Allocator* Scaleform_Memory_pGlobalHeap;

template <unsigned int N>
class AllocatorBaseGH
{
public:
	static void* Alloc(void const* p, unsigned __int64 size, char const* file, unsigned int line);
};

template <unsigned int N>
void* AllocatorBaseGH<N>::Alloc(void const* p, unsigned __int64 size, char const* file, unsigned int line)
{
	int flags = N;
	return Scaleform_Memory_pGlobalHeap->Alloc(size, &flags, line);
}

}   // namespace Scaleform

template void* Scaleform::AllocatorBaseGH<328>::Alloc(void const* p, unsigned __int64 size, char const* file, unsigned int line);

