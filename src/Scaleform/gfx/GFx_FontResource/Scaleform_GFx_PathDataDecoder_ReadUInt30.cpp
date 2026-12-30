#include "f4_common.h"

// src: PC_PDB_2019 0x142310110 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    template <int Id>
    class AllocatorBaseLH
    {
    };

    template <class T>
    class ConstructorPOD
    {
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

    // src: PDB 1.10.155 (base, members, ValueAt)
    template <class T, int Shift, int PoolGrowth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        // the element's page is the index's high bits, its slot the low bits
        T ValueAt(unsigned __int64 index) const { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

    private:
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

        template <class Container> class PathDataDecoder;

        // src: PDB 1.10.155 (base, member, ReadUInt30)
        template <>
        class PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > : public PathDataTypes
        {
        public:
            unsigned int ReadUInt30(unsigned int pos, unsigned int* v) const;

            const ArrayPagedLH_POD<unsigned char, 12, 256, 261>* Data;
        };

        // the first byte's low two bits give the count of extra bytes (0-3); its upper six bits are the value's
        // low bits and each extra byte adds eight more above them. Returns the bytes read.
        unsigned int PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::ReadUInt30(unsigned int pos,
                                                                                               unsigned int* v) const
        {
            unsigned int first = (unsigned char)Data->ValueAt(pos);
            switch (first & 3)
            {
            case 0:
                *v = first >> 2;
                return 1;

            case 1:
                first = first >> 2;
                *v = first | (Data->ValueAt(pos + 1) << 6);
                return 2;

            case 2:
                first = first >> 2;
                first = first | (Data->ValueAt(pos + 1) << 6);
                *v = first | (Data->ValueAt(pos + 2) << 14);
                return 3;
            }
            first = first >> 2;
            first = first | (Data->ValueAt(pos + 1) << 6);
            first = first | (Data->ValueAt(pos + 2) << 14);
            *v = first | (Data->ValueAt(pos + 3) << 22);
            return 4;
        }
    }
}
