#include "f4_common.h"

// src: PC_PDB_2019 0x1424276b0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
    };

    template <class T>
    class ConstructorPagedPOD : public ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorPagedLH_POD : AllocatorBaseLH<Id>, ConstructorPagedPOD<T>
    {
    };

    // src: PDB 1.10.155 (base, members, PushBack, acquireDataPtr, allocatePage)
    template <class T, int Shift, int PoolGrowth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        void PushBack(const T& value)
        {
            Allocation::Construct(acquireDataPtr(), value);
            ++Size;
        }

    private:
        // the slot for the next element, adding a page when the last one is full
        T* acquireDataPtr()
        {
            unsigned __int64 page = Size >> Shift;
            if (page >= NumPages)
            {
                allocatePage(page);
            }
            return Pages[page] + (Size & ((1 << Shift) - 1));
        }

        void allocatePage(unsigned __int64 page);

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Shift, int PoolGrowth, int Id>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, Shift, PoolGrowth, AllocatorPagedLH_POD<T, Id> >
    {
    };

    namespace GFx
    {
        struct PathDataTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteHLine)
        template <>
        class PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > : public PathDataTypes
        {
        public:
            unsigned int WriteHLine(int x);

            ArrayPagedLH_POD<unsigned char, 12, 256, 261>* Data;
        };

        unsigned int PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::WriteHLine(int x)
        {
            // a signed 12-bit offset fits the two-byte form (edge type 0), otherwise the three-byte form (type 1)
            if (x >= -2048 && x <= 2047)
            {
                Data->PushBack((unsigned char)(x << 4));
                Data->PushBack((unsigned char)(x >> 4));
                return 2;
            }
            Data->PushBack((unsigned char)((x << 4) | 1));
            Data->PushBack((unsigned char)(x >> 4));
            Data->PushBack((unsigned char)(x >> 12));
            return 3;
        }
    }
}
