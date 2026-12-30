// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one BGSObjectInstanceExtra::ForEachObjectModPropertyModAndRank defines; this is its call operator.
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>

// src: PDB 1.10.155 (class, member, method and enumerator names, layouts; the closure's member)

// Private stand-ins until include/ has the types.

namespace BSContainer
{
    // src: PDB 1.10.155 (enumerators)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace BGSMod
{
    namespace Attachment
    {
        // src: PDB 1.10.155 (member, QPriority)
        class Mod
        {
        public:
            char QPriority() const { return cPriority; }

            uint8_t unknown000[0xC5];
            char cPriority;  // C5
            uint8_t unknown0C6[0x2];
        };
    }
}

// BSScrapArrayAllocator::QBuffer, declared out of line by the shared header; the game inlines it here, and this is the
// body of its own copy (0x140036310)
inline const void* BSScrapArrayAllocator::QBuffer() const
{
    return data;
}

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, operator[], Insert and
// InsertUninitialized with their parameters); the inline members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // the allocator's QAllocSize, which the shared header does not declare yet
    unsigned int QAllocSize() const { return this->capacity; }

    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    bool Insert(unsigned int auiIndex, const T& arItem)
    {
        if (!InsertUninitialized(auiIndex))
            return false;
        new (static_cast<T*>(this->data) + auiIndex) T(arItem);
        return true;
    }

private:
    bool InsertUninitialized(unsigned int auiIndex)
    {
        return BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), this->data,
                                                 QAllocSize(), auiIndex, sizeof(T));
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (the closure's member in its order and kind, its call operator and parameter; the closure's name
// is ours): ForEachObjectModPropertyModAndRank's lambda, which keeps the priorities of the mods it is given, each
// once, in ascending order
struct ModPriorityCollector
{
    BSContainer::ForEachResult operator()(const BGSMod::Attachment::Mod& arMod, unsigned int) const;

    BSScrapArray<char>& priorityA;
};

// the index that marks a priority the array already holds (our name)
const unsigned int ALREADY_HELD = 0xFFFFFFFF;

BSContainer::ForEachResult ModPriorityCollector::operator()(const BGSMod::Attachment::Mod& arMod, unsigned int) const
{
    const char cPriority = arMod.QPriority();
    unsigned int uiIndex = 0;
    while (uiIndex < priorityA.size)
    {
        const char cExisting = priorityA[uiIndex];
        if (cExisting == cPriority)
        {
            uiIndex = ALREADY_HELD;
        }
        else if (cExisting > cPriority)
        {
            break;
        }
        else
        {
            ++uiIndex;
        }
    }
    if (uiIndex != ALREADY_HELD)
        priorityA.Insert(uiIndex, cPriority);
    return BSContainer::Continue;
}
