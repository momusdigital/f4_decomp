// Functions of bsshader/DebrisInstanceData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPointer.h"

// @f4 0x1428dc240  bsshader/DebrisInstanceData.cpp:25
// The count of live reference-counted objects, decremented by NiRefObject's destructor.
extern volatile long NiRefObject_ms_uiObjects;

// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
// src: RTTI (??_7NiRefObject@@6B@, the vtable its destructor installs)
class NiRefObject
{
public:
	virtual ~NiRefObject()
	{
		_InterlockedDecrement(&NiRefObject_ms_uiObjects);
	}
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};


void BSTAlignedHeapArrayAllocatorBase_Deallocate(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_dtor(BSTArrayBase* a_base);
void BSTAlignedHeapArrayAllocatorBase_dtor(BSTArrayHeapAllocator* a_allocator);

// The array at +0x10: its heap block, then its count; cleared through BSTAlignedHeapArrayAllocatorBase_Deallocate when it has a block.
struct DebrisArray
{
	struct Allocator
	{
		~Allocator() { BSTAlignedHeapArrayAllocatorBase_dtor(&m_block); }
		BSTArrayHeapAllocator m_block;  // 00
	};
	struct Count
	{
		~Count() { BSTArrayBase_dtor(&m_base); }
		BSTArrayBase m_base;  // 00
	};

	~DebrisArray()
	{
		if (m_allocator.m_block.data) {
			BSTAlignedHeapArrayAllocatorBase_Deallocate(&m_allocator.m_block);
			m_count.m_base.size = 0;
		}
	}

	Allocator m_allocator;  // 00
	Count     m_count;      // 10
};

namespace NVFlex
{
	// src: RTTI (??_7DebrisInstanceData@NVFlex@@6B@, the vtable this destructor installs)
	class DebrisInstanceData : public NiRefObject
	{
	public:
		virtual ~DebrisInstanceData();

		DebrisArray            m_array;     // 10
		NiPointer<NiRefObject> m_object28;  // 28
	};
}

// Releases the pointer at +0x28, clears and tears down the array at +0x10, then the base part.
NVFlex::DebrisInstanceData::~DebrisInstanceData()
{
}
