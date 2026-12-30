#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Key of the tagfile writer's handle map: two 64-bit words, the first one doubles as the slot marker.
struct hkDataObject_Handle
{
	uint64_t m_index;
	uint64_t m_owner;
};

namespace {

struct Writer
{
	struct HandleOps
	{
		static inline void invalidate(hkDataObject_Handle& key) { key.m_index = 0xffffffffffffffffULL; }
		static inline bool isValid(const hkDataObject_Handle& key) { return key.m_index != 0xffffffffffffffffULL; }
	};
};

} // namespace

extern "C" unsigned int hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert(hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>* self,
                                      hkMemoryAllocator& alloc, hkDataObject_Handle key, int val);

// src: PC_PDB_2019 0x1417eb0d0
template <>
hkResult hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::resizeTable(hkMemoryAllocator& alloc, int newcap)
{
	Pair* oldElem = m_elem;
	const int newCapacity = newcap > 8 ? newcap : 8;
	const int oldFlags = m_numElems & DONT_DEALLOCATE_FLAG;
	const int oldCapacity = m_hashMod + 1;

	Pair* newElem = static_cast<Pair*>(alloc.blockAlloc(newCapacity * (int)sizeof(Pair)));
	if (!newElem)
		return HK_FAILURE;
	m_elem = newElem;

	for (int i = 0; i < newCapacity; ++i)
		Writer::HandleOps::invalidate(m_elem[i].key);

	m_numElems = 0;
	m_hashMod = newCapacity - 1;

	for (int i = 0; i < oldCapacity; ++i)
	{
		if (Writer::HandleOps::isValid(oldElem[i].key))
			hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert(this, alloc, oldElem[i].key, oldElem[i].val);
	}

	if (oldFlags == 0)
		alloc.blockFree(oldElem, oldCapacity * (int)sizeof(Pair));

	return HK_SUCCESS;
}
