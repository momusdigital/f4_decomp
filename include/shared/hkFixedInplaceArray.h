#pragma once
#include "f4_common.h"

// src: Havok 2014.1 SDK, Common/Base/Container/Array/hkFixedInplaceArray.h:57,69
template <typename T, int N>
class hkFixedInplaceArray
{
	public:
		hkFixedInplaceArray() : m_size(0) {}
		__forceinline int getSize() const { return m_size; }
		__forceinline bool isFull() const { return m_size == N; }
		__forceinline T& expandOne() { return m_data[m_size++]; }
		__forceinline const T& operator[](int i) const { return m_data[i]; }
		__forceinline T& operator[](int i) { return m_data[i]; }
		__forceinline void pushBack(const T& e) { expandOne() = e; }
		inline int indexOf(const T& v) const { for (int i = 0; i < m_size; ++i) { if (m_data[i] == v) return i; } return -1; }

		T m_data[N];
		int m_size;
};
