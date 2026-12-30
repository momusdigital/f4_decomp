#include "f4_common.h"
#include "hkPlanarPrelude.h"

template <class Array>
struct hkBitFieldStorage
{
    __forceinline hkBitFieldStorage(int startBit, int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits)
    {
        m_words.setSize((numBits + 31) >> 5);
    }
    int getOffset() const { return 0; }
    int getSize() const { return m_numBits; }

    Array m_words;
    int m_numBits;
};

template <class Storage>
class hkBitFieldBase
{
public:
    hkBitFieldBase(const hkBitFieldBase& other);

    int getStartBit() const { return 0; }
    int getSize() const { return m_storage.getSize(); }
    int getOffset() const { return m_storage.getOffset(); }
    int getNumWords() const { return m_storage.m_words.getSize(); }
    const hkUint32* getWords() const { return m_storage.m_words.begin(); }
    hkUint32* accessWords() { return m_storage.m_words.begin(); }

    __forceinline void copy(const hkUint32* __restrict ptrOther, int otherOffset, int otherNumWords)
    {
        const int s0 = getOffset();
        const int s = hkMath::max2(s0, otherOffset);
        const int e = hkMath::min2(getNumWords(), otherOffset + otherNumWords);
        const int len = e - s;
        hkUint32* __restrict wThis = &accessWords()[s - s0];
        const hkUint32* __restrict wOther = &ptrOther[s - otherOffset];
        hkString::memCpy4(wThis, wOther, len);
    }

    Storage m_storage;
};

typedef hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > hkBitFieldHeap;

// Copy constructor: same size as other, then copies its words.
// src: PC_PDB_2019 0x141db1540
template <>
hkBitFieldHeap::hkBitFieldBase(const hkBitFieldHeap& other)
    : m_storage(other.getStartBit(), other.getSize())
{
    copy(other.getWords(), other.getOffset(), other.getNumWords() - other.getOffset());
}
