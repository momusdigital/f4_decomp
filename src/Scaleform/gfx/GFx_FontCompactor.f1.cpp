// Functions of Scaleform/gfx/GFx_FontCompactor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x142423f10  Scaleform/kernel/sf_alg.h:171
namespace ns_Scaleform_Alg_QuickSortSliced_ArrayPagedPOD {
namespace Scaleform {
namespace Alg {
struct KerningPairType { uint64_t a; };

template <class T, int PageSh>
struct ArrayPaged {
    enum {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    T** Pages;

    T& operator[](size_t i) {
        return Pages[i >> PageShift][i & PageMask];
    }
};

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x142423f10
void QuickSortSliced(
    ArrayPaged<KerningPairType, 6>& arr,
    size_t start,
    size_t end,
    bool (*less)(const KerningPairType&, const KerningPairType&)) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return;
    }

    intptr_t stack[80];
    intptr_t* top = stack;
    intptr_t base = static_cast<intptr_t>(start);
    intptr_t limit = static_cast<intptr_t>(end);

    for (;;) {
        intptr_t len = limit - base;
        intptr_t i;
        intptr_t j;
        intptr_t pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i])) {
                Swap(arr[j], arr[i]);
            }
            if (less(arr[base], arr[i])) {
                Swap(arr[base], arr[i]);
            }
            if (less(arr[j], arr[base])) {
                Swap(arr[j], arr[base]);
            }

            for (;;) {
                do {
                    i++;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                } while (less(arr[base], arr[j]));

                if (i > j) {
                    break;
                }

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) {
                        break;
                    }
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace ns_Scaleform_Alg_QuickSortSliced_ArrayPagedPOD

// @f4 0x142425ea0  Scaleform/gfx/GFx_FontCompactor.cpp:386
namespace ns_Scaleform_GFx_FontCompactor_ComputePathHash {
extern "C" const unsigned char Scaleform_GFx_PathDataDecoder_Sizes_ArrayPagedLH_POD[];

namespace Scaleform {
template <class T, int PageShift, int PageTableIncrement, int Stat>
class ArrayPagedLH_POD {
public:
    const T& operator[](size_t index) const
    {
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }

private:
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    void* pHeap;
    T** Pages;
};

namespace GFx {
template <class Container>
class PathDataDecoder {
public:
    unsigned int ReadUInt30(unsigned int position, unsigned int* value) const;

    unsigned int ReadRawEdge(unsigned int position, unsigned char* output) const
    {
        unsigned char header = (*Data)[position++];
        *output++ = header;
        const unsigned int extraBytes = Scaleform_GFx_PathDataDecoder_Sizes_ArrayPagedLH_POD[header & 0xF];
        for (unsigned int i = 0; i < extraBytes; ++i)
            *output++ = (*Data)[position++];
        return extraBytes + 1;
    }

private:
    const Container* Data;
};

class FontCompactor {
public:
    unsigned long ComputePathHash(unsigned int position) const;

private:
    char fontState[0x18];
    PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261>> Decoder;
};

// src: PC_PDB_2019 0x142425ea0
unsigned long FontCompactor::ComputePathHash(unsigned int pos) const
{
    unsigned int size;
    unsigned long hash = 0;
    pos += Decoder.ReadUInt30(pos, &size);
    unsigned int edgeCount = size >> 1;
    while (edgeCount) {
        --edgeCount;
        unsigned char edge[16];
        const unsigned int edgeSize = Decoder.ReadRawEdge(pos, edge);
        pos += edgeSize;
        for (unsigned int i = 0; i < edgeSize; ++i)
            hash = (hash * 33) ^ edge[i];
    }
    return hash;
}
}
}
}   // namespace ns_Scaleform_GFx_FontCompactor_ComputePathHash

// @f4 0x142426c30  Scaleform/gfx/GFx_FontCompactor.cpp:352
namespace ns_Scaleform_GFx_FontCompactor_PathsEqual {
// src: PC_PDB_2019 0x142426c30 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    template <class T, int Id> class AllocatorPagedLH_POD;

    // src: PDB 1.10.155 (members, ValueAt)
    template <class T, int Shift, int Step, class Allocation>
    class ArrayPagedBase
    {
    public:
        T ValueAt(unsigned __int64 i) const { return Pages[i >> Shift][i & ((1 << Shift) - 1)]; }

        uint8_t unknown000[0x8];
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    template <class T, int Shift, int Step, int Id>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, Shift, Step, AllocatorPagedLH_POD<T, Id> >
    {
    };

    namespace GFx
    {
        extern const unsigned char Scaleform_GFx_PathDataDecoder_Sizes_ArrayPagedLH_POD[16];   // PathDataDecoder<...>::Sizes (src: PDB 1.10.155)

        // src: PDB 1.10.155 (member, ReadUInt30, ReadRawEdge)
        template <class Storage>
        class PathDataDecoder
        {
        public:
            unsigned int ReadUInt30(unsigned int pos, unsigned int* data) const;

            unsigned int ReadRawEdge(unsigned int pos, unsigned char* data) const
            {
                *data = Data->ValueAt(pos++);
                unsigned int count = Scaleform_GFx_PathDataDecoder_Sizes_ArrayPagedLH_POD[*data & 0xF];
                ++data;
                for (unsigned int i = 0; i < count; ++i)
                {
                    *data++ = Data->ValueAt(pos++);
                }
                return count + 1;
            }

            const Storage* Data;
        };

        // src: PDB 1.10.155 (members)
        class FontCompactor
        {
        public:
            bool PathsEqual(unsigned int pos, const FontCompactor& cmpPath, unsigned int cmpPos) const;

            uint8_t unknown000[0x18];
            PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Decoder;
        };

        bool FontCompactor::PathsEqual(unsigned int pos, const FontCompactor& cmpPath, unsigned int cmpPos) const
        {
            unsigned int size1, size2;
            unsigned int offset1 = pos + Decoder.ReadUInt30(pos, &size1);
            unsigned int offset2 = cmpPos + cmpPath.Decoder.ReadUInt30(cmpPos, &size2);
            if (size1 != size2)
            {
                return false;
            }

            unsigned char edge1[10];
            unsigned char edge2[10];
            unsigned int count = size1 >> 1;
            while (count--)
            {
                unsigned int length1 = Decoder.ReadRawEdge(offset1, edge1);
                unsigned int length2 = cmpPath.Decoder.ReadRawEdge(offset2, edge2);
                if (length1 != length2 || memcmp(edge1, edge2, length1) != 0)
                {
                    return false;
                }
                offset1 += length1;
                offset2 += length2;
            }
            return true;
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontCompactor_PathsEqual

// @f4 0x142429c40  Scaleform/gfx/GFx_FontCompactor.cpp:294
namespace ns_Scaleform_GFx_FontCompactor_navigateToEndGlyph {
extern "C" const unsigned char Scaleform_GFx_PathDataDecoder_Sizes_ArrayPagedLH_POD[];

namespace Scaleform {
template <class T, int PageShift = 12, int PageSize = 256, int Stat = 261>
class ArrayPagedLH_POD {
public:
    void* pad[4];
    T* const* Pages;
};

namespace GFx {
template <class Container>
class PathDataDecoder {
public:
    const Container* pData;

    unsigned int ReadUInt30(unsigned int pos, unsigned int* pval) const;

    struct EdgeReader {
        const Container* pData;
        const unsigned char* const* pages;
        EdgeReader(const Container* d) : pData(d), pages(d->Pages) {}

        unsigned char getByte(unsigned int p) const { return pages[p >> 12][p & 0xFFF]; }

        unsigned int ReadUInt15(unsigned int pos, unsigned int* pval) const {
            unsigned int t = (unsigned int)getByte(pos);
            if ((t & 1) == 0) { *pval = t >> 1; return 1; }
            t = (t >> 1);
            *pval = (unsigned int)(t | (unsigned int)((unsigned int)getByte(pos + 1) << 7));
            return 2;
        }

        unsigned int ReadSInt15(unsigned int pos, int* pval) const {
            int t = (int)(signed char)getByte(pos);
            if ((t & 1) == 0) { *pval = t >> 1; return 1; }
            t = (int)((t >> 1) & 0x7F);
            *pval = (int)(t | ((int)(signed char)getByte(pos + 1) << 7));
            return 2;
        }

        unsigned int ReadRawEdge(unsigned int pos, unsigned char* data) const {
            *data = getByte(pos++);
            unsigned int nb = Scaleform_GFx_PathDataDecoder_Sizes_ArrayPagedLH_POD[*data & 0xF];
            unsigned int i;
            ++data;
            for (i = 0; i < nb; i++) *data++ = getByte(pos++);
            return nb + 1;
        }
    };
};

class FontCompactor {
    void* pad[3];
    PathDataDecoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Decoder;
    unsigned int navigateToEndGlyph(unsigned int pos) const;
};
}
}

typedef Scaleform::GFx::PathDataDecoder<Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> > DecoderType;

// src: PC_PDB_2019 0x142429c40
unsigned int Scaleform::GFx::FontCompactor::navigateToEndGlyph(unsigned int pos) const {
    DecoderType::EdgeReader reader(Decoder.pData);
    int t1;
    unsigned int numContours;
    pos += reader.ReadSInt15(pos, &t1);
    pos += reader.ReadSInt15(pos, &t1);
    pos += reader.ReadSInt15(pos, &t1);
    pos += reader.ReadSInt15(pos, &t1);
    pos += reader.ReadUInt15(pos, &numContours);
    while (numContours) {
        --numContours;
        pos += reader.ReadSInt15(pos, &t1);
        pos += reader.ReadSInt15(pos, &t1);
        unsigned int numEdges;
        pos += Decoder.ReadUInt30(pos, &numEdges);
        if ((numEdges & 1) == 0) {
            unsigned int n = numEdges >> 1;
            unsigned char edge[10];
            while (n--) {
                pos += reader.ReadRawEdge(pos, edge);
            }
            if (numEdges) numEdges = n; else numEdges = n;
        }
    }
    return pos;
}
}   // namespace ns_Scaleform_GFx_FontCompactor_navigateToEndGlyph
