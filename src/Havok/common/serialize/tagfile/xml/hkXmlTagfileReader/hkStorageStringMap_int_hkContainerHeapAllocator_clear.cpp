// src: PC_PDB_2019 0x1417f0620
// hkStorageStringMap<int,hkContainerHeapAllocator>::clear
// Original source: Havok/Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkStringMapOperations.h"

class Dummy;


template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
	Dummy* getIterator() const;
	hkBool isValid(Dummy* apDummy) const;
	hk_size_t getKey(Dummy* apDummy) const;
	Dummy* getNext(Dummy* apDummy) const;
	void clear();
};

template <class KEY, class ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
};

template <class KEY, class ALLOC>
class hkStorageStringMap : public hkStringMap<KEY, ALLOC>
{
public:
	void clear();
};

namespace hkString
{
	void strFree(char* apString, hkMemoryAllocator& arAllocator);
}

template <>
void hkStorageStringMap<int, hkContainerHeapAllocator>::clear()
{
	hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>& rThis = *this;
	Dummy* pKey = rThis.getIterator();

	for (;;)
	{
		hkBool bValid = rThis.isValid(pKey);
		if (!static_cast<bool>(bValid))
			break;

		hkString::strFree(reinterpret_cast<char*>(rThis.getKey(pKey)), hkContainerHeapAllocator::s_alloc);
		pKey = rThis.getNext(pKey);
	}

	rThis.clear();
}
