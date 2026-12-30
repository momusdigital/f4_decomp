// Removing one element of a BSTArray without keeping the order, at the position an iterator marks.
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/BGSQuestObjective.h"
#include "types/BGSInstancedQuestObjective.h"



// A read-only position in a BSTArray: the address of an element, or of the end of the buffer.
// src: PC_PDB_2019 (base of BSTArrayIterator, size 8)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator() {}
    BSTArrayConstIterator(const BSTArrayConstIterator& a_other) : m_pItem(a_other.m_pItem) {}
    explicit BSTArrayConstIterator(T* a_pItem) : m_pItem(a_pItem) {}
    BSTArrayConstIterator& operator=(const BSTArrayConstIterator& a_other)
    {
        m_pItem = a_other.m_pItem;
        return *this;
    }

    T* m_pItem;
};

// A position in a BSTArray.
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator() {}
    explicit BSTArrayIterator(T* a_pItem) : BSTArrayConstIterator<T>(a_pItem) {}
};

// The index of the element a_pItem points to, in the buffer a_pData.
template <class T>
inline unsigned int ItemIndexOf(const T* a_pItem, const T* a_pData)
{
    return static_cast<unsigned int>(a_pItem - a_pData);
}

typedef BSTArrayIterator<BGSInstancedQuestObjective> ObjectiveIterator;

template <>
class BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ObjectiveIterator RemoveFast(ObjectiveIterator aWhere);

private:
    // The index of the element aIter marks.
    unsigned int GetIndex(ObjectiveIterator aIter) const
    {
        return ItemIndexOf(aIter.m_pItem, static_cast<const BGSInstancedQuestObjective*>(data));
    }
};

// Removes the element aWhere marks by moving the last element into its place; gives the iterator to the element now
// at that place (a null iterator when the array became empty).
// src: PC_PDB_2019 0x140ef4040
ObjectiveIterator BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::RemoveFast(ObjectiveIterator aWhere)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    const unsigned int uiCount = 1;
    BGSInstancedQuestObjective* const pWhere = static_cast<BGSInstancedQuestObjective*>(data) + uiIndex;
    const unsigned int uiRemaining = size - uiIndex - uiCount;
    const unsigned int uiMove = uiRemaining < uiCount ? uiRemaining : uiCount;
    // Q14: the place is kept as an offset into the buffer, taken after the move count (the order the game computes them in)
    const size_t uiOffset = reinterpret_cast<char*>(pWhere) - reinterpret_cast<char*>(data);
    MoveItems(data, uiIndex, size - uiMove, uiMove, sizeof(BGSInstancedQuestObjective));
    size -= uiCount;
    ObjectiveIterator result;
    if (!size)
        result = ObjectiveIterator(0);
    else
        result = ObjectiveIterator(reinterpret_cast<BGSInstancedQuestObjective*>(reinterpret_cast<char*>(data) + uiOffset));
    return result;
}
