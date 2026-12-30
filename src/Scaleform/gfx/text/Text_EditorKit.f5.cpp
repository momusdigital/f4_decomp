// Functions of Scaleform/gfx/text/Text_EditorKit in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1423edb90  Scaleform/kernel/sf_range.h:882
namespace ns_Scaleform_RangeDataArray_ClearRange_Text_EditorKit {
namespace Scaleform {

struct ArrayDefaultPolicy {};


class Range
{
public:
    __int64             Index;
    unsigned __int64    Length;

    Range() : Index(0), Length(0) {}
    Range(__int64 index, unsigned __int64 length) : Index(index), Length(length) {}

    __int64 MoveIndex(__int64 delta)
    {
        delta = (delta > (__int64)Length) ? (__int64)Length : delta;
        Index += delta;
        Length = (unsigned __int64)(Length - delta);
        return Index;
    }
    __int64 MoveRange(__int64 delta) { Index += delta; return Index; }
    unsigned __int64 ShrinkRange(unsigned __int64 lengthDelta)
    {
        if (lengthDelta > Length)
            Length = 0;
        else
            Length -= lengthDelta;
        return Length;
    }
    __int64 NextIndex() const  { return Index + (__int64)Length; }
    __int64 LastIndex() const  { return Index + (__int64)Length - 1; }
    __int64 FirstIndex() const { return Index; }
    bool IsEmpty() const { return Length == 0; }

    bool Contains(__int64 index) const
    {
        return (index >= Index && index <= LastIndex());
    }
    bool Contains(const Range& r) const
    {
        return (r.Index >= Index && r.LastIndex() <= LastIndex());
    }
    int CompareTo(__int64 index) const
    {
        if (Contains(index))
            return 0;
        if (index < Index)
            return int(Index - index);
        else
            return int(LastIndex() - index);
    }
};

template <class T>
class RangeData : public Range
{
    T Data;
public:
    RangeData() {}
    RangeData(__int64 index, unsigned __int64 length, const T& data)
        : Range(index, length), Data(data) {}
    T& GetData() { return Data; }
    const T& GetData() const { return Data; }
    void SetData(const T& data) { Data = data; }
};

template <class T, int SID>
struct AllocatorLH
{
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void Destruct(T* p) { p->~T(); }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    T*                  Data;
    unsigned __int64    Size;
    SizePolicy          Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void Resize(unsigned __int64 newSize);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;
    typedef typename ArrayData::AllocatorType Allocator;

    ArrayData Data;

    unsigned __int64 GetSize() const { return Data.Size; }
    void Clear() { Data.Resize(0); }
    ValueType& operator[](unsigned __int64 index) { return Data.Data[index]; }
    const ValueType& operator[](unsigned __int64 index) const { return Data.Data[index]; }

    void RemoveAt(unsigned __int64 index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            Allocator::Destruct(Data.Data + index);
            memmove(Data.Data + index, Data.Data + index + 1,
                    sizeof(ValueType) * (Data.Size - 1 - index));
            --Data.Size;
        }
    }
    void InsertAt(unsigned __int64 index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            memmove(Data.Data + index + 1, Data.Data + index,
                    sizeof(ValueType) * (Data.Size - 1 - index));
        }
        Allocator::Construct(Data.Data + index, val);
    }
};

template <class T, int SID, class SizePolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > {};

template <class T, class Array>
class RangeDataArray
{
    unsigned __int64 FindNearestRangeIndex(__int64 index) const
    {
        if (Ranges.GetSize() == 0)
            return 0;
        unsigned __int64 lower = 0;
        unsigned __int64 upper = Ranges.GetSize() - 1;
        unsigned __int64 lowest = 0;
        unsigned __int64 mid = 0;
        while (lower < upper && upper != (unsigned __int64)-1)
        {
            mid = (lower + upper) >> 1;
            int cmpRes = Ranges[mid].CompareTo(index);
            if (cmpRes == 0)
                return mid;
            if (cmpRes < 0)
            {
                lowest = lower;
                lower = mid + 1;
            }
            else
                upper = mid - 1;
        }
        if (lower == upper && Ranges[lower].CompareTo(index) == 0)
            return lower;
        for (; lowest < upper; ++lowest)
        {
            if (Ranges[lowest + 1].CompareTo(index) >= 0)
                break;
        }
        return lowest;
    }
public:
    typedef RangeData<T> TypedRangeData;
    typedef Array RangeArrayType;

    RangeArrayType Ranges;

    unsigned __int64 Count() const { return Ranges.GetSize(); }
    TypedRangeData& operator[](unsigned __int64 position) { return Ranges[position]; }
    const TypedRangeData& operator[](unsigned __int64 position) const { return Ranges[position]; }

    class Iterator
    {
    public:
        RangeDataArray<T, Array>*   pArray;
        __int64                     Index;

        explicit Iterator(RangeDataArray<T, Array>& arr) : pArray(&arr), Index(0) {}
        Iterator(RangeDataArray<T, Array>& arr, bool)
            : pArray(&arr), Index(pArray->Count() - 1) {}

        void InsertBefore(const TypedRangeData& range) { pArray->Ranges.InsertAt(Index, range); }
        void InsertAfter(const TypedRangeData& range) { pArray->Ranges.InsertAt(Index + 1, range); }
        void Remove()
        {
            if (Index >= 0 && (unsigned __int64)Index < pArray->Count())
                pArray->Ranges.RemoveAt(Index);
        }
    public:
        Iterator(const Iterator& it) : pArray(it.pArray), Index(it.Index) {}
        Iterator() : pArray(0), Index(-1) {}

        Iterator& operator++()
        {
            if (Index < (__int64)pArray->Count())
                ++Index;
            return *this;
        }
        Iterator operator+(__int64 delta) const
        {
            Iterator it(*this);
            if (Index + delta < 0)
                it.Index = 0;
            else if ((unsigned __int64)(Index + delta) >= pArray->Count())
                it.Index = (__int64)pArray->Count() - 1;
            else
                it.Index += delta;
            return it;
        }
        TypedRangeData& operator*() { return (*pArray)[Index]; }
        TypedRangeData* operator->() { return &(*pArray)[Index]; }
        bool IsFinished() const
        {
            return Index < 0 || (unsigned __int64)Index >= pArray->Count();
        }
    };

    Iterator Begin() { return Iterator(*this); }
    Iterator GetIteratorByNearestIndex(__int64 index)
    {
        return Begin() + FindNearestRangeIndex(index);
    }
    void ClearRange(__int64 startPos, unsigned __int64 length);
};

// src: PC_PDB_2019 0x1423edb90
void RangeDataArray<void*, ArrayLH<RangeData<void*>, 2, ArrayDefaultPolicy> >::ClearRange(
    __int64 startPos, unsigned __int64 length)
{
    if (Count() == 0)
        return;

    Iterator it = GetIteratorByNearestIndex(startPos);
    if (length == (unsigned __int64)-1)
        length = 0x7fffffffffffffffLL - startPos;

    if (it->Contains(Range(startPos, length)))
    {
        if (it->Index == startPos)
        {
            it->MoveIndex((__int64)length);
            if (it->IsEmpty())
                it.Remove();
            else
                ++it;
        }
        else if (it->NextIndex() > startPos + (__int64)length)
        {
            TypedRangeData r = *it;
            it->ShrinkRange(it->NextIndex() - startPos);
            r.MoveIndex((__int64)(it->Length + length));
            ++it;
            it.InsertBefore(r);
            ++it;
        }
        else
        {
            it->ShrinkRange(length);
            ++it;
            ++it;
        }
    }
    else if (it->Contains(startPos))
    {
        it->ShrinkRange(it->NextIndex() - startPos);
        ++it;
        ++it;
    }
    // Q14: the game evaluates CompareTo here and both paths advance the iterator
    else if (it->CompareTo(startPos) > 0)
        ++it;
    else
        ++it;

    while (!it.IsFinished() && Range(startPos, length).Contains(*it))
        it.Remove();
    if (!it.IsFinished() && it->Contains(startPos + (__int64)length - 1))
        it->MoveIndex(startPos + (__int64)length - it->Index);
}

} // namespace Scaleform
}   // namespace ns_Scaleform_RangeDataArray_ClearRange_Text_EditorKit

// @f4 0x1423f0e00  Scaleform/kernel/sf_range.h:549
namespace ns_Scaleform_RangeDataArray_SetRange_ArrayLH {
// src: PC_PDB_2019 0x1423f0e00 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, ConstructArray, Destruct, DestructArray, CopyArrayForward, CopyArrayBackward): elements that may be moved
    // in memory, built and destroyed one by one
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* place) { ::new (place) T; }
        static void Construct(void* place, const T& original) { ::new (place) T(original); }

        static void ConstructArray(void* place, unsigned __int64 number)
        {
            T* next = static_cast<T*>(place);
            for (unsigned __int64 done = 0; done < number; ++done, ++next)
                Construct(next);
        }

        // destroys number elements, the last one first
        static void DestructArray(T* first, unsigned __int64 number)
        {
            T* last = first + (number - 1);
            for (unsigned __int64 done = 0; done < number; ++done)
            {
                last->~T();
                --last;
            }
        }

        static void Destruct(T* element) { element->~T(); }

        static void CopyArrayForward(T* to, const T* from, unsigned __int64 number) { memmove(to, from, number * sizeof(T)); }
        static void CopyArrayBackward(T* to, const T* from, unsigned __int64 number) { memmove(to, from, number * sizeof(T)); }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH : AllocatorBaseLH<Id>, ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void Resize(unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            if (newSize > previousSize)
                Allocation::ConstructArray(this->Data + previousSize, newSize - previousSize);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], InsertAt, Clear, RemoveAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        // grows the array by one, moves the elements from index on up by one and builds a copy of val at index
        void InsertAt(unsigned __int64 index, const T& val)
        {
            Data.Resize(Data.Size + 1);
            if (index < Data.Size - 1)
            {
                Allocation::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
            }
            Allocation::Construct(Data.Data + index, val);
        }

        void Clear() { Data.Resize(0); }

        // the last element leaves an empty array; otherwise the elements after index move down by one
        void RemoveAt(unsigned __int64 index)
        {
            if (Data.Size == 1)
            {
                Clear();
            }
            else
            {
                Allocation::Destruct(Data.Data + index);
                Allocation::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
                --Data.Size;
            }
        }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, copy constructor and the helpers named below)
    class Range
    {
    public:
        Range() : Index(0), Length(0) {}
        Range(const Range& original) { SetRange(original); }

        void SetRange(__int64 first, unsigned __int64 number)
        {
            Index = first;
            Length = number;
        }
        void SetRange(const Range& original) { SetRange(original.Index, original.Length); }

        // moves the start forward by up to the whole length; the end stays where it was
        __int64 MoveIndex(__int64 steps)
        {
            if (steps > __int64(Length))
                steps = __int64(Length);
            Index += steps;
            Length = unsigned __int64(Length - steps);
            return Index;
        }

        // shortens the range from its end, never below empty
        unsigned __int64 ShrinkRange(unsigned __int64 amount)
        {
            if (amount > Length)
                Length = 0;
            else
                Length -= amount;
            return Length;
        }

        unsigned __int64 ExpandRange(unsigned __int64 amount)
        {
            Length += amount;
            return Length;
        }

        __int64 NextIndex() const { return Index + Length; }
        __int64 LastIndex() const { return Index + Length - 1; }
        bool IsEmpty() const { return Length == 0; }

        bool Contains(__int64 where) const { return where >= Index && where <= LastIndex(); }
        bool Contains(const Range& inner) const { return inner.Index >= Index && inner.LastIndex() <= LastIndex(); }

        // zero inside the range, otherwise the distance to it: positive before it, negative after it
        int CompareTo(__int64 where) const
        {
            if (Contains(where))
                return 0;
            if (where < Index)
                return int(Index - where);
            else
                return int(LastIndex() - where);
        }

        __int64 Index;
        unsigned __int64 Length;
    };

    // src: PDB 1.10.155 (base, member, GetData, IsDataEqual)
    template <class T>
    class RangeData : public Range
    {
    public:
        RangeData() : Range() {}

        T& GetData() { return Data; }
        bool IsDataEqual(const T& compared) const { return Data == compared; }

    private:
        T Data;
    };

    template <class T, class ArrayType> class RangeDataArray;

    // src: PDB 1.10.155 (member, Count, FindNearestRangeIndex, SetRange, Iterator and its members)
    template <>
    class RangeDataArray<void*,
                         ArrayLH<RangeData<void* >, 2, ArrayDefaultPolicy> >
    {
        // binary search for the range holding index, else the last range that starts before it
        unsigned __int64 FindNearestRangeIndex(__int64 index) const
        {
            const unsigned __int64 total = Count();
            if (total == 0)
            {
                return 0;
            }

            unsigned __int64 low = 0;
            unsigned __int64 high = total - 1;
            unsigned __int64 best = 0;

            while (low < high && high != (unsigned __int64)-1)
            {
                unsigned __int64 mid = (low + high) / 2;
                int order = Ranges[mid].CompareTo(index);
                if (order == 0)
                {
                    return mid;
                }
                if (order < 0)
                {
                    best = low;
                    low = mid + 1;
                }
                else
                    high = mid - 1;
            }

            if (low == high && Ranges[low].CompareTo(index) == 0)
                return low;
            while (best < high && Ranges[best + 1].CompareTo(index) < 0)
                ++best;
            return best;
        }

    public:
        typedef RangeData<void* > RangeType;

        ArrayLH<RangeType, 2, ArrayDefaultPolicy> Ranges;

        unsigned __int64 Count() const { return Ranges.GetSize(); }
        RangeType& operator[](unsigned __int64 slot) { return Ranges[slot]; }

        void SetRange(const RangeType& range);

        // a position in the array: Index runs from -1 (before the first range) to Count() (past the last one)
        class Iterator
        {
            friend class RangeDataArray;

            RangeDataArray* pArray;
            __int64 Index;

            explicit Iterator(RangeDataArray& owner) : pArray(&owner), Index(0) {}

            void InsertBefore(const RangeType& range) { pArray->Ranges.InsertAt(Index, range); }
            void InsertAfter(const RangeType& range) { pArray->Ranges.InsertAt(Index + 1, range); }
            void Remove()
            {
                if (Index >= 0 && unsigned __int64(Index) < pArray->Count())
                    pArray->Ranges.RemoveAt(Index);
            }

        public:
            Iterator(const Iterator& original) : pArray(original.pArray), Index(original.Index) {}
            Iterator() : pArray(0), Index(-1) {}

            Iterator& operator++()
            {
                if (Index < __int64(pArray->Count()))
                    ++Index;
                return *this;
            }
            Iterator& operator--()
            {
                if (Index >= 0)
                    --Index;
                return *this;
            }
            RangeType& operator*() { return (*pArray)[Index]; }
            RangeType* operator->() { return &(*pArray)[Index]; }

            // clamped to the first and the last range
            Iterator operator+(__int64 offset) const
            {
                Iterator moved(*this);
                if (Index + offset < 0)
                    moved.Index = 0;
                else if (unsigned __int64(Index + offset) >= pArray->Count())
                    moved.Index = pArray->Count() - 1;
                else
                    moved.Index += offset;
                return moved;
            }

            bool IsFinished() const { return Index < 0 || unsigned __int64(Index) >= pArray->Count(); }
        };

        Iterator Begin() { return Iterator(*this); }
        Iterator GetIteratorByNearestIndex(__int64 index) { return Begin() + FindNearestRangeIndex(index); }
    };

    // Gives the positions range.Index to range.NextIndex() - 1 the data of range: the ranges it covers are dropped,
    // the ones it overlaps are cut back (the one it falls inside is split in two), and the new range is joined with a
    // neighbour that ends or starts at its edge and holds the same data.
    void RangeDataArray<void*,
                        ArrayLH<RangeData<void* >, 2, ArrayDefaultPolicy> >::
        SetRange(const RangeType& range)
    {
        if (Count() > 0)
        {
            Iterator it = GetIteratorByNearestIndex(range.Index);
            Iterator insertionPoint;

            if (it->Contains(range))
            {
                if (it->Index == range.Index)
                {
                    // same start: the old range keeps what follows the new one, or is replaced when nothing does
                    it->MoveIndex(range.Length);
                    if (it->IsEmpty())
                        *it = range;
                    else
                        it.InsertBefore(range);
                    insertionPoint = it;
                    ++it;
                }
                else if (it->NextIndex() > range.NextIndex())
                {
                    // strictly inside: the old range becomes a head and a tail around the new one
                    RangeType r = *it;
                    __int64 oldEnd = it->NextIndex();
                    it->ShrinkRange(oldEnd - range.Index);
                    r.MoveIndex(it->Length + range.Length);
                    it.InsertAfter(range);
                    ++it;
                    insertionPoint = it;
                    it.InsertAfter(r);
                    ++it;
                }
                else
                {
                    // same end: the old range keeps what precedes the new one
                    it->ShrinkRange(range.Length);
                    insertionPoint = ++it;
                    it.InsertBefore(range);
                    ++it;
                }
            }
            else if (it->Contains(range.Index))
            {
                // the new range starts inside this one and runs past its end
                it->ShrinkRange(it->NextIndex() - range.Index);
                insertionPoint = ++it;
                it.InsertBefore(range);
                ++it;
            }
            else
            {
                // the new range starts in a gap, before or after the nearest range
                if (it->CompareTo(range.Index) > 0)
                {
                    it.InsertBefore(range);
                    insertionPoint = it;
                }
                else
                {
                    it.InsertAfter(range);
                    insertionPoint = ++it;
                }
                ++it;
            }

            // drop every range the new one covers completely
            while (!it.IsFinished() && range.Contains(*it))
            {
                it.Remove();
            }
            // cut the start of the range the new one ends inside
            if (!it.IsFinished() && it->Contains(range.NextIndex() - 1))
            {
                it->MoveIndex(range.NextIndex() - it->Index);
            }

            // join with the range before: drop it when it was emptied, extend it when it ends here with the same data
            Iterator firstRangeIt = insertionPoint;
            --firstRangeIt;
            if (!firstRangeIt.IsFinished())
            {
                if (firstRangeIt->IsEmpty())
                {
                    --insertionPoint;
                    firstRangeIt.Remove();
                }
                else if (firstRangeIt->NextIndex() == range.Index && firstRangeIt->IsDataEqual(insertionPoint->GetData()))
                {
                    firstRangeIt->ExpandRange(range.Length);
                    insertionPoint.Remove();
                    insertionPoint = firstRangeIt;
                }
            }

            // the same with the range after
            Iterator nextIt = insertionPoint;
            ++nextIt;
            if (!nextIt.IsFinished())
            {
                if (nextIt->IsEmpty())
                    nextIt.Remove();
                else if (insertionPoint->NextIndex() == nextIt->Index && insertionPoint->IsDataEqual(nextIt->GetData()))
                {
                    insertionPoint->ExpandRange(nextIt->Length);
                    nextIt.Remove();
                }
            }
        }
        else
        {
            Begin().InsertBefore(range);
        }
    }
}
}   // namespace ns_Scaleform_RangeDataArray_SetRange_ArrayLH
