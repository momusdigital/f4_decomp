// Functions of Scaleform/gfx/GFx_TextField in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142298af0  Scaleform/kernel/sf_range.h:549
// src: PC_PDB_2019 0x142298af0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0, member)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { ++RefCount; }
        void Release() const;
    };

    // src: PDB 1.10.155 (base)
    template <class Counter, int Id>
    class RefCountBaseStatImpl : public Counter
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Owner, int Id>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Id>
    {
    };

    // src: PDB 1.10.155 (member, constructors, destructor, operator==, operator=)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr(const Ptr& original)
        {
            if (original.pObject)
                original.pObject->AddRef();
            pObject = original.pObject;
        }

        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        bool operator==(const Ptr& compared) const { return pObject == compared.pObject; }

        const Ptr& operator=(const Ptr& original)
        {
            if (original.pObject)
                original.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = original.pObject;
            return *this;
        }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (base)
            class StyledText : public RefCountBaseNTS<StyledText, 74>
            {
            };
        }
    }

    namespace GFx
    {
        class TextField
        {
        public:
            class CSSHolderBase
            {
            public:
                // src: PDB 1.10.155 (members, constructor, operator==)
                struct UrlZone
                {
                    UrlZone() : HitCount(0), OverCount(0) {}

                    // the same saved format and the same counters
                    bool operator==(const UrlZone& compared) const
                    {
                        return SavedFmt == compared.SavedFmt && HitCount == compared.HitCount && OverCount == compared.OverCount;
                    }

                    Ptr<Render::Text::StyledText> SavedFmt;
                    unsigned int HitCount;
                    unsigned int OverCount;
                };
            };
        };
    }
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseGH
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
    struct AllocatorGH : AllocatorBaseGH<Id>, ConstructorMov<T>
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
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Id>, Sizing> >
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
    class RangeDataArray<GFx::TextField::CSSHolderBase::UrlZone,
                         Array<RangeData<GFx::TextField::CSSHolderBase::UrlZone>, 2, ArrayDefaultPolicy> >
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
        typedef RangeData<GFx::TextField::CSSHolderBase::UrlZone> RangeType;

        Array<RangeType, 2, ArrayDefaultPolicy> Ranges;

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
    void RangeDataArray<GFx::TextField::CSSHolderBase::UrlZone,
                        Array<RangeData<GFx::TextField::CSSHolderBase::UrlZone>, 2, ArrayDefaultPolicy> >::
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
            Iterator following = insertionPoint;
            ++following;
            if (!following.IsFinished())
            {
                if (following->IsEmpty())
                    following.Remove();
                else if (insertionPoint->NextIndex() == following->Index && insertionPoint->IsDataEqual(following->GetData()))
                {
                    insertionPoint->ExpandRange(following->Length);
                    following.Remove();
                }
            }
        }
        else
        {
            Begin().InsertBefore(range);
        }
    }
}
