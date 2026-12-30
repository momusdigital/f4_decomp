#include "f4_common.h"

extern "C" void Scaleform_ArrayPagedBase_allocatePage_uchar(void* data, uint64_t pageIndex);

namespace Scaleform
{
    template<class T, int A, int B, int C> class ArrayPagedLH_POD
    {
    public:
        uint64_t unk00;
        uint64_t Size;
        uint64_t NumPages;
        uint64_t unk18;
        T** Pages;
    };

    namespace GFx
    {
        template<class DataType> class PathDataEncoder
        {
        public:
            DataType* Data;
            unsigned int WriteSInt15(int v);
        };
    }
}

typedef Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> PagedBytes;

unsigned int Scaleform::GFx::PathDataEncoder<PagedBytes>::WriteSInt15(int v)  // src: PC_PDB_2019 0x142428a90
{
    PagedBytes* data = this->Data;
    unsigned int result;

    if ((unsigned int)(v + 64) <= 0x7F)
    {
        uint64_t pageIndex = data->Size >> 12;
        unsigned char encoded = (unsigned char)(v << 1);
        if (pageIndex >= data->NumPages)
            Scaleform_ArrayPagedBase_allocatePage_uchar(data, pageIndex);
        data->Pages[pageIndex][data->Size & 0xFFF] = encoded;
        result = 1;
    }
    else
    {
        uint64_t pageIndex = data->Size >> 12;
        unsigned char first = (unsigned char)((v << 1) | 1);
        if (pageIndex >= data->NumPages)
            Scaleform_ArrayPagedBase_allocatePage_uchar(data, pageIndex);
        data->Pages[pageIndex][data->Size & 0xFFF] = first;
        int second = v >> 7;
        ++data->Size;

        data = this->Data;
        uint64_t nextIndex = data->Size >> 12;
        if (nextIndex >= data->NumPages)
            Scaleform_ArrayPagedBase_allocatePage_uchar(data, nextIndex);
        data->Pages[nextIndex][data->Size & 0xFFF] = (unsigned char)second;
        result = 2;
    }
    ++data->Size;
    return result;
}
