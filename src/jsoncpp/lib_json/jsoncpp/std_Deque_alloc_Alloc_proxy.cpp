#include "f4_common.h"
#include <new>
#include <utility>

void* AllocateDefaultAlignedBytes(size_t size);

namespace std
{
	__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct ContainerBase;

// std::_Container_proxy-style record: owning container + first iterator
struct _Container_proxy
{
	_Container_proxy() : cont(0), firstIter(0) {}

	ContainerBase* cont;  // 0x00
	void* firstIter;                // 0x08
};

template <class T>
struct LocalAllocator
{
	T* allocate(size_t count)
	{
		T* result = 0;
		if (count != 0)
		{
			if (count <= (size_t)-1 / sizeof(T))
				result = (T*)AllocateDefaultAlignedBytes(count * sizeof(T));
			if (!result)
				std::_Xbad_alloc();
		}
		return result;
	}

	void construct(T* p, T&& value)
	{
		::new (p) T(std::forward<T>(value));
	}
};

struct ContainerBase
{
	_Container_proxy* proxy;         // 0x00

	void std_Deque_alloc_Alloc_proxy();  // allocate the iterator-debug proxy
};

void ContainerBase::std_Deque_alloc_Alloc_proxy()
{
	LocalAllocator<_Container_proxy> alproxy;
	proxy = alproxy.allocate(1);
	alproxy.construct(proxy, _Container_proxy());
	proxy->cont = this;
}
