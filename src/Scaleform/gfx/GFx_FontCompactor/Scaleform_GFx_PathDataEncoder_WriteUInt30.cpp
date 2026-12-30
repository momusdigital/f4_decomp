#include "f4_common.h"

namespace Scaleform
{
typedef size_t UPInt;
typedef uint8_t UInt8;

template <int SID>
class AllocatorBaseLH
{
public:
    enum { StatId = SID };
};

template <class T>
class ConstructorPOD
{
public:
    static void Construct(void* p, const T& source) { *(T*)p = source; }
};

template <class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
};

template <class T, int SID>
struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T>
{
};

template <class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    enum PageConsts
    {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    void PushBack(const T& v)
    {
        UPInt pageIdx = Size >> PageShift;
        if (pageIdx >= NumPages)
            allocatePage(pageIdx);
        Allocator::Construct(Pages[pageIdx] + (Size & PageMask), v);
        ++Size;
    }

private:
    void allocatePage(UPInt nb);

    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

template <class T, int PageSh, int PtrPoolInc, int SID>
class ArrayPagedLH_POD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};

namespace GFx
{
template <class ContainerType>
class PathDataEncoder
{
public:
    PathDataEncoder(ContainerType& data) : Data(data) {}

    unsigned WriteUInt30(unsigned v);

private:
    ContainerType& Data;
};

// src: PC_PDB_2019 0x142428db0
template <class ContainerType>
unsigned PathDataEncoder<ContainerType>::WriteUInt30(unsigned v)
{
    if (v <= 0x3F) {
        Data.PushBack(UInt8(v << 2));
        return 1;
    }
    if (v <= 0x3FFF) {
        Data.PushBack(UInt8((v << 2) | 1));
        Data.PushBack(UInt8(v >> 6));
        return 2;
    }
    if (v <= 0x3FFFFF) {
        Data.PushBack(UInt8((v << 2) | 2));
        Data.PushBack(UInt8(v >> 6));
        Data.PushBack(UInt8(v >> 14));
        return 3;
    }
    Data.PushBack(UInt8((v << 2) | 3));
    Data.PushBack(UInt8(v >> 6));
    Data.PushBack(UInt8(v >> 14));
    Data.PushBack(UInt8(v >> 22));
    return 4;
}

template unsigned PathDataEncoder<ArrayPagedLH_POD<UInt8, 12, 256, 261> >::WriteUInt30(unsigned);

}  // namespace GFx
}  // namespace Scaleform
