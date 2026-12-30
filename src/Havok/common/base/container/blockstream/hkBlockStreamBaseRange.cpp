// Functions of Havok/common/base/container/blockstream/hkBlockStreamBaseRange in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <atomic>
#include "hkPlanarPrelude.h"

// @f4 0x14175eab0  Havok/common/base/container/blockstream/hkBlockStreamBaseRange.cpp:17
namespace hkBlockStreamBase
{
	struct Block
	{
		unsigned short m_numElements;
		unsigned short m_bytesUsed;
		int m_blockIndexInStream;
		Block* m_next;
	};

	struct Stream
	{
		void* m_allocator;
		int m_numTotalElements;
	};

	class Writer
	{
	public:
		Stream* m_blockStream;
		Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
	};

	class Range
	{
	public:
		Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;

		void setEndPoint(const Writer* __restrict it);
	};
}

// src: PC_PDB_2019 0x14175eab0
void hkBlockStreamBase::Range::setEndPoint(const Writer* __restrict it)
{
	const int numElements = it->m_blockStream->m_numTotalElements + it->m_currentBlockNumElems + m_numElements;
	if (numElements)
	{
		Block* startBlock = m_startBlock;
		if (startBlock != it->m_currentBlock && startBlock->m_numElements == m_startBlockNumElements)
		{
			startBlock = startBlock->m_next;
			m_startByteLocation = 0;
			m_startBlockNumElements = 0;
		}

		const unsigned short endCount = startBlock == it->m_currentBlock
			? static_cast<unsigned short>(it->m_currentBlockNumElems)
			: startBlock->m_numElements;
		m_startBlock = startBlock;
		m_startBlockNumElements = static_cast<unsigned short>(endCount - m_startBlockNumElements);
	}
	m_numElements = numElements;
}
