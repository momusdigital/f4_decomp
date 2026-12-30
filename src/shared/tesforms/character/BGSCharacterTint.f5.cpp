// Functions of shared/tesforms/character/BGSCharacterTint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1402a6570  shared/tesforms/character/BGSCharacterTint.cpp:914
namespace ns_BGSCharacterTint_Template_Palette_RemoveNullColorValues {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T* operator->() const { return pItem; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap (the order is kept).
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    BSTArrayIterator<T> RemoveFastAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the element and returns an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
};

namespace BGSCharacterTint
{
    namespace Template
    {
        // src: PC_PDB_2019 (Palette: its color values at 0x30)
        class Palette
        {
        public:
            // src: PC_PDB_2019 (Palette::ColorValue, 24 bytes; the value at 0x8, name assumed)
            struct ColorValue
            {
                unsigned int uiColor;
                unsigned int uiPad04;
                float fValue;
                char cData0C[0xc];
            };

            virtual ~Palette();

            void RemoveNullColorValues();

            char cData08[0x28];
            BSTArray<ColorValue> ColorValues;   // 0x30
        };

        // Drops the color values whose value is zero.
        // src: PC_PDB_2019 0x1402a6570
        void Palette::RemoveNullColorValues()
        {
            ColorValues.ConditionalRemove([](const ColorValue& arValue, bool& rbRemove) -> BSContainer::ForEachResult
            {
                if (arValue.fValue == 0.0f)
                    rbRemove = true;
                return BSContainer::Continue;
            }, false);
        }
    }
}
}   // namespace ns_BGSCharacterTint_Template_Palette_RemoveNullColorValues

// @f4 0x1402a7e10  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_2cea112d {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T* operator->() const { return pItem; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap (the order is kept).
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    BSTArrayIterator<T> RemoveFastAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the element and returns an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
};

namespace BGSCharacterTint
{
    namespace Template
    {
        // src: PC_PDB_2019 (Palette)
        class Palette
        {
        public:
            // src: PC_PDB_2019 (Palette::ColorValue, 24 bytes; the value at 0x8, name assumed)
            struct ColorValue
            {
                unsigned int uiColor;
                unsigned int uiPad04;
                float fValue;
                char cData0C[0xc];
            };
        };
    }
}

typedef BGSCharacterTint::Template::Palette::ColorValue ColorValue;

// The lambda of Palette::RemoveNullColorValues: marks the color values whose value is zero.
class lambda_2cea112ddc37862d98df20efa6b09fc5
{
public:
    BSContainer::ForEachResult operator()(const ColorValue& arValue, bool& rbRemove) const
    {
        if (arValue.fValue == 0.0f)
            rbRemove = true;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1402a7e10
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<ColorValue>::ConditionalRemove<lambda_2cea112ddc37862d98df20efa6b09fc5>(
    const lambda_2cea112ddc37862d98df20efa6b09fc5& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_2cea112d
