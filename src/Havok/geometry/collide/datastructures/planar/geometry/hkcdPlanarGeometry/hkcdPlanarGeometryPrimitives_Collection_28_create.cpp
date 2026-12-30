// src: PC_PDB_2019 0x141f1cd00
#include "hkPlanarPrelude.h"

extern "C" char hkContainerHeapAllocator_s_alloc[64];
struct HkHeapAlloc { hkMemoryAllocator& get(const void*) { return *(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc; } };

namespace hkcdPlanarGeometryPrimitives
{

	template <int LogMaxN>
	class Collection : public hkReferencedObject
	{
		public:
			static const struct hkInternalClassMember Members[]; static const hkClass& __cdecl staticClass(); struct DefaultStruct;

			enum
			{
				LOG_MIN_BLOCK_SIZE	= 2,
				LOG_MAX_BLOCK_SIZE	= LogMaxN,
				MIN_BLOCK_SIZE		= (1 << LOG_MIN_BLOCK_SIZE),
				MAX_BLOCK_SIZE		= (1 << LOG_MAX_BLOCK_SIZE),
				LOG_MAX_DIVISIONS	= 5,
				MAX_DIVISIONS		= (1 << LOG_MAX_DIVISIONS),
				NUM_SECONDARY_BMPS	= LOG_MAX_BLOCK_SIZE - LOG_MIN_BLOCK_SIZE,


				INVALID_BLOCK_ADDR	= 0,


				END_PAYLOAD_BIT		= LogMaxN			+ 1,
				END_BLOCK_BIT		= END_PAYLOAD_BIT	+ 1,
				FREE_BLOCK_BIT		= END_BLOCK_BIT		+ 1,
				END_PAYLOAD_FLAG	= 1 << END_PAYLOAD_BIT,
				END_BLOCK_FLAG		= 1 << END_BLOCK_BIT,
				FREE_BLOCK_FLAG		= 1 << FREE_BLOCK_BIT,

				BLOCK_FLAGS_MASK	= (hkUint32)(-1 << END_PAYLOAD_BIT),
				PAYLOAD_MASK		= ~BLOCK_FLAGS_MASK,
			};

		protected:


			struct Block
			{

				__forceinline void setAllocated();
				__forceinline int isAllocated() const;


				__forceinline void setFree();
				__forceinline int isFree() const;


				__forceinline void setSize(int size);
				__forceinline hkUint32 getSize() const;


				__forceinline hkUint32 getPrevBlockAddress() const;
				__forceinline void setPrevBlockAddress(hkUint32 prevAddr);


				__forceinline hkUint32 getNextBlockAddress() const;
				__forceinline void setNextBlockAddress(hkUint32 nextAddr);

				hkUint32 m_prevBlockAddr;
				hkUint32 m_nextBlockAddr;
				hkUint32 m_size;
				hkUint32 m_endTerminator;
			};

		public:


			__forceinline Collection() {}


			Collection(class hkFinishLoadedObjectFlag flag)
			:	hkReferencedObject(flag)
			,	m_storage(flag)
			{}


			hkUint32 blockAlloc(hkUint32& blockSize);


			__forceinline void blockFree(hkUint32 blockAddr);
			void blockFree(hkUint32 blockAddr, hkUint32 payloadLen);


			__forceinline void create(int initialFreeSize);


			void clear();


			void copy(const Collection& other);


			__forceinline void expandStorage(hkUint32 allocSize);

		protected:


			__forceinline const Block* getFreeBlock(hkUint32 polyId) const;
			__forceinline Block* accessFreeBlock(hkUint32 polyId);

			__forceinline void computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;


			__forceinline hkUint32 searchForSuitableBlock(hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;


			__forceinline void computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;


			__forceinline void insert(hkUint32 blockAddr);


			__forceinline void remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx);


			__forceinline int isPrevPhysicalBlockFree(hkUint32 blockAddr) const;


			__forceinline hkUint32 getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const;


			__forceinline hkUint32 computeBlockSize(hkUint32 blockAddr) const;


			__forceinline hkUint32 computePayloadSize(hkUint32 blockAddr) const;


			__forceinline hkUint32 getNextAllocatedAddress(hkUint32 blockAddr) const;


			__forceinline hkUint32 getPrevAllocatedAddress(int blockAddr) const;

		protected:

			hkArray<int, HkHeapAlloc> m_storage;

			hkUint32 m_primaryBitmap;

			hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];


			hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];
	};
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setAllocated()
{
	m_prevBlockAddr &= ~FREE_BLOCK_FLAG;
	reinterpret_cast<int*>(this)[m_size - 1] &= ~FREE_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline int hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::isAllocated() const
{
	return !isFree();
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setFree()
{
	m_prevBlockAddr |= FREE_BLOCK_FLAG;
	reinterpret_cast<int*>(this)[m_size - 1] |= FREE_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline int hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::isFree() const
{
	const hkUint32 f = (m_prevBlockAddr & FREE_BLOCK_FLAG);
	;
	return f;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setSize(int size)
{


	m_size = size;
	reinterpret_cast<int*>(this)[size - 2] = size;
	reinterpret_cast<int*>(this)[size - 1] |= END_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getSize() const
{
	;
	;
	return m_size;
}

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getPrevBlockAddress() const
{
	return m_prevBlockAddr & PAYLOAD_MASK;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setPrevBlockAddress(hkUint32 prevAddr)
{
	m_prevBlockAddr = (prevAddr & PAYLOAD_MASK) | (m_prevBlockAddr & BLOCK_FLAGS_MASK);
}

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getNextBlockAddress() const
{
	return m_nextBlockAddr;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setNextBlockAddress(hkUint32 nextAddr)
{
	m_nextBlockAddr = nextAddr;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const
{
	const hkUint32 M	= 31 - hkMath::countLeadingZeros(allocSize);
	hkUint32 n			= allocSize & (~(1 << M));
	const hkUint32 G	= hkMath::min2<hkUint32, hkUint32>(M - LOG_MIN_BLOCK_SIZE, LOG_MAX_DIVISIONS);
	n					= ( ((n) + ((1 << (M - G))-1)) & (~((1 << (M - G))+(n)*0-1)) );
	const hkUint32 K	= n >> (M - G);
	;


	primaryIdxOut	= M + (K >> G) - LOG_MIN_BLOCK_SIZE;
	secondaryIdxOut	= K & (~(1 << G));
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const
{
	const hkUint32 M	= 31 - hkMath::countLeadingZeros(blockSize);
	hkUint32 n			= blockSize & (~(1 << M));
	const hkUint32 G	= hkMath::min2<hkUint32, hkUint32>(M - LOG_MIN_BLOCK_SIZE, LOG_MAX_DIVISIONS);
	const hkUint32 K	= n >> (M - G);
	;


	primaryIdxOut	= M - LOG_MIN_BLOCK_SIZE;
	secondaryIdxOut	= K;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::insert(hkUint32 blockAddr)
{

	Block* block		= accessFreeBlock(blockAddr);
	const hkUint32 blockSize	= block->getSize();
	hkUint32 primaryIdx, secondaryIdx;
	computeMapIndicesSearch(blockSize, primaryIdx, secondaryIdx);


	{

		hkUint32& headAddr	= m_freeBlocks[primaryIdx][secondaryIdx];
		Block* head	= accessFreeBlock(headAddr);

		block->setNextBlockAddress(headAddr);
		block->setPrevBlockAddress(INVALID_BLOCK_ADDR);
		head->setPrevBlockAddress(blockAddr);
		headAddr = blockAddr;


		m_primaryBitmap					|= (1 << primaryIdx);
		m_secondaryBitmaps[primaryIdx]	|= (1 << secondaryIdx);
	}
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx)
{

	Block* block			= accessFreeBlock(blockAddr);
	const hkUint32 nextBlockAddr	= block->getNextBlockAddress();
	const hkUint32 prevBlockAddr	= block->getPrevBlockAddress();


	Block* next = accessFreeBlock(nextBlockAddr);
	Block* prev = accessFreeBlock(prevBlockAddr);
	next->setPrevBlockAddress(prevBlockAddr);
	prev->setNextBlockAddress(nextBlockAddr);


	if ( m_freeBlocks[primaryIdx][secondaryIdx] == blockAddr )
	{
		m_freeBlocks[primaryIdx][secondaryIdx] = nextBlockAddr;


		if ( nextBlockAddr == INVALID_BLOCK_ADDR )
		{
			m_secondaryBitmaps[primaryIdx] &= ~(1 << secondaryIdx);


			if ( !m_secondaryBitmaps[primaryIdx] )
			{
				m_primaryBitmap &= ~(1 << primaryIdx);
			}
		}
	}
}

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::searchForSuitableBlock(hkUint32& primaryIdx, hkUint32& secondaryIdx) const
{

	hkUint32 secondaryMap = m_secondaryBitmaps[primaryIdx] & (-1 << secondaryIdx);
	if ( !secondaryMap )
	{

		const hkUint32 primaryMap = m_primaryBitmap & (-1 << (primaryIdx + 1));
		if ( !primaryMap )
		{

			return INVALID_BLOCK_ADDR;
		}

		primaryIdx		= hkMath::countTrailingZeros(primaryMap);
		secondaryMap	= m_secondaryBitmaps[primaryIdx];
	}


	;
	secondaryIdx = hkMath::countTrailingZeros(secondaryMap);


	;
	return m_freeBlocks[primaryIdx][secondaryIdx];
}

template <int LogMaxN>
__forceinline const typename hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block*
	hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::getFreeBlock(hkUint32 polyId) const
{
	return &m_storage[polyId];
}

template <int LogMaxN>
__forceinline typename hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block*
	hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::accessFreeBlock(hkUint32 polyId)
{
	return reinterpret_cast<Block*>(&m_storage[polyId]);
}

template <int LogMaxN>
__forceinline int hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::isPrevPhysicalBlockFree(hkUint32 blockAddr) const
{

	const hkUint32 prevBlockEnd = m_storage[blockAddr - 1];
	;
	return (int)(prevBlockEnd & FREE_BLOCK_FLAG);
}

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const
{
	;
	;
	return m_storage[blockAddr - 2];
}

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computeBlockSize(hkUint32 blockAddr) const
{
	hkUint32 nextBlockAddr = blockAddr;
	while ( !(m_storage[nextBlockAddr++] & END_BLOCK_FLAG) ) {}
	return nextBlockAddr - blockAddr;
}

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computePayloadSize(hkUint32 blockAddr) const
{
	hkUint32 nextBlockAddr = blockAddr;
	while ( !(m_storage[nextBlockAddr++] & END_PAYLOAD_FLAG) ) {}
	return nextBlockAddr - blockAddr;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::expandStorage(hkUint32 allocSize)
{

	hkUint32 blockAddr = m_storage.getSize() - MIN_BLOCK_SIZE;
	m_storage.setSize(blockAddr);
	m_storage.setSize(blockAddr + allocSize + MIN_BLOCK_SIZE, 0);
	m_storage.setSize(m_storage.getCapacity(), 0);
	const hkUint32 lastAddr	= m_storage.getSize() - MIN_BLOCK_SIZE;
	const hkUint32 freeSize	= lastAddr - blockAddr;


	Block* freeBlock	= accessFreeBlock(blockAddr);
	Block* lastBlock	= accessFreeBlock(lastAddr);


	freeBlock->setSize(freeSize);			lastBlock->setSize(MIN_BLOCK_SIZE);
	freeBlock->setFree();					lastBlock->setAllocated();
	freeBlock->setNextBlockAddress(0);		lastBlock->setNextBlockAddress(0);
	freeBlock->setPrevBlockAddress(0);		lastBlock->setPrevBlockAddress(0);


	if ( isPrevPhysicalBlockFree(blockAddr) )
	{

		const hkUint32 prevBlockSize	= getPrevFreePhysicalBlockSize(blockAddr);
		const hkUint32 prevBlockAddr	= blockAddr - prevBlockSize;
		Block* prevBlock		= accessFreeBlock(prevBlockAddr);
		;
		;


		hkUint32 primaryIdx, secondaryIdx;
		computeMapIndicesSearch(prevBlockSize, primaryIdx, secondaryIdx);
		remove(prevBlockAddr, primaryIdx, secondaryIdx);


		m_storage[blockAddr - 1] = m_storage[blockAddr] = 0;


		prevBlock->setSize(prevBlockSize + freeSize);
		prevBlock->setFree();
		prevBlock->setNextBlockAddress(0);
		prevBlock->setPrevBlockAddress(0);

		blockAddr = prevBlockAddr;
	}


	insert(blockAddr);
}

template <int LogMaxN>
hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::blockAlloc(hkUint32& allocSizeOut)
{

	const hkUint32 allocSize = allocSizeOut;
	hkUint32 primaryIdx = 0, secondaryIdx = 0;
	computeMapIndicesAlloc(allocSize, primaryIdx, secondaryIdx);
	hkUint32 blockAddr = searchForSuitableBlock(primaryIdx, secondaryIdx);


	if ( blockAddr == INVALID_BLOCK_ADDR )
	{
		const hkUint32 M			= (primaryIdx + LOG_MIN_BLOCK_SIZE);
		const hkUint32 G			= hkMath::min2<hkUint32, hkUint32>(primaryIdx, LOG_MAX_DIVISIONS);
		const hkUint32 expandSize	= (1 << M) + secondaryIdx * (1 << (M - G));
		;

		expandStorage(expandSize);
		blockAddr = searchForSuitableBlock(primaryIdx, secondaryIdx);
	}


	;


	Block* block		= accessFreeBlock(blockAddr);
	const hkUint32 blockSize	= block->getSize();
	;


	remove(blockAddr, primaryIdx, secondaryIdx);
	;


	allocSizeOut = blockSize;
	if ( blockSize >= allocSize + MIN_BLOCK_SIZE )
	{

		const hkUint32 remainingSize		= blockSize - allocSize;
		const hkUint32 remainingBlockAddr	= blockAddr + allocSize;
		Block* remainingBlock		= accessFreeBlock(remainingBlockAddr);


		block->setSize(allocSize);
		remainingBlock->setSize(remainingSize);
		remainingBlock->setFree();
		remainingBlock->setNextBlockAddress(0);
		remainingBlock->setPrevBlockAddress(0);


		allocSizeOut = allocSize;
		insert(remainingBlockAddr);
	}


	block->setAllocated();
	return blockAddr;
}

template <int LogMaxN>
void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::create(int initialFreeSize)
{

	m_storage.setSize(0);
	m_storage.setSize((MIN_BLOCK_SIZE << 1) + initialFreeSize, 0);
	const hkUint32 firstBlockAddr	= 0;
	const hkUint32 midBlockAddr	= firstBlockAddr + MIN_BLOCK_SIZE;
	const hkUint32 lastBlockAddr	= midBlockAddr + initialFreeSize;

	Block* firstBlock	= accessFreeBlock(firstBlockAddr);
	Block* midBlock		= accessFreeBlock(midBlockAddr);
	Block* lastBlock	= accessFreeBlock(lastBlockAddr);


	firstBlock->setSize(MIN_BLOCK_SIZE);	midBlock->setSize(initialFreeSize);	lastBlock->setSize(MIN_BLOCK_SIZE);
	firstBlock->setAllocated();				midBlock->setFree();				lastBlock->setAllocated();
	firstBlock->setNextBlockAddress(0);		midBlock->setNextBlockAddress(0);	lastBlock->setNextBlockAddress(0);
	firstBlock->setPrevBlockAddress(0);		midBlock->setPrevBlockAddress(0);	lastBlock->setPrevBlockAddress(0);


	insert(midBlockAddr);
}

template <int LogMaxN>
void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::clear()
{

	m_storage.setSize(0);
	m_storage.setSize((MIN_BLOCK_SIZE << 1), 0);
	Block* firstBlock	= accessFreeBlock(0);
	Block* lastBlock	= accessFreeBlock(MIN_BLOCK_SIZE);


	firstBlock->setSize(MIN_BLOCK_SIZE);	lastBlock->setSize(MIN_BLOCK_SIZE);
	firstBlock->setAllocated();				lastBlock->setAllocated();
	firstBlock->setNextBlockAddress(0);		lastBlock->setNextBlockAddress(0);
	firstBlock->setPrevBlockAddress(0);		lastBlock->setPrevBlockAddress(0);


	m_primaryBitmap	= 0;
	for (int i = 0; i < NUM_SECONDARY_BMPS; i++)
	{
		m_secondaryBitmaps[i] = 0;
		for (int j = 0; j < MAX_DIVISIONS; j++)
		{
			m_freeBlocks[i][j] = INVALID_BLOCK_ADDR;
		}
	}
}

template <int LogMaxN>
void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::copy(const Collection& other)
{

	m_storage.setSize(0);
	m_storage.append(other.m_storage);

	m_primaryBitmap	= other.m_primaryBitmap;
	for (int i = 0; i < NUM_SECONDARY_BMPS; i++)
	{
		m_secondaryBitmaps[i] = other.m_secondaryBitmaps[i];
		for (int j = 0; j < MAX_DIVISIONS; j++)
		{
			m_freeBlocks[i][j] = other.m_freeBlocks[i][j];
		}
	}
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::blockFree(hkUint32 blockAddr)
{

	;
	blockFree(blockAddr, computePayloadSize(blockAddr));
}

template <int LogMaxN>
void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::blockFree(hkUint32 blockAddr, hkUint32 payloadLen)
{

	;
	;
	m_storage[blockAddr + payloadLen - 1] &= ~END_PAYLOAD_FLAG;


	Block* block	= accessFreeBlock(blockAddr);
	hkUint32 blockSize	= computeBlockSize(blockAddr);
	;


	block->setSize(blockSize);
	block->setFree();
	block->setNextBlockAddress(0);
	block->setPrevBlockAddress(0);


	if ( isPrevPhysicalBlockFree(blockAddr) )
	{

		const hkUint32 prevBlockSize	= getPrevFreePhysicalBlockSize(blockAddr);
		const hkUint32 prevBlockAddr	= blockAddr - prevBlockSize;
		Block* prevBlock		= accessFreeBlock(prevBlockAddr);
		;
		;


		hkUint32 primaryIdx, secondaryIdx;
		computeMapIndicesSearch(prevBlockSize, primaryIdx, secondaryIdx);
		remove(prevBlockAddr, primaryIdx, secondaryIdx);


		m_storage[blockAddr - 1] = m_storage[blockAddr] = 0;


		prevBlock->setSize(prevBlockSize + blockSize);
		prevBlock->setFree();
		prevBlock->setNextBlockAddress(0);
		prevBlock->setPrevBlockAddress(0);

		blockSize  += prevBlockSize;
		blockAddr	= prevBlockAddr;
		block		= accessFreeBlock(blockAddr);
	}


	const hkUint32 nextBlockAddr	= blockAddr + blockSize;
	Block* nextBlock		= accessFreeBlock(nextBlockAddr);
	if ( nextBlock->isFree() )
	{

		const hkUint32 nextBlockSize = nextBlock->getSize();


		hkUint32 primaryIdx, secondaryIdx;
		computeMapIndicesSearch(nextBlockSize, primaryIdx, secondaryIdx);
		remove(nextBlockAddr, primaryIdx, secondaryIdx);


		m_storage[nextBlockAddr - 1] = m_storage[nextBlockAddr] = 0;


		block->setSize(blockSize + nextBlockSize);
		block->setFree();
		block->setNextBlockAddress(0);
		block->setPrevBlockAddress(0);
	}


	insert(blockAddr);
}

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::getNextAllocatedAddress(hkUint32 blockAddr) const
{
	const hkUint32 maxAddr	= m_storage.getSize() - MIN_BLOCK_SIZE;


	do
	{
		const Block* block = getFreeBlock(blockAddr);
		if ( block->isAllocated() )
		{
			while ( !(m_storage[blockAddr++] & END_BLOCK_FLAG) ) {}
		}
		else
		{

			const hkUint32 blockSize = block->getSize();
			blockAddr += blockSize;
		}
	} while ( (blockAddr < maxAddr) && getFreeBlock(blockAddr)->isFree() );

	return (blockAddr < maxAddr) ? blockAddr : (int)INVALID_BLOCK_ADDR;
}

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::getPrevAllocatedAddress(int blockAddr) const
{

	do
	{
		if ( isPrevPhysicalBlockFree((hkUint32)blockAddr) )
		{

			const hkUint32 prevBlockSize = getPrevFreePhysicalBlockSize(blockAddr);
			blockAddr -= prevBlockSize;
		}
		else
		{
			;
			;
			blockAddr -= 2;
			while ( !((blockAddr < INVALID_BLOCK_ADDR) || (m_storage[blockAddr] & END_BLOCK_FLAG)) )
			{
				blockAddr--;
			}
			;
			blockAddr++;
		}
	} while ( (blockAddr > INVALID_BLOCK_ADDR) && getFreeBlock(blockAddr)->isFree() );

	return blockAddr;
}

void (hkcdPlanarGeometryPrimitives::Collection<28>::* g_create)(int) = &hkcdPlanarGeometryPrimitives::Collection<28>::create;
