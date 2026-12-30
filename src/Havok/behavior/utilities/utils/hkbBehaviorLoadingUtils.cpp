// Functions of Havok/behavior/utilities/utils/hkbBehaviorLoadingUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x1418b8710  Havok/behavior/utilities/utils/hkbBehaviorLoadingUtils.cpp:577
namespace ns_hkbBehaviorLoadingUtils_assignAnimationBinding {
template <typename V, typename A>
class hkStringMap
{
};

class hkaSkeleton : public hkReferencedObject
{
};

class hkaAnimation : public hkReferencedObject
{
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual bool requiresSkeleton() const;
    virtual const hkaSkeleton* getSkeleton() const;
    virtual void setSkeleton(const hkaSkeleton* skeleton);
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    char m_pad[0x08];
    hkaAnimation* m_animation;
};

class hkaPartitionedAnimationUtility
{
public:
    static bool hasValidPartitions(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton);
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    hkRefPtr<hkaAnimationBinding> m_binding;
};

class hkbBehaviorLinkingUtils
{
public:
    static void convertAnnotationsToTriggers(hkbAnimationBindingWithTriggers* bindingWithTriggers,
                                             const hkStringMap<int, hkContainerHeapAllocator>& annotationToEventIdMap);
};

class hkbBehaviorLoadingUtils
{
private:
    static bool assignAnimationBinding(hkbAnimationBindingWithTriggers* bwt, hkaAnimationBinding* animationBinding,
                                       const hkStringMap<int, hkContainerHeapAllocator>* annotationToEventIdMap,
                                       const hkaSkeleton& skeleton);
};

// src: PC_PDB_2019 0x1418b8710
bool hkbBehaviorLoadingUtils::assignAnimationBinding(hkbAnimationBindingWithTriggers* bwt,
                                                     hkaAnimationBinding* animationBinding,
                                                     const hkStringMap<int, hkContainerHeapAllocator>* annotationToEventIdMap,
                                                     const hkaSkeleton& skeleton)
{
    if (bwt == 0 || animationBinding == 0)
    {
        return false;
    }

    hkaAnimation* animation = animationBinding->m_animation;
    if (animation != 0 && animation->requiresSkeleton() && animationBinding->m_animation->getSkeleton() == 0)
    {
        animationBinding->m_animation->setSkeleton(&skeleton);
    }

    if (!hkaPartitionedAnimationUtility::hasValidPartitions(*animationBinding, skeleton))
    {
        return false;
    }

    bwt->m_binding.setAndDontIncrementRefCount(animationBinding);

    if (annotationToEventIdMap != 0)
    {
        hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(bwt, *annotationToEventIdMap);
    }
    return true;
}
}   // namespace ns_hkbBehaviorLoadingUtils_assignAnimationBinding

// @f4 0x1418b8970  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkRefPtr_hkaSkeletonMapper_pushBack {

// Reference-counted Havok base object. m_memSizeAndRefCount packs the
// allocation size in its high word and the reference count in its low word;
// a zero size disables reference counting. // src: PDB 1.10.155
struct hkReferencedObject : hkBaseObject {
	virtual const void* GetClassType() const { return nullptr; }
	virtual void DeleteThisReferencedObject() const {}
	union {
		volatile long m_memSizeAndRefCount;
		struct {
			uint16_t m_refCount;
			uint16_t m_memSize;
		};
	};
};

// Skeleton mapper (Havok Animation). // src: PDB 1.10.155
struct hkaSkeletonMapper : hkReferencedObject {
};

// Owned pointer that takes part in the reference count. // src: PDB 1.10.155
struct hkRefPtr_hkaSkeletonMapper_const {
	hkaSkeletonMapper* m_pntr;
};

// Havok growable array of hkRefPtr<hkaSkeletonMapper const>. // src: PDB 1.10.155
struct hkArrayBase_hkRefPtr_hkaSkeletonMapper_const {
	hkRefPtr_hkaSkeletonMapper_const* m_data;
	int m_size;
	int m_capacityAndFlags;
};


// Reserve more capacity in the array. // src: PDB 1.10.155
void __fastcall hkArrayUtil_reserveMore(hkMemoryAllocator* alloc, const void** ppData, uint32_t elementSize);

// Append a reference-counted pointer to the array, growing if necessary and
// atomically incrementing the reference count. // src: PC_PDB_2019 0x1418b8970
void __fastcall hkArrayBase_hkRefPtr_hkaSkeletonMapper_pushBack(
	hkArrayBase_hkRefPtr_hkaSkeletonMapper_const* arArray,
	hkMemoryAllocator* alloc,
	hkRefPtr_hkaSkeletonMapper_const const* t)
{
	if (arArray->m_size == (arArray->m_capacityAndFlags & 0x3fffffff))
	{
		hkArrayUtil_reserveMore(alloc, (const void**)&arArray->m_data, 8);
	}

	hkRefPtr_hkaSkeletonMapper_const* dest = &arArray->m_data[arArray->m_size];
	if (dest != nullptr)
	{
		hkaSkeletonMapper* p = t->m_pntr;
		if (p != nullptr && p->m_memSize != 0)
		{
			long previous;
			long updated;
			do
			{
				previous = p->m_memSizeAndRefCount;
				updated = previous ^ (((previous + 1) ^ previous) & 0xffff);
			} while (_InterlockedCompareExchange(&p->m_memSizeAndRefCount, updated, previous) != previous);
		}
		dest->m_pntr = t->m_pntr;
	}
	++arArray->m_size;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkaSkeletonMapper_pushBack

// @f4 0x1418b8a20  Havok/common/base/container/stringmap/hkstringmap.h:75
extern uint64_t hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(uint64_t, uint64_t);
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(uint64_t, uint64_t, uint64_t);

uint64_t hkStringMap_int_hkContainerHeapAllocator_hasKey(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t findKey;

  findKey = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey((uint64_t)(argument1), (uint64_t)(argument3));
  hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(findKey));
  return argument2;
}

// @f4 0x1418b8a60  Havok/common/base/container/stringmap/hkstringmap.h:75
extern uint64_t hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(uint64_t, uint64_t);
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(uint64_t, uint64_t, uint64_t);

uint64_t hkStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_hasKey(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t findKey;

  findKey = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey((uint64_t)(argument1), (uint64_t)(argument3));
  hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(findKey));
  return argument2;
}

// @f4 0x1418b8ad0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkRefPtr_hkaSkeletonMapper_hkContainerHeapAllocator_pushBack {

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class Unnamed : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x1418b8ad0
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& e)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = e;
	++m_size;
}

template class hkArray<hkRefPtr<Unnamed>, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkRefPtr_hkaSkeletonMapper_hkContainerHeapAllocator_pushBack

// @f4 0x1418b8b60  Havok/common/base/container/pointermap/hkpointermap.h:209
void hkMapBase_remove_uint64_hkMapOperations(void*, void*);

void* hkPointerMap_void_int_hkContainerHeapAllocator_remove(void* apArg1, void* apArg2)
{
    hkMapBase_remove_uint64_hkMapOperations(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1418b8b90  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkbAssetBundle_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1418b8b90
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbAssetBundle_setAndDontIncrementRefCount
