#include "f4_common.h"

// src: PC_PDB_2019 0x141f56a80
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace
{
	namespace hkVariableTweakingHelper
	{
class RealVariableInfo
		{
		public:
			hkStringPtr m_name;
			unsigned __int64 m_rest;
		};
	}
}


class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T>
{
public:
	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = this->m_data;
	for (int i = this->m_size - 1; i >= 0; --i)
		pData[i].~T();
	this->m_size = 0;
	if (this->m_capacityAndFlags >= 0)
	{{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(this->m_data, (this->m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}}
	this->m_data = 0;
	this->m_capacityAndFlags = 0x80000000;
}


template class hkArray<::hkVariableTweakingHelper::RealVariableInfo, hkContainerHeapAllocator>;
