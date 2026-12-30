// Functions of Scaleform/render/Render_Tessellator in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14236f680  Scaleform/kernel/sf_alg.h:171
namespace ns_Scaleform_Alg_QuickSortSliced_uint_16_CmpScanbeams {
namespace Scaleform {
namespace Alg {

struct VertexType {
    float x;
    float y;
};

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
    const T& operator[](size_t i) const {
        return Pages[i >> PageShift][i & PageMask];
    }
};

struct CmpScanbeams {
    const ArrayPaged<VertexType, 4>& Vertices;
    bool operator()(uint32_t a, uint32_t b) const {
        return Vertices[a].y < Vertices[b].y;
    }
};

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x14236f680
void QuickSortSliced(
    ArrayPaged<uint32_t, 4>& arr,
    size_t start,
    size_t end,
    CmpScanbeams less) {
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
}   // namespace ns_Scaleform_Alg_QuickSortSliced_uint_16_CmpScanbeams

// @f4 0x14236fb90  Scaleform/kernel/sf_alg.h:171
namespace ns_Scaleform_Alg_QuickSortSliced_OuterEdgeType {
namespace Scaleform {
namespace Alg {
struct OuterEdgeType { uint64_t a, b; };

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

// src: PC_PDB_2019 0x14236fb90
void QuickSortSliced(
    ArrayPaged<OuterEdgeType, 4>& arr,
    size_t start,
    size_t end,
    bool (*less)(const OuterEdgeType&, const OuterEdgeType&)) {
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
}   // namespace ns_Scaleform_Alg_QuickSortSliced_OuterEdgeType

// @f4 0x142370070  Scaleform/kernel/sf_alg.h:171
namespace ns_Scaleform_Alg_QuickSortSliced_StrokerEdgeType {
namespace Scaleform {
namespace Alg {
struct StrokerEdgeType { uint64_t a; };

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

// src: PC_PDB_2019 0x142370070
void QuickSortSliced(
    ArrayPaged<StrokerEdgeType, 4>& arr,
    size_t start,
    size_t end,
    bool (*less)(const StrokerEdgeType&, const StrokerEdgeType&)) {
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
}   // namespace ns_Scaleform_Alg_QuickSortSliced_StrokerEdgeType

// @f4 0x1423704e0  Scaleform/kernel/sf_alg.h:171
namespace ns_Scaleform_Alg_QuickSortSliced_TmpEdgeAAType {
namespace Scaleform {
namespace Alg {
struct TmpEdgeAAType { uint64_t a, b, c; };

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

// src: PC_PDB_2019 0x1423704e0
void QuickSortSliced(
    ArrayPaged<TmpEdgeAAType, 3>& arr,
    size_t start,
    size_t end,
    bool (*less)(const TmpEdgeAAType&, const TmpEdgeAAType&)) {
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
}   // namespace ns_Scaleform_Alg_QuickSortSliced_TmpEdgeAAType

// @f4 0x142370a70  Scaleform/kernel/sf_alg.h:171
namespace ns_Scaleform_Alg_QuickSortSliced_ArrayUnsafe_MonoChainType {
namespace Scaleform {
namespace Alg {
struct MonoChainType;
struct ArrayUnsafe_Mono {
    uint64_t unk00;
    uint64_t unk08;
    MonoChainType** Data;
    MonoChainType*& operator[](size_t i) { return Data[i]; }
};

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x142370a70
void QuickSortSliced(
    ArrayUnsafe_Mono& arr,
    size_t start,
    size_t end,
    bool (*less)(const MonoChainType*, const MonoChainType*)) {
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
}   // namespace ns_Scaleform_Alg_QuickSortSliced_ArrayUnsafe_MonoChainType

// @f4 0x142370cf0  Scaleform/kernel/sf_alg.h:171
namespace ns_Scaleform_Alg_QuickSortSliced_ArrayJagged {
// src: PC_PDB_2019 0x142370cf0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members)
        struct TessVertex
        {
            float x;
            float y;
            unsigned int Idx;
            unsigned short Styles[2];
            unsigned short Flags;
            unsigned short Mesh;
        };

        // src: PDB 1.10.155 (members, operator[]): pages of 1 << Shift elements
        template <class T, unsigned int Shift, unsigned int PoolGrowth>
        class ArrayPaged
        {
        public:
            const T& operator[](unsigned __int64 index) const { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (ArrayAdaptor: members, operator[]): a view of one paged array of the set
        template <class T, unsigned int PageSh, unsigned int PtrPoolInc>
        class ArrayJagged
        {
        public:
            class ArrayAdaptor
            {
            public:
                const T& operator[](unsigned __int64 index) const
                {
                    return Pages[index >> PageSh][index & ((1 << PageSh) - 1)];
                }
                T& operator[](unsigned __int64 index) { return Pages[index >> PageSh][index & ((1 << PageSh) - 1)]; }

            private:
                unsigned __int64 Size;
                T** Pages;
            };
        };

        // src: PDB 1.10.155 (TriangleType, CmpVer1: members, methods)
        class Tessellator
        {
        public:
            struct MonoVertexType;

            // a triangle by its vertex pointers while tessellating, by its vertex indices afterwards
            struct TriangleType
            {
                union
                {
                    struct
                    {
                        MonoVertexType* v1;
                        MonoVertexType* v2;
                        MonoVertexType* v3;
                    } m;
                    struct
                    {
                        unsigned int v1;
                        unsigned int v2;
                        unsigned int v3;
                    } t;
                } d;
            };

            // orders triangles by their first vertex: by y, then by x
            struct CmpVer1
            {
                const ArrayPaged<TessVertex, 4, 16>& Ver;

                bool operator()(const TriangleType& first, const TriangleType& second) const
                {
                    const TessVertex& firstVertex = Ver[first.d.t.v1];
                    const TessVertex& secondVertex = Ver[second.d.t.v1];
                    if (firstVertex.y != secondVertex.y)
                        return firstVertex.y < secondVertex.y;
                    return firstVertex.x < secondVertex.x;
                }

            private:
                void operator=(CmpVer1&);
            };
        };
    }

    namespace Alg
    {
        // src: PDB 1.10.155 (Swap and its parameters)
        template <typename T>
        inline void Swap(T& a, T& b)
        {
            T saved(a);
            a = b;
            b = saved;
        }

        template <class Array, class Less>
        void QuickSortSliced(Array& arr, unsigned __int64 start, unsigned __int64 end, Less less);

        // Sorts arr[start, end) with less: quicksort on a range stack (the middle element as pivot, the smaller part
        // first, the larger pushed), insertion sort below the threshold.
        template <>
        void QuickSortSliced<Render::ArrayJagged<Render::Tessellator::TriangleType, 4, 16>::ArrayAdaptor,
                             Render::Tessellator::CmpVer1>(
            Render::ArrayJagged<Render::Tessellator::TriangleType, 4, 16>::ArrayAdaptor& arr, unsigned __int64 start,
            unsigned __int64 end, Render::Tessellator::CmpVer1 less)
        {
            // src: PDB 1.10.155 (enumerator)
            enum
            {
                Threshold = 9
            };

            if (end - start < 2)
                return;

            __int64 stack[80];
            __int64* stackTop = stack;
            __int64 low = (__int64)start;
            __int64 high = (__int64)end;

            for (;;)
            {
                __int64 count = high - low;
                __int64 left, right, middle;

                if (count > Threshold)
                {
                    middle = low + count / 2;
                    Swap(arr[low], arr[middle]);

                    left = low + 1;
                    right = high - 1;

                    // order arr[left] <= arr[low] <= arr[right]
                    if (less(arr[right], arr[left]))
                        Swap(arr[right], arr[left]);
                    if (less(arr[low], arr[left]))
                        Swap(arr[low], arr[left]);
                    if (less(arr[right], arr[low]))
                        Swap(arr[right], arr[low]);

                    for (;;)
                    {
                        do
                            left++;
                        while (less(arr[left], arr[low]));
                        do
                            right--;
                        while (less(arr[low], arr[right]));

                        if (left > right)
                            break;

                        Swap(arr[left], arr[right]);
                    }

                    Swap(arr[low], arr[right]);

                    // push the larger part, go on with the smaller
                    if (right - low > high - left)
                    {
                        stackTop[0] = low;
                        stackTop[1] = right;
                        low = left;
                    }
                    else
                    {
                        stackTop[0] = left;
                        stackTop[1] = high;
                        high = right;
                    }
                    stackTop += 2;
                }
                else
                {
                    // a short range: insertion sort
                    right = low;
                    left = right + 1;

                    for (; left < high; right = left, left++)
                    {
                        for (; less(arr[right + 1], arr[right]); right--)
                        {
                            Swap(arr[right + 1], arr[right]);
                            if (right == low)
                                break;
                        }
                    }
                    if (stackTop > stack)
                    {
                        stackTop -= 2;
                        low = stackTop[0];
                        high = stackTop[1];
                    }
                    else
                    {
                        break;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Alg_QuickSortSliced_ArrayJagged

// @f4 0x1423822a0  Scaleform/render/Render_Tessellator.cpp:1524
namespace ns_Scaleform_Render_Tessellator_sweepScanbeam {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp, Tessellator::sweepScanbeam
// src: PC_PDB_2019 0x1423822a0

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned short UInt16;
typedef short SInt16;

namespace Render {

typedef float CoordType;
const CoordType MinCoord = -1e30f;

class LinearHeap;

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void Clear()
    {
        Size = 0;
    }

    void PopBack()
    {
        if(Size) --Size;
    }

    void CutAt(UPInt size)
    {
        if(size < Size) Size = size;
    }

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    const T& Back() const
    {
        return (*this)[Size - 1];
    }

    T& Back()
    {
        return (*this)[Size - 1];
    }

private:
    ArrayPaged(const ArrayPaged<T,PageSh,PtrPoolInc>& v);
    const ArrayPaged<T,PageSh,PtrPoolInc>& operator = (const ArrayPaged<T,PageSh,PtrPoolInc>& v);

    void allocPage(UPInt nb);

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
    UInt16    Mesh;
};

class TessBase
{
public:
    virtual ~TessBase();
};

class Tessellator : public TessBase
{
public:
    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
        MonoVertexType* next;
    };

private:
    enum EdgeFlags_e
    {
        EndChainFlag    = 1 << 1,
        VisibleChain    = 1 << 2,
        EventFlag       = 1 << 3,
        HasIntersection = 1 << 4
    };

    enum ChainFlagAtScanline_e
    {
        ChainContinuesAtScanline = 1,
        ChainStartsAtScanline    = 2,
        ChainEndsAtScanline      = 3
    };

    enum
    {
        LeftFlag    = 0x80000000U,
        VisitedFlag = 0x40000000U
    };

    static inline unsigned verIdx(unsigned v)        { return v & 0x0FFFFFFF; }

    struct MonoChainType
    {
        unsigned    edge;
        unsigned    end;
        CoordType   ySort;
        CoordType   xb;
        CoordType   xt;

        SInt16      dir;
        UInt16      flags;

        UInt16      leftStyle;
        UInt16      rightStyle;
        UInt16      leftBelow;
        UInt16      leftAbove;
        UInt16      rightBelow;
        UInt16      rightAbove;

        unsigned    posIntr;
        unsigned    posScan;
    };

    struct BaseLineType
    {
        CoordType y;
        unsigned  styleLeft;
        unsigned  vertexLeft;
        unsigned  vertexRight;
        unsigned  firstChain;
        unsigned  numChains;
        unsigned  leftAbove;
    };

    struct MonotoneType
    {
        MonoVertexType* start;
        union
        {
            struct
            {
                unsigned    lastIdx;
                unsigned    prevIdx1;
                unsigned    prevIdx2;
            } m;
            struct
            {
                unsigned    startTriangle;
                unsigned    numTriangles;
                unsigned    meshIdx;
            } t;
        }               d;
        unsigned        style;
        BaseLineType*   lowerBase;
    };

    struct ScanChainType
    {
        MonoChainType*  chain;
        MonotoneType*   monotone;
        unsigned        vertex;
    };

    struct PendingEndType
    {
        unsigned      vertex;
        MonotoneType* monotone;
    };

    typedef ArrayPaged<TessVertex, 4, 16>      MeshVertexArray;
    typedef ArrayPaged<PendingEndType, 4, 4>   PendingEndArray;
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<ScanChainType, 4, 8>    ScanChainArray;

    unsigned addEventVertex(const MonoChainType* mc, CoordType yb, bool enforceFlag);
    void addPendingEnd(ScanChainType* dst, ScanChainType* pending, CoordType y);
    unsigned lastMonoVertex(const MonotoneType* m) const;
    void removeLastMonoVertex(MonotoneType* m);

    static void resetMonotone(MonotoneType* m, unsigned style);
    MonotoneType* startMonotone(unsigned style);
    void startMonotone(ScanChainType* chain, unsigned vertex);
    void replaceMonotone(ScanChainType* chain, unsigned style);
    void replaceMonotone(PendingEndType* pe, unsigned style);

    static int pendingMonotoneStyle(const PendingEndType* pe)
    {
        return pe->monotone ? pe->monotone->style : 0;
    }

    static int startingMonotoneStyle(const ScanChainType* chain)
    {
        return chain->chain->rightAbove;
    }

    void connectStartingToPending(ScanChainType* chain, BaseLineType* upperBase);
    void connectStartingToLeft   (ScanChainType* chain, BaseLineType* upperBase, unsigned targetVertex);
    void connectStartingToRight  (ScanChainType* chain, BaseLineType* upperBase, unsigned targetVertex);
    void connectPendingToLeft    (ScanChainType* chain, unsigned targetVertex);
    void connectPendingToRight   (ScanChainType* chain, unsigned targetVertex);
    void connectStarting         (ScanChainType* chain, BaseLineType* upperBase);

    void growMonotone(MonotoneType* m, unsigned vertex);
    void growMonotone(MonotoneType* m, unsigned left, unsigned right);
    void growMonotone(ScanChainType* chain, unsigned vertex);

    unsigned nextChainInBundle(unsigned below, unsigned above, unsigned vertex) const;
    void     sweepScanbeam(const ChainPtrArray& aet, CoordType yb);

    char                                        Pad0[0x210 - 8];
    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;

    ScanChainArray                              ChainsBelow;
    ScanChainArray                              ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    PendingEndArray                             PendingEnds;
    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    MeshVertexArray                             MeshVertices;
};

// The functions below up to connectStarting are the library bodies that precede
// sweepScanbeam in Render_Tessellator.cpp (lines 843-1488); connectStarting and its
// callees are called out of line by the target.

// SF_INLINE in the library (Render_Tessellator.cpp line 843)
__forceinline void Tessellator::resetMonotone(MonotoneType* m, unsigned style)
{
    m->start            =  0;
    m->d.m.lastIdx   = ~0U;
    m->d.m.prevIdx1  = ~0U;
    m->d.m.prevIdx2  = ~0U;
    m->style            =  style;
    m->lowerBase        =  0;
}

// SF_INLINE in the library (Render_Tessellator.cpp line 854; SF_INLINE is __forceinline, Kernel/SF_Types.h line 388)
__forceinline void Tessellator::growMonotone(MonotoneType* m, unsigned vertex)
{
    MonoVertexType mv;
    mv.next   = 0;
    mv.srcVer = vertex;
    mv.aaVer  = vertex;
    if(m->start == 0)
    {
        MonoVertices.PushBack(mv);
        m->start    = &MonoVertices.Back();
        m->d.m.prevIdx2 = ~0U;
        m->d.m.prevIdx1 = ~0U;
        m->d.m.lastIdx  = (unsigned)MonoVertices.GetSize() - 1;
    }
    else
    {
        MonoVertexType& last = MonoVertices[m->d.m.lastIdx];
        if(last.srcVer != vertex)
        {
            MonoVertices.PushBack(mv);
            last.next   = &MonoVertices.Back();
            m->d.m.prevIdx2 = m->d.m.prevIdx1;
            m->d.m.prevIdx1 = m->d.m.lastIdx;
            m->d.m.lastIdx  = (unsigned)MonoVertices.GetSize() - 1;
        }
    }
}


// SF_INLINE in the library (Render_Tessellator.cpp line 886)
__forceinline unsigned Tessellator::lastMonoVertex(const MonotoneType* m) const
{
    return (m->d.m.lastIdx == ~0U) ? ~0U : MonoVertices[m->d.m.lastIdx].srcVer;
}

void Tessellator::removeLastMonoVertex(MonotoneType* m)
{
    if(m->d.m.lastIdx != ~0U)
    {
        if(m->d.m.lastIdx == (unsigned)MonoVertices.GetSize() - 1)
        {
            MonoVertices.PopBack();
        }
        m->d.m.lastIdx  = m->d.m.prevIdx1;
        m->d.m.prevIdx1 = m->d.m.prevIdx2;
        m->d.m.prevIdx2 = ~0U;
        if(m->d.m.lastIdx == ~0U)
        {
            m->start = 0;
        }
        else
        {
            MonoVertices[m->d.m.lastIdx].next = 0;
        }
    }
}

// SF_INLINE in the library (Render_Tessellator.cpp line 917)
__forceinline void Tessellator::growMonotone(MonotoneType* m, unsigned left, unsigned right)
{
    if(left  != ~0U) growMonotone(m, left  |  LeftFlag);
    if(right != ~0U) growMonotone(m, right & ~LeftFlag);
}

// SF_INLINE in the library (Render_Tessellator.cpp line 925)
__forceinline void Tessellator::growMonotone(ScanChainType* scan, unsigned vertex)
{
    if(scan && scan->monotone)
    {
        MonotoneType* m = scan->monotone;
        if(m->lowerBase)
        {
            if(m->lowerBase->y == MeshVertices[verIdx(vertex)].y)
            {
                m->lowerBase->vertexRight = verIdx(vertex);
            }
            else
            {
                if(vertex & LeftFlag) connectPendingToLeft (scan, vertex);
                else                  connectPendingToRight(scan, vertex);
            }
        }
        else
        {
            growMonotone(m, vertex);
        }
    }
}


Tessellator::MonotoneType* Tessellator::startMonotone(unsigned style)
{
    MonotoneType m;
    resetMonotone(&m, style);
    Monotones.PushBack(m);
    return &Monotones.Back();
}

void Tessellator::replaceMonotone(ScanChainType* scan, unsigned style)
{
    if(style)
    {
        if(scan->monotone == 0)
        {
            scan->monotone = startMonotone(style);
            return;
        }
        if(scan->monotone->style == style ||
           scan->monotone->start == 0)
        {
            scan->monotone->style = style;
            return;
        }
        MonotoneType* monotone = startMonotone(style);
        *monotone = *scan->monotone;
        resetMonotone(scan->monotone, style);
    }
}

//-----------------------------------------------------------------------
void Tessellator::replaceMonotone(PendingEndType* pe, unsigned style)
{
    if(style)
    {
        if(pe->monotone == 0)
        {
            pe->monotone = startMonotone(style);
            return;
        }
        if(pe->monotone->style == style ||
           pe->monotone->start == 0)
        {
            pe->monotone->style = style;
            return;
        }
        MonotoneType* monotone = startMonotone(style);
        *monotone = *pe->monotone;
        resetMonotone(pe->monotone, style);
    }
}

template<class ElementsArray> struct TessBaseLineIterator
{
    typedef typename ElementsArray::ValueType ScanChainType;

    template<class BaseLineType>
    TessBaseLineIterator(ElementsArray& e,
                         BaseLineType* bl,
                         ScanChainType* scanLeft) :
        Elements(e),
        Index(bl->firstChain),
        Num(bl->numChains),
        VertexRightmost(bl->vertexRight),
        Chain(scanLeft),
        VertexLeft(bl->vertexLeft),
        VertexRight(e[bl->firstChain].vertex),
        Style(bl->styleLeft),
        FlagFirst(true)
    {}

    template<class StyleFunction> bool Next(StyleFunction style)
    {
        FlagFirst = false;
        if(Num)
        {
            --Num;
            VertexLeft  = VertexRight;
            Chain       = &Elements[Index++];
            VertexRight = Num ? Elements[Index].vertex : VertexRightmost;
            Style       = style(Chain);
            return true;
        }
        return false;
    }

    bool IsFirst() const { return FlagFirst; }
    bool IsLast()  const { return Num == 0; }

    ElementsArray& Elements;
    unsigned       Index;
    unsigned       Num;
    unsigned       VertexRightmost;
    ScanChainType* Chain;
    unsigned       VertexLeft;
    unsigned       VertexRight;
    unsigned       Style;
    bool           FlagFirst;

private:
    void operator = (const TessBaseLineIterator<ElementsArray>&);
};

void Tessellator::connectStartingToLeft(ScanChainType* scan,
                                        BaseLineType* upperBase,
                                        unsigned targetVertex)
{
    ScanChainType* leftAbove = (upperBase->leftAbove == ~0U) ?
                                scan :
                               &ChainsAbove[upperBase->leftAbove];

    TessBaseLineIterator<ScanChainArray> it(ChainsAbove, upperBase, scan);
    unsigned styleBelow = scan->monotone->style;
    MonotoneType* monotone = startMonotone(0);
    *monotone = *scan->monotone;
    resetMonotone(scan->monotone, styleBelow);

    do
    {
        if(!it.IsLast())
        {
            if(it.VertexLeft != it.VertexRight)
            {
                replaceMonotone(it.Chain, styleBelow);
                growMonotone(it.Chain->monotone, targetVertex, targetVertex);
                growMonotone(it.Chain->monotone, it.VertexLeft, it.VertexRight);
            }
        }
        else
        {
            it.Chain->monotone = monotone;
            growMonotone(it.Chain->monotone, it.VertexLeft, it.VertexRight);
        }
        if(it.Style != styleBelow || it.Chain->monotone == 0)
        {
            if(!it.Style)
            {
                it.Chain->monotone = 0;
            }
            else
            {
                if(it.IsFirst())
                {
                    it.Chain = leftAbove;
                }
                replaceMonotone(it.Chain, it.Style);
                growMonotone(it.Chain->monotone, it.VertexLeft, it.VertexRight);
            }
        }
    }
    while(it.Next(startingMonotoneStyle));
    upperBase->numChains = 0;
}

//-----------------------------------------------------------------------
void Tessellator::connectStartingToRight(ScanChainType* scan,
                                         BaseLineType* upperBase,
                                         unsigned targetVertex)
{
    ScanChainType* leftAbove = (upperBase->leftAbove == ~0U) ?
                                scan :
                               &ChainsAbove[upperBase->leftAbove];

    TessBaseLineIterator<ScanChainArray> it(ChainsAbove, upperBase, scan);
    unsigned styleBelow = scan->monotone->style;

    do
    {
        if(it.IsFirst())
        {
            growMonotone(it.Chain->monotone, it.VertexLeft, it.VertexRight);
        }
        else
        {
            if(it.VertexLeft != it.VertexRight)
            {
                replaceMonotone(it.Chain, styleBelow);
                growMonotone(it.Chain->monotone, targetVertex, targetVertex);
                growMonotone(it.Chain->monotone, it.VertexLeft, it.VertexRight);
            }
        }
        if(it.Style != styleBelow || it.Chain->monotone == 0)
        {
            if(!it.Style)
            {
                it.Chain->monotone = 0;
            }
            else
            {
                if(it.IsFirst())
                {
                    it.Chain = leftAbove;
                }
                replaceMonotone(it.Chain, it.Style);
                growMonotone(it.Chain->monotone, it.VertexLeft, it.VertexRight);
            }
        }
    }
    while(it.Next(startingMonotoneStyle));
    upperBase->numChains = 0;
}

//-----------------------------------------------------------------------
void Tessellator::connectStartingToPending(ScanChainType* scan,
                                           BaseLineType* upperBase)
{
    BaseLineType* lowerBase = scan->monotone->lowerBase;
    unsigned styleBetween = scan->monotone->style;

    scan->monotone->lowerBase = 0;

    PendingEndType scanLeft;
    scanLeft.vertex   = lowerBase->vertexLeft;
    scanLeft.monotone = scan->monotone;

    TessBaseLineIterator<PendingEndArray> itLower(PendingEnds, lowerBase, &scanLeft);
    TessBaseLineIterator<ScanChainArray>  itUpper(ChainsAbove, upperBase, scan);
    unsigned lowerTarget = ~0U;
    unsigned stopNum = itLower.Num < itUpper.Num;

    for(;;)
    {
        bool invalid =
            (itLower.VertexLeft == itLower.VertexRight &&
            (itUpper.VertexLeft == ~0U || itUpper.VertexRight == ~0U)) ||
            (itUpper.VertexLeft == itUpper.VertexRight &&
            (itLower.VertexLeft == ~0U || itLower.VertexRight == ~0U));

        if(!invalid &&
           (itLower.VertexLeft != itLower.VertexRight ||
            itUpper.VertexLeft != itUpper.VertexRight))
        {
            if(itLower.Style != styleBetween)
            {
                replaceMonotone(itLower.Chain, styleBetween);
                growMonotone(itLower.Chain->monotone,
                             itLower.VertexLeft,
                             itLower.VertexRight);
            }
            growMonotone(itLower.Chain->monotone,
                         itUpper.VertexLeft,
                         itUpper.VertexRight);
            itUpper.Chain->monotone = itLower.Chain->monotone;
        }
        if(itUpper.Style != styleBetween || itUpper.Chain->monotone == 0)
        {
            if(!itUpper.Style)
            {
                itUpper.Chain->monotone = 0;
            }
            else
            {
                replaceMonotone(itUpper.Chain, itUpper.Style);
                growMonotone(itUpper.Chain->monotone,
                             itUpper.VertexLeft,
                             itUpper.VertexRight);
            }
        }
        if(itLower.Num == stopNum)
        {
            lowerTarget = itLower.VertexLeft;
            if(itLower.VertexRight != ~0U)
            {
                lowerTarget = itLower.VertexRight;
            }
            break;
        }
        itLower.Next(pendingMonotoneStyle);
        itUpper.Next(startingMonotoneStyle);
    }

    if(itUpper.Num && lowerTarget != ~0U)
    {
        MonotoneType* monotone = 0;
        itLower.Next(pendingMonotoneStyle);
        itUpper.Next(startingMonotoneStyle);

        if(itLower.Chain->monotone &&
           itLower.Chain->monotone->style == styleBetween)
        {
            monotone = startMonotone(styleBetween);
            *monotone = *itLower.Chain->monotone;
            resetMonotone(itLower.Chain->monotone, styleBetween);
        }

        do
        {
            if(itUpper.IsLast())
            {
                itUpper.Chain->monotone = monotone;
                if(itUpper.Chain->monotone == 0)
                {
                    itUpper.Chain->monotone = startMonotone(styleBetween);
                    growMonotone(itUpper.Chain->monotone,
                                 itLower.VertexLeft,
                                 itLower.VertexRight);
                }
                growMonotone(itUpper.Chain->monotone,
                             itUpper.VertexLeft,
                             itUpper.VertexRight);
            }
            else
            {
                if(itUpper.VertexLeft != itUpper.VertexRight)
                {
                    replaceMonotone(itUpper.Chain, styleBetween);
                    growMonotone(itUpper.Chain->monotone, lowerTarget, lowerTarget);
                    growMonotone(itUpper.Chain->monotone,
                                 itUpper.VertexLeft,
                                 itUpper.VertexRight);
                }
            }
            if(itUpper.Style != styleBetween || itUpper.Chain->monotone == 0)
            {
                if(!itUpper.Style)
                {
                    itUpper.Chain->monotone = 0;
                }
                else
                {
                    replaceMonotone(itUpper.Chain, itUpper.Style);
                    growMonotone(itUpper.Chain->monotone,
                                 itUpper.VertexLeft,
                                 itUpper.VertexRight);
                }
            }
        }
        while(itUpper.Next(startingMonotoneStyle));
    }

    if(lowerBase == &BaseLines.Back())
    {
        PendingEnds.CutAt(lowerBase->firstChain);
        BaseLines.PopBack();
    }
    upperBase->numChains = 0;
}

//-----------------------------------------------------------------------
void Tessellator::connectStarting(ScanChainType* scan,
                                  BaseLineType* upperBase)
{
    if(scan && scan->monotone)
    {
        unsigned i;
        unsigned targetVertex = lastMonoVertex(scan->monotone);

        // Retrieve the latest vertex below yb, removing vertices
        // from the monotone vertex list. There can be at most
        // two vertices that lie on the current scan line.
        //--------------------
        upperBase->vertexLeft  = ~0U;
        upperBase->vertexRight = ~0U;
        for(i = 0; i < 2; i++)
        {
            if(targetVertex == ~0U ||
               MeshVertices[verIdx(targetVertex)].y < upperBase->y)
            {
                break;
            }
            if(targetVertex & LeftFlag)
            {
                upperBase->vertexLeft  = verIdx(targetVertex);
            }
            else
            {
                upperBase->vertexRight = targetVertex;
            }
            removeLastMonoVertex(scan->monotone);
            targetVertex = lastMonoVertex(scan->monotone);
        }

        if(scan->monotone->lowerBase)
        {
            connectStartingToPending(scan, upperBase);
            return;
        }

        if(targetVertex == ~0U)
        {
            // This should never happen but may, in some cases of broken
            // data integrity. It means that there is no vertex to connect
            // with the starting chains. In this case we just restore
            // one of the retrieved vertices and continue processing.
            // Most probably degenerate monotones will appear (no harm).
            //--------------------
            if(upperBase->vertexRight != ~0U)
            {
                targetVertex = upperBase->vertexRight;
                upperBase->vertexRight = ~0U;
                growMonotone(scan->monotone, targetVertex);
            }
            else
            if(upperBase->vertexLeft != ~0U)
            {
                targetVertex = upperBase->vertexLeft;
                upperBase->vertexLeft = ~0U;
                growMonotone(scan->monotone, targetVertex);
            }
        }

        if(targetVertex & LeftFlag)
        {
            connectStartingToLeft(scan, upperBase, verIdx(targetVertex));
        }
        else
        {
            connectStartingToRight(scan, upperBase, targetVertex);
        }
    }
    upperBase->numChains = 0;
}

// SF_INLINE in the library (Render_Tessellator.cpp line 1498)
__forceinline unsigned
Tessellator::nextChainInBundle(unsigned below, unsigned above, unsigned vertex) const
{
    const ScanChainType* thisBelow = 0;
    const ScanChainType* thisAbove = 0;
    if(below < ChainsBelow.GetSize()) thisBelow = &ChainsBelow[below];
    if(above < ChainsAbove.GetSize()) thisAbove = &ChainsAbove[above];
    if(thisBelow &&
       thisAbove &&
       thisBelow->vertex == thisAbove->vertex)
    {
        return 0;
    }
    if(thisAbove && thisAbove->vertex == vertex)
    {
        return ChainStartsAtScanline;
    }
    if(thisBelow && thisBelow->vertex == vertex)
    {
        return ChainEndsAtScanline;
    }
    return 0;
}

void Tessellator::sweepScanbeam(const ChainPtrArray& aet, CoordType yb)
{
    UPInt i;
    MonoChainType* mc;

    LastX = MinCoord;
    ChainsAbove.Clear();
    for(i = 0; i < aet.GetSize(); ++i)
    {
        mc = aet[i];
        mc->posScan = (unsigned)i;
        if(mc->flags & VisibleChain)
        {
            ScanChainType scan;
            scan.chain    =  mc;
            scan.monotone =  0;
            scan.vertex   = ~0U;
            ChainsAbove.PushBack(scan);
        }
    }

    unsigned below = 0;
    unsigned above = 0;
    unsigned prevAbove = ~0U;
    unsigned vertex;

    ScanChainType* thisBelow;
    ScanChainType* thisAbove;
    ScanChainType* leftBelow = 0;
    ScanChainType* leftAbove = 0;
    BaseLineType   upperBase;

    upperBase.y         = yb;
    upperBase.numChains =  0;

    for(;;)
    {
        if(below < ChainsBelow.GetSize() && above < ChainsAbove.GetSize())
        {
            thisBelow = &ChainsBelow[below];
            thisAbove = &ChainsAbove[above];
            if(thisAbove->chain->posScan == thisBelow->chain->posScan)
            {
                thisBelow->vertex =
                thisAbove->vertex = addEventVertex(thisAbove->chain, yb, false);
                ++below;
                ++above;
            }
            else
            if(thisAbove->chain->posScan < thisBelow->chain->posScan)
            {
                thisAbove->vertex = addEventVertex(thisAbove->chain, yb, true);
                ++above;
            }
            else
            {
                thisBelow->vertex = addEventVertex(thisBelow->chain, yb, true);
                ++below;
            }
        }
        else
        if(above < ChainsAbove.GetSize())
        {
            thisAbove = &ChainsAbove[above];
            thisAbove->vertex = addEventVertex(thisAbove->chain, yb, true);
            ++above;
        }
        else
        if(below < ChainsBelow.GetSize())
        {
            thisBelow = &ChainsBelow[below];
            thisBelow->vertex = addEventVertex(thisBelow->chain, yb, true);
            ++below;
        }
        else
        {
            break;
        }
    }


    below = 0;
    above = 0;
    for(;;)
    {
        if(below < ChainsBelow.GetSize() && above < ChainsAbove.GetSize())
        {
            thisBelow = &ChainsBelow[below];
            thisAbove = &ChainsAbove[above];

            // Define the processing branch
            //----------------
            unsigned chainFlag = ChainContinuesAtScanline;
            if(thisBelow->vertex != thisAbove->vertex)
            {
                chainFlag =
                   (thisAbove->chain->posScan  <
                    thisBelow->chain->posScan) ?
                        ChainStartsAtScanline : ChainEndsAtScanline;
            }

            switch(chainFlag)
            {
            case ChainContinuesAtScanline:              // Above  |
                                                        // Below  | continue chain
                vertex = thisBelow->vertex;
                if(vertex != ~0U)
                {
                    // Vertex at the continuing chain exists.
                    // Grow the monotone polygon on the left of the chain.
                    // Most probably it is the same monotone, but may be
                    // a different one in case of intersecting with a
                    // horizontal edge. In case the monotone polygon is the
                    // same, function growMonotone() will filter out the latest
                    // vertex.
                    //------------------
                    growMonotone(leftBelow, vertex);
                    growMonotone(leftAbove, vertex);

                    // If the upper base line contains starting chains,
                    // connect them with the latest visible vertex.
                    //------------------
                    if(upperBase.numChains)
                    {
                        connectStarting(leftBelow, &upperBase);
                    }

                    // Process a bundle, eliminating all degenerate cases.
                    //------------------
                    while((chainFlag = nextChainInBundle(below+1, above+1, vertex)) != 0)
                    {
                        if(chainFlag == ChainStartsAtScanline)
                        {
                            leftAbove = thisAbove;
                            thisAbove = &ChainsAbove[++above];
                            startMonotone(leftAbove, vertex | LeftFlag);
                            growMonotone(leftAbove, vertex);
                        }
                        else
                        {
                            leftBelow = thisBelow;
                            thisBelow = &ChainsBelow[++below];
                            growMonotone(leftBelow, vertex | LeftFlag);
                            growMonotone(leftBelow, vertex);
                        }
                    }

                    // Grow the monotone polygon on the right of the chain
                    // and if the style does not change, grow the polygon
                    // on the left and transfer it from thisBelow to thisAbove.
                    // In case the monotone polygon is the same function
                    // growMonotone() will filter out the latest vertex,
                    // but it is necessary for correct processing of some
                    // degenerate cases.
                    //---------------------
                    growMonotone(thisBelow, vertex | LeftFlag);
                    if(thisBelow->chain->rightBelow == thisAbove->chain->rightAbove)
                    {
                        growMonotone(leftAbove, vertex);
                        thisAbove->monotone = thisBelow->monotone;
                    }
                    else
                    {
                        // If the style changes start new monotone polygon.
                        //---------------------
                        startMonotone(thisAbove, vertex | LeftFlag);
                    }
                }
                else
                {
                    // The chain does not have a vertex at this scan-beam,
                    // but it is still necessary to check for the starting chains
                    // in this trapezoid. If there are any, connect them.
                    // Also, transfer the monotone polygon from thisBelow to
                    // thisAbove.
                    //--------------------
                    if(upperBase.numChains)
                    {
                        connectStarting(leftBelow, &upperBase);
                    }
                    thisAbove->monotone = thisBelow->monotone;
                }

                prevAbove = above;
                leftBelow = thisBelow;
                leftAbove = thisAbove;
                ++below;
                ++above;
                break;

            case ChainStartsAtScanline:                 // Above  |
                                                        // Below    | start chain (split)
                if(leftBelow &&
                   leftBelow->monotone &&
                   leftBelow->monotone->style)
                {
                    if(upperBase.numChains)
                    {
                        ++upperBase.numChains;
                    }
                    else
                    {
                        upperBase.styleLeft  = thisAbove->chain->leftAbove;
                        upperBase.firstChain = above;
                        upperBase.numChains  = 1;
                        upperBase.leftAbove  = prevAbove;
                    }
                    if(leftAbove &&
                       leftAbove->monotone &&
                       leftAbove->monotone->lowerBase &&
                       leftAbove->monotone->lowerBase->y == yb)
                    {
                        leftAbove->monotone->lowerBase->vertexRight = thisAbove->vertex;
                    }
                }
                else
                {
                    growMonotone(leftAbove, thisAbove->vertex);
                    startMonotone(thisAbove, thisAbove->vertex | LeftFlag);
                }
                leftAbove = thisAbove;
                ++above;
                break;

            case ChainEndsAtScanline:                   // Above    |
                                                        // Below  |   end chain (merge)
                growMonotone(leftBelow, thisBelow->vertex);
                growMonotone(thisBelow, thisBelow->vertex | LeftFlag);
                if(upperBase.numChains)
                {
                    connectStarting(leftBelow, &upperBase);
                }
                addPendingEnd(leftAbove, thisBelow, yb);
                prevAbove = ~0U;
                leftBelow = thisBelow;
                ++below;
                break;
            }
        }
        else
        if(above < ChainsAbove.GetSize())               // Above    |
        {                                               // Below  |   start chain
            thisAbove = &ChainsAbove[above];
            growMonotone(leftAbove, thisAbove->vertex);
            startMonotone(thisAbove, thisAbove->vertex | LeftFlag);
            leftAbove = thisAbove;
            ++above;
        }
        else
        if(below < ChainsBelow.GetSize())               // Above  |
        {                                               // Below    | end chain
            thisBelow = &ChainsBelow[below];
            growMonotone(leftBelow, thisBelow->vertex);
            growMonotone(thisBelow, thisBelow->vertex | LeftFlag);
            if(upperBase.numChains)
            {
                connectStarting(leftBelow, &upperBase);
            }
            addPendingEnd(leftAbove, thisBelow, yb);
            prevAbove = ~0U;
            leftBelow = thisBelow;
            ++below;
        }
        else
        {
            break;
        }
    }

    ChainsBelow.Clear();
    for(i = 0; i < ChainsAbove.GetSize(); ++i)
    {
        ChainsBelow.PushBack(ChainsAbove[i]);
    }
    for(i = 0; i < aet.GetSize(); ++i)
    {
        mc = aet[i];
        mc->leftBelow  = mc->leftAbove;
        mc->rightBelow = mc->rightAbove;
        mc->flags &= ~HasIntersection;
    }
}

}}
}   // namespace ns_Scaleform_Render_Tessellator_sweepScanbeam
