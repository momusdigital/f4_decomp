// Functions of Havok/behavior/behavior/classes/reflections/hkbHandIkDriverInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419b59f0
namespace ns_hkbHandIkDriverInfo_dtor {
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// The heap allocator behind hkContainerHeapAllocator (no symbol yet).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc_global;



namespace hkArrayUtil
{
	template <typename T>
	__forceinline void destruct(T* t, int numElements)
	{
		for (int i = numElements - 1; i >= 0; --i)
		{
			t[i].~T();
		}
	}
}




struct hkbHandIkDriverInfoHand
{
	unsigned char pad00[0x58];
	hkStringPtr m_localFrameName;
};

class __declspec(novtable) hkbHandIkDriverInfo : public hkReferencedObject
{
public:
	virtual ~hkbHandIkDriverInfo();

	hkArray<hkbHandIkDriverInfoHand> m_hands;
};

// src: PC_PDB_2019 0x1419b59f0
hkbHandIkDriverInfo::~hkbHandIkDriverInfo()
{
}
}   // namespace ns_hkbHandIkDriverInfo_dtor
