// hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::copy(const hkUint32*, int, int)
// src: PC_PDB_2019 0x1416e5d00 (function and parameter names)
// src: Havok 2013.2.0 SDK, Common/Base/Container/BitField/hkBitField.h, hkBitField.inl (hkBitFieldBase, hkBitFieldStorage, copy)
// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h, hkBitField.inl (every line used here reads the same)
#include "f4_common.h"
#include "hkPlanarPrelude.h"

template <class StorageType>
struct hkBitFieldStorage
{
public:
    __forceinline int getOffset() const { return 0; }

public:
    StorageType m_words;
    int m_numBits;
};

template <class StorageType>
class hkBitFieldBase
{
public:
    __forceinline int getNumWords() const;
    __forceinline int getOffset() const;
    __forceinline hkUint32* accessWords();
    void copy(const hkUint32* __restrict ptrOther, int otherOffset, int otherNumWords);

protected:
    StorageType m_storage;
};

template <class StorageType>
__forceinline int hkBitFieldBase<StorageType>::getNumWords() const
{
    return m_storage.getOffset() + m_storage.m_words.getSize();
}

template <class StorageType>
__forceinline int hkBitFieldBase<StorageType>::getOffset() const
{
    return m_storage.getOffset();
}

template <class StorageType>
__forceinline hkUint32* hkBitFieldBase<StorageType>::accessWords()
{
    return m_storage.m_words.begin();
}

template <>
void hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >::copy(
    const hkUint32* __restrict ptrOther, int otherOffset, int otherNumWords)
{
    // Start indices
    const int s0 = getOffset();
    const int s = hkMath::max2(s0, otherOffset);

    // End index
    const int e = hkMath::min2(getNumWords(), otherOffset + otherNumWords);
    const int len = e - s;

    // Copy
    hkUint32* __restrict wThis = &accessWords()[s - s0];
    const hkUint32* __restrict wOther = &ptrOther[s - otherOffset];
    hkString::memCpy4(wThis, wOther, len);
}
