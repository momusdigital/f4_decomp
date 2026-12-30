// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??$addRange@VhknpCsContactJacWriter@@VhknpCsContactJacRange@@@?$hknpGrid@VhknpCsContactJacRange@@@@QEAAXAEAVhknpCsContactJacWriter@@HAEBVhknpCsContactJacRange@@@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Dynamics/Solver/Contact/Stream/hknpStreamContactSolver.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#include "hkPlanarPrelude.h"
template<class T0> class hknpGrid;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
template<class T0> class hkBlockStream;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkThreadLocalBlockStreamAllocator;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	template<class W, class R> void addRange(W& writer, int entryIndex, const R& range);
	void addRange(hknpCsContactJacWriter& writer, int entryIndex, const hknpCsContactJacRange& range);
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
namespace hkBlockStreamBase {
	struct Block
	{
		unsigned int m_numElementsAndBytesUsed;
		int m_blockIndexInStream;
		hkBlockStreamBase::Block* m_next;
		hkBlockStreamAllocator* m_allocator;
		hkBlockStreamBase::Stream* m_blockStream;
		unsigned char m_data[4064];
	};
}
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		template<class T0> friend class ::hknpGrid;
		void* reserve(int numBytes);
		void advance(int numBytes);
	protected:
		void* allocateAndAccessNewBlock();
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
namespace hkBlockStreamBase {
	class __declspec(align(16)) Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
void hknpGrid<hknpCsContactJacRange>::addRange(hknpCsContactJacWriter& writer, int entryIndex, const hknpCsContactJacRange& range)
{
	if (range.m_numElements == 0)
	{
		return;
	}
	hknpCsContactJacRange* __restrict entryRange = &m_entries[entryIndex];
	if (entryRange->m_numElements == 0)
	{
		*entryRange = range;
		return;
	}
	hknpCsContactJacRange* __restrict presistentRange = (writer.m_currentByteLocation + 80 <= 4064)
		? (hknpCsContactJacRange*)(writer.m_currentBlock->m_data + writer.m_currentByteLocation)
		: (hknpCsContactJacRange*)writer.allocateAndAccessNewBlock();
	*presistentRange = range;
	writer.m_currentByteLocation += 80;
	writer.m_currentBlockNumElems++;
	presistentRange->m_next = entryRange->m_next;
	entryRange->m_next = presistentRange;
}
