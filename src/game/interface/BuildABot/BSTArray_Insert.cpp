// Insert into a BSTArray at the position an iterator marks.
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

// A pair of a mod pointer and a byte.
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// A position in a BSTArray: the address of an element, or of the end of the buffer.
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator() {}
    BSTArrayIterator(const BSTArrayIterator& a_other) : m_pItem(a_other.m_pItem) {}
    explicit BSTArrayIterator(T* a_pItem) : m_pItem(a_pItem) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& a_other)
    {
        m_pItem = a_other.m_pItem;
        return *this;
    }

    T* m_pItem;
};

// The index of the element a_pItem points to, in the buffer a_pData.
template <class T>
inline unsigned int ItemIndexOf(const T* a_pItem, const T* a_pData)
{
    return static_cast<unsigned int>(a_pItem - a_pData);
}

typedef BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> ModTuple;

template <>
class BSTArray<ModTuple, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    bool Insert(unsigned int auiIndex, const ModTuple& aValue);
    BSTArrayIterator<ModTuple> Insert(BSTArrayIterator<ModTuple> aWhere, const ModTuple& aValue);

private:
    // The position one past the last element (a null iterator when the array is empty).
    BSTArrayIterator<ModTuple> end() const
    {
        if (size)
            return BSTArrayIterator<ModTuple>(static_cast<ModTuple*>(data) + size);
        return BSTArrayIterator<ModTuple>(0);
    }

    // The index of the element aIter marks.
    unsigned int GetIndex(BSTArrayIterator<ModTuple> aIter) const
    {
        return ItemIndexOf(aIter.m_pItem, static_cast<const ModTuple*>(data));
    }
};

// src: PC_PDB_2019 0x1409f5640
BSTArrayIterator<ModTuple> BSTArray<ModTuple, BSScrapArrayAllocator>::Insert(BSTArrayIterator<ModTuple> aWhere, const ModTuple& aValue)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    BSTArrayIterator<ModTuple> result;
    if (!Insert(uiIndex, aValue))
        result = end();
    else
        result = BSTArrayIterator<ModTuple>(static_cast<ModTuple*>(data) + uiIndex);
    return result;
}
