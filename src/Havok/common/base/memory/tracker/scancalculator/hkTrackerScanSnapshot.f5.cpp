// Functions of Havok/common/base/memory/tracker/scancalculator/hkTrackerScanSnapshot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkTrackerTypeTreeNode.h"

// @f4 0x141aba970  Havok/common/base/memory/tracker/scancalculator/hkTrackerScanSnapshot.cpp:172
// Source: disassembly of 0x141aba970 and 0x141abaa40 + Havok 2014.1 hkTrackerScanSnapshot.h (kit SDK copy); bodies written from the game's code

// Havok 2014.1 hkTrackerScanSnapshot.h
class hkTrackerScanSnapshot : public hkReferencedObject
{
	public:

		struct Block
		{
			const hkTrackerTypeTreeNode* m_type;
			const void* m_start;
			hk_size_t m_size;
		};

		static hk_size_t __cdecl calcTotalUsed(const Block*const* blocksIn, int numBlocks);
		static hk_size_t __cdecl calcOrderedTotalUsed(const Block*const* blocks, int numBlocks);
		static void __cdecl orderBlocks(const Block** blocksIn, int numBlocks);
};

// hkString::memCpy (bound to the memSet name in the shared map)
void hkString_memCpy(void* dst, const void* src, int nbytes);

// @f4-second-body 0x141abaa40
hk_size_t __cdecl hkTrackerScanSnapshot::calcOrderedTotalUsed(const Block*const* blocks, int numBlocks)
{
	if (numBlocks == 0)
	{
		return 0;
	}
	const Block* cur = blocks[0];
	hk_size_t totalSize = cur->m_size;
	for (int i = 1; i < numBlocks; i++)
	{
		const Block* block = blocks[i];
		const char* start = (const char*)block->m_start;
		if (start >= cur->m_start && start < (const char*)cur->m_start + cur->m_size)
		{
			continue;
		}
		totalSize += block->m_size;
		cur = block;
	}
	return totalSize;
}

// src: PC_PDB_2019 0x141aba970
hk_size_t __cdecl hkTrackerScanSnapshot::calcTotalUsed(const Block*const* blocksIn, int numBlocks)
{
	hkArray<const Block*> blocks;
	blocks.setSize(numBlocks);
	hkString_memCpy(blocks.begin(), blocksIn, numBlocks * sizeof(const Block*));
	orderBlocks(blocks.begin(), blocks.getSize());
	return calcOrderedTotalUsed(blocks.begin(), numBlocks);
}
