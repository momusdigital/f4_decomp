#include "f4_common.h"

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator = hkContainerHeapAllocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	~hkArray()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkMemoryRouterAllocator
{
public:
	virtual void Unk00();
	virtual void blockAlloc();
	virtual void blockFree(void* p, int numBytes);  // 10
};

struct hkMemoryRouter
{
	uint64_t unk00[11];
	hkMemoryRouterAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkBaseObject
{
public:
	virtual ~hkBaseObject() {}
};

namespace hknpCharacterProxyInternals
{
	struct Hit { uint8_t raw[0x10]; };

	class __declspec(novtable) QueryCollectorBase : public hkBaseObject
	{
	public:
		virtual ~QueryCollectorBase() {}
		uint8_t unk08[0x18];
		hkArray<Hit> m_hits;  // 20
		uint8_t unk30[0x60];
	};

	// Stand-in carrying the QueryCollector vtable so its scalar deleting destructor is emitted here.
	// src: PC_PDB_2019 0x141a701f0 (hknpCharacterProxyInternals::QueryCollector::`scalar deleting destructor')
	template <int N>
	class QueryCollector : public QueryCollectorBase
	{
	public:
		QueryCollector() {}
		static void operator delete(void* p, size_t)
		{
			hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
			router->heap->blockFree(p, 0x90);
		}
	};

	template QueryCollector<0>::QueryCollector();
}
