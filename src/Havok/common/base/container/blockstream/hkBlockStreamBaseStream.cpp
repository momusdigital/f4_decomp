// Functions of Havok/common/base/container/blockstream/hkBlockStreamBaseStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/HashSlot.h"
#include "shared/hkBlockStreamBase.h"
#include "havok_base.h"
#include "types/hkBlockStreamAllocator.h"

// @f4 0x14175dab0  Havok/common/base/container/blockstream/hkBlockStreamBaseStream.cpp:23
namespace ns_hkBlockStreamBase_Stream_initBlockStream {
struct hkThreadLocalBlockStreamAllocator;
struct Stream;

struct hkThreadLocalBlockStreamAllocator
{
    uint8_t pad0[0x8];
    hkBlockStreamAllocator* m_blockStreamAllocator;
};

struct Stream
{
    void* m0;
    int m8;
    uint8_t padc[0xc];
    unsigned char m18;
    unsigned char m19;
    void initBlockStream(hkThreadLocalBlockStreamAllocator* apArg2, bool apArg3);
};

void hkBlockStreamBase_Stream_blockAlloc(Stream*, hkThreadLocalBlockStreamAllocator*, unsigned char);

void Stream::initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks)
{
    void* value = tlAllocator->m_blockStreamAllocator;
    m8 = 0;
    m0 = value;
    (&m18)[0] = 0;
    m19 = zeroNewBlocks;
    hkBlockStreamBase_Stream_blockAlloc(this, tlAllocator, zeroNewBlocks);
}
}   // namespace ns_hkBlockStreamBase_Stream_initBlockStream

// @f4 0x14175dae0  Havok/common/base/container/blockstream/hkBlockStreamBaseStream.cpp:38
extern void hkBlockStreamBase_Stream_clear(void);
extern void hkBlockStreamBase_Stream_blockAlloc(uint64_t, uint64_t);

void hkBlockStreamBase_Stream_reset(int64_t self,uint64_t tlAllocator)
{
  if (*(int *)(self + 0x28) != 0) {
    if (((*(int *)(self + 8) == 0) && (*(int *)(self + 0x28) == 1)) &&
       (*(char *)(self + 0x18) == '\0')) {
      return;
    }
    hkBlockStreamBase_Stream_clear();
  }
  hkBlockStreamBase_Stream_blockAlloc((uint64_t)(self), (uint64_t)(tlAllocator));
  return;
}

// @f4 0x14175db30  Havok/common/base/container/blockstream/hkBlockStreamBaseStream.cpp:54
namespace ns_hkBlockStreamBase_Stream_clear {
struct hkBlockStreamBase
{
    struct Block;
    class Stream;
};

class hkThreadLocalBlockStreamAllocator
{
public:
    void blockFreeBatch(hkBlockStreamBase::Block** blocks, int numBlocks);
};

class hkBlockStreamBase::Stream
{
public:
    void clear(hkThreadLocalBlockStreamAllocator* tlAllocator);

    char pad00[8];
    int m_numTotalElements;             // 0x08
    char pad0c[0x18 - 0x0c];
    bool m_partiallyFreed;              // 0x18
    char pad19[0x20 - 0x19];
    Block** m_blocksData;               // 0x20
    int m_blocksSize;                   // 0x28
};

// src: PC_PDB_2019 0x14175db30
void hkBlockStreamBase::Stream::clear(hkThreadLocalBlockStreamAllocator* tlAllocator)
{
    int numBlocks = m_blocksSize;
    if (m_partiallyFreed)
    {
        Block** src = m_blocksData;
        Block** dst = m_blocksData;
        for (int i = 0; i < numBlocks; i++, src++)
        {
            if (*src)
                *dst++ = *src;
        }
        m_partiallyFreed = false;
        numBlocks = (int)(dst - m_blocksData);
    }
    if (numBlocks != 0)
        tlAllocator->blockFreeBatch(m_blocksData, numBlocks);
    m_blocksSize = 0;
    m_numTotalElements = 0;
}
}   // namespace ns_hkBlockStreamBase_Stream_clear

// @f4 0x14175dba0  Havok/common/base/container/blockstream/hkBlockStreamBaseStream.cpp:86
namespace ns_hkBlockStreamBase_Stream_append {
extern "C" {
    extern unsigned char hkContainerHeapAllocator_s_alloc[];
    void hkBlockStreamBase_Stream_clear(void*, void*);
    void hkBlockStreamBase_Stream_blockAlloc(void*, void*);
    void hkArrayBase_hkBlockStreamBase_Block_insertAt(void*, void*, int, void*, int);
    void hkThreadLocalBlockStreamAllocator_blockFree(void*, void*, void*);
}

struct StreamBlock
{
    uint8_t pad0[0x4];
    int m_index;
    void* m_next;
};

struct Stream
{
    uint8_t pad0[0x8];
    int m_numTotalElements;
    uint8_t padc[0x14];
    void** m_blocks;
    int m_blocksSize;

    void append(void* __restrict tlAllocator, Stream* inStream);
};

void Stream::append(void* __restrict tlAllocator, Stream* inStream)
{
    if (inStream->m_numTotalElements == 0)
    {
        if (m_blocksSize == 0)
            hkBlockStreamBase_Stream_blockAlloc(this, tlAllocator);

        hkBlockStreamBase_Stream_clear(inStream, tlAllocator);
        return;
    }

    int blockIndex = m_blocksSize;
    if (blockIndex != 0)
    {
        if (m_numTotalElements == 0)
        {
            hkThreadLocalBlockStreamAllocator_blockFree(tlAllocator, m_blocks[0], inStream);
            m_blocksSize = 0;
        }
        else
        {
            ((StreamBlock*)m_blocks[blockIndex - 1])->m_next = inStream->m_blocks[0];
        }
    }

    int oldSize = m_blocksSize;
    hkArrayBase_hkBlockStreamBase_Block_insertAt(&m_blocks, hkContainerHeapAllocator_s_alloc, oldSize, inStream->m_blocks, inStream->m_blocksSize);
    inStream->m_blocksSize = 0;

    for (int i = oldSize; i < m_blocksSize; ++i)
        ((StreamBlock*)m_blocks[i])->m_index = i;

    int numElements = inStream->m_numTotalElements;
    m_numTotalElements += numElements;
    inStream->m_numTotalElements = 0;
}
}   // namespace ns_hkBlockStreamBase_Stream_append

// @f4 0x14175dca0  Havok/common/base/container/blockstream/hkBlockStreamBaseStream.cpp:132
__declspec(noalias) void hkBlockStreamBase_Stream_blockAlloc(__int64, __int64, __int64, __int64);

void hkBlockStreamBase_Stream_fixupConsumedBlocks(__int64 self, __int64 tlAllocator)
{
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    __int64 v1007;
    int v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    unsigned int v1014;
    __int64 v1015;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    v1004 = (__int64)((__int64)(tlAllocator));
    v1005 = (__int64)((__int64)(self));
    if ((unsigned char)*(unsigned char*)((char*)((__int64)(self)) + 24) != (unsigned char)0) {
        v1006 = (unsigned int)(*(int*)((char*)((__int64)(self)) + 40));
        v1007 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 32));
        std::atomic_signal_fence(std::memory_order_seq_cst); v1008 = (unsigned int)((unsigned int)0);
        v1009 = (unsigned int)((unsigned int)0);
        v1010 = (unsigned int)((unsigned int)0);
        v1011 = (__int64)(v1007);
        if ((int)(v1006) > (int)0) {
            v1012 = (unsigned int)(v1006);
            do {
                v1013 = (__int64)(*(__int64*)((char*)(v1007)));
                if (v1013 != (__int64)0) {
                    if (v1010 != (__int64)0) {
                        *(__int64*)((char*)(v1010) + 8) = (__int64)(v1013);
                    }
                    *(__int64*)((char*)(v1011)) = (__int64)(v1013);
                    v1014 = (unsigned int)(*(unsigned short*)((char*)(v1013)));
                    v1011 = (__int64)(v1011 + (__int64)8);
                    ((int*)((char*)(v1013) + 4))[0] = (int)(v1008);
                    v1010 = (__int64)(v1013);
                    v1009 = (unsigned int)(v1009 + v1014);
                    v1008 = (unsigned int)(v1008 + (unsigned int)1);
                }
                v1007 = (__int64)(v1007 + (__int64)8);
                v1012 = (__int64)(v1012 - (__int64)1);
            } while (v1012 != (__int64)0);
            if (v1010 != (__int64)0) {
                *(__int64*)((char*)(v1010) + 8) = (__int64)(v1012);
            }
        }
        v1015 = (__int64)(v1011 - (__int64)*(__int64*)((char*)(v1005) + 32));
        *(int*)((char*)(v1005) + 8) = (int)(v1009);
        v1017 = (__int64)(v1015 >> (unsigned char)3);
        *(int*)((char*)(v1005) + 40) = (int)((unsigned int)(v1017));
        if ((unsigned int)(v1017) == (unsigned int)0) {
            v1018 = (__int64)(v1004);
            v1019 = (__int64)(v1005);
            hkBlockStreamBase_Stream_blockAlloc((__int64)(v1019), (__int64)(v1018), (__int64)(v1017), (__int64)(v1007));
        }
        *(unsigned char*)((char*)(v1005) + 24) = (unsigned char)((unsigned char)0);
    }
    return;
}

// @f4 0x14175dd50  Havok/common/base/container/blockstream/hkBlockStreamBaseStream.cpp:180
namespace ns_hkBlockStreamBase_Stream_freeAllBlocksBeforeRange {
class hkThreadLocalBlockStreamAllocator;

struct hkBlockStreamBase
{
    struct Block
    {
        int m_unused;
        int m_numElements;      // 0x04
    };

    class Range
    {
    public:
        Block* m_startBlock;                // 0x00
    };

    class Stream
    {
    public:
        void freeAllBlocksBeforeRange(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, const Range* range);
        void fixupConsumedBlocks(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);

    protected:
        void freeBlockWithIndex(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Block* __restrict block, int blockIndex);

    public:
        char pad00[0x20];
        Block** m_blocks;                   // 0x20
    };
};

// src: PC_PDB_2019 0x14175dd50
void hkBlockStreamBase::Stream::freeAllBlocksBeforeRange(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, const Range* range)
{
    for (int i = 0; i < range->m_startBlock->m_numElements; ++i)
        freeBlockWithIndex(tlAllocator, m_blocks[i], i);
    fixupConsumedBlocks(tlAllocator);
}
}   // namespace ns_hkBlockStreamBase_Stream_freeAllBlocksBeforeRange

// @f4 0x14175dfb0  Havok/common/base/container/blockstream/hkBlockStreamBaseStream.cpp:239
namespace ns_hkBlockStreamBase_Stream_blockAlloc {
extern const __m128 g_vectorfConstants_2_m128_f32_0;

class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase
{
    struct Block
    {
        unsigned int m_numElementsAndBytesUsed;
        int m_blockIndexInStream;
        Block* m_next;
        hkBlockStreamAllocator* m_allocator;
        class Stream* m_blockStream;
        unsigned char m_data[4064];
    };

    class Stream
    {
    public:
        Block* blockAlloc(hkThreadLocalBlockStreamAllocator* tlAllocator);

        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
}

class hkThreadLocalBlockStreamAllocator
{
public:
    hkBlockStreamBase::Block* blockAlloc();
};

// src: PC_PDB_2019 0x14175dfb0
hkBlockStreamBase::Block* hkBlockStreamBase::Stream::blockAlloc(hkThreadLocalBlockStreamAllocator* tlAllocator)
{
    Block* block = tlAllocator->blockAlloc();
    if (m_zeroNewBlocks)
    {
        hkString::memClear128(block, sizeof(Block));
    }
    else
    {
        __m128 zero = g_vectorfConstants_2_m128_f32_0;
        reinterpret_cast<__m128*>(block)[0] = zero;
        reinterpret_cast<__m128*>(block)[1] = zero;
    }
    hkBlockStreamAllocator* alloc = m_allocator;
    int idx = m_blocks.getSize();
    block->m_allocator = alloc;
    block->m_blockIndexInStream = idx;
    m_blocks.pushBack(block);
    return block;
}
}   // namespace ns_hkBlockStreamBase_Stream_blockAlloc

// @f4 0x14175e040  Havok/common/base/container/blockstream/hkBlockStreamBaseStream.cpp:294
extern void hkThreadLocalBlockStreamAllocator_blockFree(uint64_t, uint64_t);

int64_t hkBlockStreamBase_Stream_popBack(int64_t self,uint64_t tlAllocator)
{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)(self + 0x20) + -0x10 + (int64_t)*(int *)(self + 0x28) * 8);
  hkThreadLocalBlockStreamAllocator_blockFree((uint64_t)(tlAllocator), (uint64_t)(*(uint64_t *)
                         (*(int64_t *)(self + 0x20) + -8 +
                         (int64_t)*(int *)(self + 0x28) * 8)));
  *(uint64_t *)(value1 + 8) = 0;
  *(int *)(self + 0x28) = *(int *)(self + 0x28) + -1;
  return value1;
}

// @f4 0x14175e090  Havok/common/base/container/blockstream/hkBlockStreamBaseStream.cpp:333
extern void hkThreadLocalBlockStreamAllocator_blockFree(uint64_t, uint64_t);

void hkBlockStreamBase_Stream_freeBlockWithIndex(int64_t self,uint64_t tlAllocator,uint64_t blockPpu,int index)
{
  *(uint64_t *)(*(int64_t *)(self + 0x20) + (int64_t)index * 8) = 0;
  *(uint8_t *)(self + 0x18) = 1;
  hkThreadLocalBlockStreamAllocator_blockFree((uint64_t)(tlAllocator), (uint64_t)(blockPpu));
  return;
}

// @f4 0x14175e0c0  Havok/common/base/container/array/hkArrayUtil.inl:10
namespace ns_hkArrayUtil_construct_hkBlockStreamBase_Block {

namespace hkTrait
{
    template <bool b> struct TraitBool {};
}

template <class T> struct TraitValue { enum { value = 0 }; };
template <> struct TraitValue<hkBlockStreamBase::Block*> { enum { value = 1 }; };

struct hkArrayUtil
{
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x14175e0c0
template void hkArrayUtil::construct<hkBlockStreamBase::Block*>(hkBlockStreamBase::Block** t, int n, hkTrait::TraitBool<true>);
}   // namespace ns_hkArrayUtil_construct_hkBlockStreamBase_Block

// @f4 0x14175e0d0  Havok/common/base/container/array/hkArrayUtil.inl:43
void hkArrayUtil_constructWithArray_hkBlockStreamBase_Block(uint64_t *t,int n,int64_t tcopy)
{
  uint64_t *value1;
  int64_t value2;

  value2 = (int64_t)n;
  if (0 < n) {
    value1 = t;
    do {
      *value1 = *(uint64_t *)((tcopy - (int64_t)t) + (int64_t)value1);
      value2 = value2 + -1;
      value1 = value1 + 1;
    } while (value2 != 0);
  }
  return;
}

// @f4 0x14175e100  Havok/common/base/container/array/hkArrayUtil.inl:24
namespace ns_hkArrayUtil_constructWithCopy_hkBlockStreamBase_Block {
// src: PC_PDB_2019 0x14175e100
// hkArrayUtil::constructWithCopy<hkBlockStreamBase::Block*>
// Copies one element value into each of the n slots.

namespace hkTrait
{

template <int N>
struct TraitBool
{
};

}   // namespace hkTrait


struct hkArrayUtil
{
	template <class T>
	static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>);
};

template <class T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>)
{
	for (int i = 0; i < n; ++i)
	{
		t[i] = tcopy;
	}
}

template void hkArrayUtil::constructWithCopy<hkBlockStreamBase::Block*>(hkBlockStreamBase::Block** t, int n, hkBlockStreamBase::Block* const& tcopy, hkTrait::TraitBool<1>);
}   // namespace ns_hkArrayUtil_constructWithCopy_hkBlockStreamBase_Block

// @f4 0x14175e130  Havok/common/base/container/array/hkarray.inl:13
namespace ns_hkArrayBase_hkBlockStreamBase_Block_operator_index_hkBlockStreamBaseStream {
struct PointerArray {
    void** data;
};

void** hkArrayBase_hkBlockStreamBase_Block_operator_index_hkBlockStreamBaseStream(const PointerArray* array, int i)
{
    return array->data + i;
}
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Block_operator_index_hkBlockStreamBaseStream

// @f4 0x14175e140  Havok/common/base/container/array/hkarray.inl:20
namespace ns_hkArrayBase_hkBlockStreamBase_Block_operator_index_hkBlockStreamBaseStream_2 {
struct PointerArray {
    void** data;
};

void** hkArrayBase_hkBlockStreamBase_Block_operator_index_hkBlockStreamBaseStream_2(const PointerArray* array, int i)
{
    return array->data + i;
}
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Block_operator_index_hkBlockStreamBaseStream_2

// @f4 0x14175e150  Havok/common/base/types/hkBaseTypes.h:883
namespace ns_hkPadSpu_hkBlockStreamAllocator_operator_cast_hkBlockStreamAllocator {
// src: PC_PDB_2019 0x14175e150  hkPadSpu<hkBlockStreamAllocator*>::operator hkBlockStreamAllocator*
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* hkPadSpu_hkBlockStreamAllocator_operator_cast_hkBlockStreamAllocator() const;
};

void* hkPadSpu::hkPadSpu_hkBlockStreamAllocator_operator_cast_hkBlockStreamAllocator() const
{
    return ptr;
}
}   // namespace ns_hkPadSpu_hkBlockStreamAllocator_operator_cast_hkBlockStreamAllocator

// @f4 0x14175e160  Havok/common/base/container/array/hkarray.inl:400
namespace ns_hkArrayBase_hkBlockStreamBase_Block_insertAt {
// src: PC_PDB_2019 0x14175e160
// hkArrayBase<hkBlockStreamBase::Block*>::_insertAt
// Inserts count elements at the given index through the splice path.



template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int index, T const* p, int numtoinsert)
{
	_spliceInto(alloc, index, 0, p, numtoinsert);
}

template void hkArrayBase<hkBlockStreamBase::Block*>::_insertAt(hkMemoryAllocator& alloc, int i, hkBlockStreamBase::Block* const* t, int count);
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Block_insertAt

// @f4 0x14175e180  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkBlockStreamBase_Block_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkBlockStreamBase { struct Block; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14175e180
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkBlockStreamBase::Block*>::_pushBack(hkMemoryAllocator& alloc, hkBlockStreamBase::Block* const& t);
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Block_pushBack

// @f4 0x14175e1d0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkBlockStreamBase_Block_reserve {
struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(LocalHashSlot* slot, void* key, LocalHashTable* table, int capacity, int mode);

LocalHashSlot* hkArrayBase_hkBlockStreamBase_Block_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Block_reserve

// @f4 0x14175e220  Havok/common/base/container/array/hkarray.inl:382
namespace ns_hkArrayBase_hkBlockStreamBase_Block_spliceInto {


namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x14175e220
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkBlockStreamBase {
struct Block;
}

template void hkArrayBase<hkBlockStreamBase::Block*>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkBlockStreamBase::Block* const* p, int numtoinsert);
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Block_spliceInto

// @f4 0x14175e350  Havok/common/base/container/array/hkarray.h:355
namespace ns_hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_insertAt {
// src: PC_PDB_2019 0x14175e350
// hkArray<hkBlockStreamBase::Block*, hkContainerHeapAllocator>::insertAt
// Inserts count elements at the given index through the array base's splice path.

class hkMemoryAllocator
{
};




// The engine's allocator instances.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T, class ALLOC>
class hkArray : public hkArrayBase<T>
{
public:
	void insertAt(int i, T const* t, int count);
};

template <class T, class ALLOC>
void hkArray<T, ALLOC>::insertAt(int i, T const* a, int numElems)
{
	_insertAt(hkContainerHeapAllocator_s_alloc, i, a, numElems);
}

template void hkArray<hkBlockStreamBase::Block*, hkContainerHeapAllocator>::insertAt(int i, hkBlockStreamBase::Block* const* t, int count);
}   // namespace ns_hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_insertAt

// @f4 0x14175e3c0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_pushBack

// @f4 0x14175e490  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_reserve(HashTable* table, HashSlot* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, &hkContainerHeapAllocator_s_alloc, (LocalHashTable*)table, size, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_reserve
