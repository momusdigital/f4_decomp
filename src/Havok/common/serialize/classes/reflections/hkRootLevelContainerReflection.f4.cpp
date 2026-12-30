// Functions of Havok/common/serialize/classes/reflections/hkRootLevelContainerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"

// @f4 0x14174c720  Havok/common/serialize/util/hkRootLevelContainer.inl:19
namespace ns_hkRootLevelContainer_dtor {
// src: PC_PDB_2019 0x14174c720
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



class RefHolder
{
public:
	hkReferencedObject* m_p;

	~RefHolder()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem
{
	hkStringPtr m_a;
	hkStringPtr m_b;
	RefHolder m_ref;
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14174c720
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkRootLevelContainer_dtor

// @f4 0x14174c860
// hkRootLevelContainer holds a heap array of named variants. // src: PDB 1.10.155
class hkRootLevelContainer
{
public:
    class NamedVariant
    {
    public:
        hkStringPtr m_name;      // src: PDB 1.10.155
        hkStringPtr m_className; // src: PDB 1.10.155
        hkRefVariant m_variant;  // src: PDB 1.10.155
    };

    hkArray<NamedVariant, hkContainerHeapAllocator> m_namedVariants; // src: PDB 1.10.155
};

void* hkRootLevelContainer_scalar_deleting_dtor(hkRootLevelContainer* object, unsigned int flags)
{
    object->m_namedVariants.clearAndDeallocate();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(object, sizeof(hkRootLevelContainer));
    }
    return object;
}
