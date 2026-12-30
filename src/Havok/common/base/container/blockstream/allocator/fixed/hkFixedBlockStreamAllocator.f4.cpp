// Functions of Havok/common/base/container/blockstream/allocator/fixed/hkFixedBlockStreamAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/hkBlockStreamAllocator.h"

// @f4 0x1419bf000  Havok/common/base/container/blockstream/allocator/fixed/hkFixedBlockStreamAllocator.cpp:143
#pragma push_macro("HK_ERROR")
#pragma push_macro("HK_MONITOR_ADD_VALUE")
#pragma push_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma push_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma push_macro("HK_MONITOR_TYPE_INT")
// Windows critical section (the kit has no windows.h)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
	inline void enter()
	{
		EnterCriticalSection(&m_section);
	}
	inline void leave()
	{
		LeaveCriticalSection(&m_section);
	}

protected:
	_RTL_CRITICAL_SECTION m_section;
};

class hkMonitorStream;

// hkMonitorStream::m_instance, the thread-local slot of the monitor stream (not named in the shared map)
extern "C" hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// Havok 2014.1 hkMonitorStream.h, hkMonitorStream.inl, only what this function uses
class hkMonitorStream
{
	public:

		static hkMonitorStream& getInstance()
		{
			return *hkMonitorStream_m_instance.getData();
		}

		__forceinline char* __cdecl getEnd() { return m_end.val(); }
		__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
		__forceinline hkBool __cdecl memoryAvailable( ) { return getEnd() < getCapacityMinus16(); }
		__forceinline void __cdecl setEnd(char* ptr) {  m_end = ptr; }

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct AddValueCommand : public hkMonitorStream::Command
		{
			float m_value;
		};

	protected:

		hkPadSpu<char*> m_start;
		hkPadSpu<char*> m_end;
		hkPadSpu<char*> m_capacity;
		hkPadSpu<char*> m_capacityMinus16;
		hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_MONITOR_TYPE_INT "i"
#define HK_MONITOR_COMMAND_ADD_VALUE "M"
#define HK_MONITOR_ADD_VALUE_INTERN( STREAM, NAME, VALUE, MONITOR_TYPE ) { if ( STREAM.memoryAvailable() ) { hkMonitorStream::AddValueCommand* __restrict h = reinterpret_cast<hkMonitorStream::AddValueCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = HK_MONITOR_COMMAND_ADD_VALUE MONITOR_TYPE NAME; h->m_value = VALUE; (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_MONITOR_ADD_VALUE( NAME, VALUE, MONITOR_TYPE ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_MONITOR_ADD_VALUE_INTERN( mStream, NAME, VALUE, MONITOR_TYPE ); }

// HK_CURRENT_FILE string of hkFixedBlockStreamAllocator.cpp (not named in the shared map)
extern "C" const char str_Container_BlockStream_Allocator_Fixed_hk[];

// Havok 2014.1 hkError.h
#define HK_ERROR(id, TEXT) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << TEXT; if ( hkError::messageError(id, assertBuf, str_Container_BlockStream_Allocator_Fixed_hk, 154) ) { __debugbreak(); } }

// hkString::memSet (folded copy, not named in the shared map)
void hkString_memSet(void* dst, int c, int n);


// Havok 2014.1 hkBlockStreamBaseBlock.h
namespace hkBlockStreamBase
{
	class Stream;

	struct Block
	{
		enum
		{
			BLOCK_TOTAL_SIZE = 1024*4,
			BLOCK_HEADER_SIZE = 32,
			BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
			BLOCK_ALIGNMENT = 128,
		};

	protected:
		__declspec(align(16)) hkUint32 m_numElementsAndBytesUsed;

	public:
		int m_blockIndexInStream;
		Block* m_next;
		hkBlockStreamAllocator* m_allocator;
		Stream* m_blockStream;
		__declspec(align(16)) hkUchar m_data[BLOCK_DATA_SIZE];
	};
}


// Havok 2014.1 hkFixedBlockStreamAllocator.h
class hkFixedBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
	typedef hkBlockStreamBase::Block Block;

	virtual void blockAllocBatch(Block** blocksOut, int nblocks);
	virtual void blockFreeBatch(Block** blocks, int nblocks);
	virtual int getBytesUsed() const;
	virtual int getMaxBytesUsed() const;
	virtual int getCapacity() const;

public:
	mutable hkCriticalSection m_criticalSection;
	__declspec(align(16)) Block* m_blocks;
	hkArray<Block*> m_freeList;
	int m_capacity;
	int m_minFreeListSize;
	hkBool m_dontDeallocate;
	hkBool m_enableAllocationTimerInfo;
};

// src: PC_PDB_2019 0x1419bf000
void hkFixedBlockStreamAllocator::blockAllocBatch(Block** blocksOut, int nblocks)
{
	m_criticalSection.enter();

	for (int i = 0; i < nblocks; i++)
	{
		if (m_freeList.isEmpty())
		{
			HK_ERROR(0xf03df676, "Out of blockstream memory");
			hkString_memSet(blocksOut, 0, (nblocks - i) * sizeof(Block*));
			break;
		}
		*blocksOut++ = m_freeList.back();
		m_freeList.popBack();
	}

	if (m_freeList.getSize() < m_minFreeListSize)
	{
		m_minFreeListSize = m_freeList.getSize();
	}

	if (m_enableAllocationTimerInfo)
	{
		HK_MONITOR_ADD_VALUE("MemSizeUsed", float(getBytesUsed()), HK_MONITOR_TYPE_INT);
	}

	m_criticalSection.leave();
}
#pragma pop_macro("HK_ERROR")
#pragma pop_macro("HK_MONITOR_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma pop_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_TYPE_INT")
