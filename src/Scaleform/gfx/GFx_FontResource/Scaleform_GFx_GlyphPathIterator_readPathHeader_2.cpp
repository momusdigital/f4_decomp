#include "f4_common.h"

// src: PC_PDB_2019 0x142313ab0 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    template <class T, int Id>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (members, ValueAt)
    template <class T, class Allocation>
    class ArrayUnsafeBase
    {
    public:
        T ValueAt(unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id>
    class ArrayUnsafeLH_POD : public ArrayUnsafeBase<T, AllocatorLH_POD<T, Id> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (RangeType value)
        struct PathDataTypes
        {
            enum RangeType
            {
                MaxUInt7 = 0x7f
            };
        };

        // src: PDB 1.10.155 (base, member, ReadSInt15, ReadUInt30)
        template <class Container>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            // a 15-bit signed value in one byte (low bit clear) or two (low bit set)
            unsigned int ReadSInt15(unsigned int pos, int* result) const
            {
                int value = (signed char)Data->ValueAt(pos);
                if ((value & 1) == 0)
                {
                    *result = value >> 1;
                    return 1;
                }
                value = int((value >> 1) & MaxUInt7);
                *result = int(value | ((signed char)Data->ValueAt(pos + 1) << 7));
                return 2;
            }

            // a 30-bit value in one to four bytes; the low two bits of the first byte give the extra byte count
            unsigned int ReadUInt30(unsigned int pos, unsigned int* result) const
            {
                unsigned int value = (unsigned char)Data->ValueAt(pos);
                switch (value & 3)
                {
                case 0:
                    *result = value >> 2;
                    return 1;

                case 1:
                    value = value >> 2;
                    *result = value | (Data->ValueAt(pos + 1) << 6);
                    return 2;

                case 2:
                    value = value >> 2;
                    value = value | (Data->ValueAt(pos + 1) << 6);
                    *result = value | (Data->ValueAt(pos + 2) << 14);
                    return 3;
                }
                value = value >> 2;
                value = value | (Data->ValueAt(pos + 1) << 6);
                value = value | (Data->ValueAt(pos + 2) << 14);
                *result = value | (Data->ValueAt(pos + 3) << 22);
                return 4;
            }

            const Container* Data;
        };

        template <class Container> class GlyphPathIterator;

        // src: PDB 1.10.155 (members, readPathHeader)
        template <>
        class GlyphPathIterator<ArrayUnsafeLH_POD<unsigned char, 261> >
        {
        public:
            PathDataDecoder<ArrayUnsafeLH_POD<unsigned char, 261> > Data;
            unsigned int Pos;
            short XMin;
            short YMin;
            short XMax;
            short YMax;
            int MoveX;
            int MoveY;
            unsigned int NumContours;
            unsigned int NumEdges;
            unsigned int EdgePos;
            bool JumpToPos;

        private:
            void readPathHeader();
        };

        void GlyphPathIterator<ArrayUnsafeLH_POD<unsigned char, 261> >::readPathHeader()
        {
            if (NumContours)
            {
                Pos += Data.ReadSInt15(Pos, &MoveX);
                Pos += Data.ReadSInt15(Pos, &MoveY);
                Pos += Data.ReadUInt30(Pos, &NumEdges);

                EdgePos = Pos;
                JumpToPos = true;

                // an odd count refers to an earlier contour: its edges are read from there
                if (NumEdges & 1)
                {
                    EdgePos = NumEdges >> 1;
                    EdgePos += Data.ReadUInt30(EdgePos, &NumEdges);
                    JumpToPos = false;
                }
                NumEdges >>= 1;
            }
        }
    }
}
