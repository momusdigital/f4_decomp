#include "f4_common.h"

namespace Scaleform
{
    typedef size_t UPInt;

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void ConstructArray(void* p, UPInt count, const T* source)
        {
            memcpy(p, source, count * sizeof(T));
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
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

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x142080460
        void Append(const T other[], UPInt count)
        {
            if (count)
            {
                UPInt size = this->Size;
                BaseType::ResizeNoConstruct(this, size + count);
                Allocator::ConstructArray(this->Data + size, count, other);
            }
        }
    };

    template void ArrayData<unsigned __int64, AllocatorLH_POD<unsigned __int64, 338>, ArrayDefaultPolicy>::Append(const unsigned __int64 other[], UPInt count);
}
