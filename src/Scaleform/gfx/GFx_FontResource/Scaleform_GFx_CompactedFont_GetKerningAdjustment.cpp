#include "f4_common.h"

// src: PC_PDB_2019 0x14230b8c0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (layout)
    template <class T, int Id>
    class AllocatorPagedLH_POD
    {
        uint8_t unknown000[0x8];
    };

    // src: PDB 1.10.155 (base, members, ValueAt)
    template <class T, int Shift, int Count, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        T ValueAt(unsigned __int64 index) const { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    template <class T, int Shift, int Count, int Id>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, Shift, Count, AllocatorPagedLH_POD<T, Id> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (base)
        struct PathDataTypes
        {
        };

        // src: PDB 1.10.155 (base, member, ReadUInt16fixlen, ReadSInt16fixlen)
        template <class Container>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            unsigned int ReadUInt16fixlen(unsigned int pos) const
            {
                return Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8);
            }

            int ReadSInt16fixlen(unsigned int pos) const
            {
                return short(Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8));
            }

            const Container* Data;
        };

        template <class Container> class CompactedFont;

        // src: PDB 1.10.155 (members, GetKerningAdjustment)
        template <>
        class CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >
        {
        public:
            float GetKerningAdjustment(unsigned int lastCode, unsigned int thisCode) const;

            uint8_t unknown000[0x10];
            const PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Decoder;
            unsigned int NumGlyphs;
            unsigned int GlyphInfoTablePos;
            unsigned int KerningTableSize;
            unsigned int KerningTablePos;
            uint8_t unknown028[0x30];
        };

        float CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::GetKerningAdjustment(
            unsigned int lastCode, unsigned int thisCode) const
        {
            // the kerning table is sorted by code pair; each record is two codes and a signed adjustment
            int high = (int)KerningTableSize - 1;
            int low = 0;
            while (low <= high)
            {
                int middle = (low + high) / 2;
                unsigned int pos = KerningTablePos + middle * (2 + 2 + 2);
                unsigned int first = Decoder.ReadUInt16fixlen(pos);
                unsigned int second = Decoder.ReadUInt16fixlen(pos + 2);
                if (first == lastCode && second == thisCode)
                {
                    return float(Decoder.ReadSInt16fixlen(pos + 4));
                }

                bool before = (lastCode != first) ? (lastCode < first) : (thisCode < second);
                if (before)
                {
                    high = middle - 1;
                }
                else
                {
                    low = middle + 1;
                }
            }
            return 0;
        }
    }
}
