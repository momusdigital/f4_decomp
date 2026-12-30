// Functions of Scaleform/gfx/GFx_MorphCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142321f90  Scaleform/kernel/sf_array.h:176
// src: PC_PDB_2019 0x142321f90
// Scaleform ArrayDataBase<Render::StrokeStyleType, AllocatorGH>::ResizeNoConstruct: shrinking destroys the dropped stroke styles
// (last first) and gives memory back once under half the capacity; growing past the capacity reserves 25% extra;
// then the size is set.

namespace Scaleform
{
namespace Render
{
class StrokeStyleRef
{
public:
    void Scaleform_RefCountImpl_Release();   // drops a reference (not bound to its name)
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Scaleform_RefCountImpl_Release();
    }

    C* pObject;
};

struct StrokeStyleType
{
    uint8_t unk00[0x18];
    Ptr<StrokeStyleRef> pFill;
    Ptr<StrokeStyleRef> pImage;
};
}

template <class T, int SID>
struct AllocatorGH
{
    static void DestructArray(T* p, unsigned __int64 count)
    {
        p += count - 1;
        for (unsigned __int64 i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    unsigned __int64 GetCapacity() const { return Capacity; }

    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

typedef Render::StrokeStyleType StrokeStyle;

template <>
void ArrayDataBase<StrokeStyle, AllocatorGH<StrokeStyle, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = Size;
    if (newSize < oldSize)
    {
        AllocatorGH<StrokeStyle, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
