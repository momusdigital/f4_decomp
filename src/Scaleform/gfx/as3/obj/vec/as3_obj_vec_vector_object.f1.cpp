// Functions of Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1422b23a0  Scaleform/kernel/sf_alg.h:281
namespace ns_Scaleform_Alg_QuickSortSlicedSafe_long {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID, class SizePolicy>
struct ArrayDH {
    T* Data;
    size_t Size;
    size_t Capacity;
    void* pHeap;

    T& operator[](size_t i) { return Data[i]; }
};

namespace GFx {
namespace AS3 {

template <class T>
struct VectorBase {
    struct CompareValuePtr {
        uint64_t unk00;
        uint64_t unk08;
        bool operator()(const T* a, const T* b) const;
    };
};

}  // namespace AS3
}  // namespace GFx

namespace Alg {

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x1422b23a0
bool QuickSortSlicedSafe(
    ArrayDH<const long*, 2, ArrayDefaultPolicy>& arr,
    size_t start,
    size_t end,
    GFx::AS3::VectorBase<long>::CompareValuePtr less) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return true;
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
                    if (i >= limit) {
                        return false;
                    }
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                    if (j < 0) {
                        return false;
                    }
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
    return true;
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace ns_Scaleform_Alg_QuickSortSlicedSafe_long

// @f4 0x1422b2660  Scaleform/kernel/sf_alg.h:281
namespace ns_Scaleform_Alg_QuickSortSlicedSafe_VectorBase_CompareValuePtr {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID, class SizePolicy>
struct ArrayDH {
    T* Data;
    size_t Size;
    size_t Capacity;
    void* pHeap;

    T& operator[](size_t i) { return Data[i]; }
};

namespace GFx {
namespace AS3 {

template <class T>
struct VectorBase {
    struct CompareValuePtr {
        uint64_t unk00;
        uint64_t unk08;
        bool operator()(const T* a, const T* b) const;
    };
};

}  // namespace AS3
}  // namespace GFx

namespace Alg {

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x1422b2660
bool QuickSortSlicedSafe(
    ArrayDH<const unsigned long*, 2, ArrayDefaultPolicy>& arr,
    size_t start,
    size_t end,
    GFx::AS3::VectorBase<unsigned long>::CompareValuePtr less) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return true;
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
                    if (i >= limit) {
                        return false;
                    }
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                    if (j < 0) {
                        return false;
                    }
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
    return true;
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace ns_Scaleform_Alg_QuickSortSlicedSafe_VectorBase_CompareValuePtr

// @f4 0x1422b2920  Scaleform/kernel/sf_alg.h:281
namespace ns_Scaleform_Alg_QuickSortSlicedSafe_double_VectorBase {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID, class SizePolicy>
struct ArrayDH {
    T* Data;
    size_t Size;
    size_t Capacity;
    void* pHeap;

    T& operator[](size_t i) { return Data[i]; }
};

namespace GFx {
namespace AS3 {

template <class T>
struct VectorBase {
    struct CompareValuePtr {
        uint64_t unk00;
        uint64_t unk08;
        bool operator()(const T* a, const T* b) const;
    };
};

}  // namespace AS3
}  // namespace GFx

namespace Alg {

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x1422b2920
bool QuickSortSlicedSafe(
    ArrayDH<const double*, 2, ArrayDefaultPolicy>& arr,
    size_t start,
    size_t end,
    GFx::AS3::VectorBase<double>::CompareValuePtr less) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return true;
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
                    if (i >= limit) {
                        return false;
                    }
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                    if (j < 0) {
                        return false;
                    }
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
    return true;
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace ns_Scaleform_Alg_QuickSortSlicedSafe_double_VectorBase

// @f4 0x1422b2be0  Scaleform/kernel/sf_alg.h:281
namespace ns_Scaleform_Alg_QuickSortSlicedSafe_Ptr {
namespace Scaleform {

struct ArrayDefaultPolicy {};

namespace GFx { struct ASStringNode; }
template <class T> class Ptr { public: T* pObject; };

template <class T, int SID, class SizePolicy>
struct ArrayDH {
    T* Data;
    size_t Size;
    size_t Capacity;
    void* pHeap;

    T& operator[](size_t i) { return Data[i]; }
};

namespace GFx {
namespace AS3 {

template <class T>
struct VectorBase {
    struct CompareValuePtr {
        uint64_t unk00;
        uint64_t unk08;
        bool operator()(const T* a, const T* b) const;
    };
};

}  // namespace AS3
}  // namespace GFx

namespace Alg {

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x1422b2be0
bool QuickSortSlicedSafe(
    ArrayDH<const Ptr<GFx::ASStringNode>*, 2, ArrayDefaultPolicy>& arr,
    size_t start,
    size_t end,
    GFx::AS3::VectorBase<Ptr<GFx::ASStringNode>>::CompareValuePtr less) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return true;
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
                    if (i >= limit) {
                        return false;
                    }
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                    if (j < 0) {
                        return false;
                    }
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
    return true;
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace ns_Scaleform_Alg_QuickSortSlicedSafe_Ptr

// @f4 0x1422b2ea0  Scaleform/kernel/sf_alg.h:281
namespace ns_Scaleform_Alg_QuickSortSlicedSafe_Value_VectorBase {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID, class SizePolicy>
struct ArrayDH {
    T* Data;
    size_t Size;
    size_t Capacity;
    void* pHeap;

    T& operator[](size_t i) { return Data[i]; }
};

namespace GFx {
namespace AS3 {

class VM;
class Value;

namespace Impl {
int CompareFunct(VM& vm, const Value& funct, const Value& a, const Value& b);
}

template <class T>
struct VectorBase {
    struct CompareValuePtr {
        VM* Vm;
        const Value* Funct;
        bool operator()(const Value* a, const Value* b) const {
            return Impl::CompareFunct(*Vm, *Funct, *a, *b) < 0;
        }
    };
};

}  // namespace AS3
}  // namespace GFx

namespace Alg {

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x1422b2ea0
bool QuickSortSlicedSafe(
    ArrayDH<const GFx::AS3::Value*, 2, ArrayDefaultPolicy>& arr,
    size_t start,
    size_t end,
    GFx::AS3::VectorBase<GFx::AS3::Value>::CompareValuePtr less) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return true;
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
                    if (i >= limit) {
                        return false;
                    }
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                    if (j < 0) {
                        return false;
                    }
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
    return true;
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace ns_Scaleform_Alg_QuickSortSlicedSafe_Value_VectorBase

// @f4 0x1422b3180  Scaleform/kernel/sf_alg.h:281
namespace ns_Scaleform_Alg_QuickSortSlicedSafe_CompareAsNumberInd {
// src: PC_PDB_2019 0x1422b3180

namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

template <class T>
__forceinline void Swap(T& a, T& b)
{
    T temp(a);
    a = b;
    b = temp;
}

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH {
public:
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void* pHeap;

    __forceinline T& operator[](UPInt index) { return Data[index]; }
    __forceinline const T& operator[](UPInt index) const { return Data[index]; }
};

template <class F, class S>
struct Pair {
    F First;
    S Second;

    Pair() {}
    Pair(const F& f, const S& s) : First(f), Second(s) {}

    friend __forceinline void Swap(Pair& a, Pair& b)
    {
        Swap(a.First, b.First);
        Swap(a.Second, b.Second);
    }
};

namespace Alg {

template <class Array, class Less>
bool QuickSortSlicedSafe(Array& arr, UPInt start, UPInt end, Less less)
{
    enum {
        Threshold = 9,
        MaxStack  = 80
    };

    if (end - start < 2)
        return true;

    SPInt stack[MaxStack];
    SPInt* top   = stack;
    SPInt base   = (SPInt)start;
    SPInt limit  = (SPInt)end;

    for (;;)
    {
        SPInt len = limit - base;
        SPInt i, j, pivot;

        if (len > Threshold)
        {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i]))
                Swap(arr[j], arr[i]);
            if (less(arr[base], arr[i]))
                Swap(arr[base], arr[i]);
            if (less(arr[j], arr[base]))
                Swap(arr[j], arr[base]);

            for (;;)
            {
                do {
                    i++;
                    if (i >= limit)
                        return false;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                    if (j < 0)
                        return false;
                } while (less(arr[base], arr[j]));

                if (i > j)
                    break;

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i)
            {
                top[0] = base;
                top[1] = j;
                base   = i;
            }
            else
            {
                top[0] = i;
                top[1] = limit;
                limit  = j;
            }
            top += 2;
        }
        else
        {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++)
            {
                for (; less(arr[j + 1], arr[j]); j--)
                {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base)
                        break;
                }
            }
            if (top > stack)
            {
                top  -= 2;
                base  = top[0];
                limit = top[1];
            }
            else
            {
                break;
            }
        }
    }
    return true;
}

} // namespace Alg

namespace GFx {
namespace AS3 {

class VM;
class Value;

namespace Impl {

template <class F, class S, class T>
struct Triple {
    F First;
    S Second;
    T Third;

    Triple(const F& f, const S& s, const T& t) : First(f), Second(s), Third(t) {}
};

typedef Pair<const Value*, unsigned long> ValuePtrIdxPair;
typedef Pair<double, unsigned long> DoubleIdxPair;
typedef Triple<double, const Value*, unsigned long> DoubleValIdxTriple;

class CompareOn {
    VM& Vm;
    const ArrayDH<Value, 2, ArrayDefaultPolicy>& Fields;
    const ArrayDH<unsigned long, 2, ArrayDefaultPolicy>& Flags;

    double Compare(const Value& a, const Value& b) const;
public:
    __forceinline bool operator()(const ValuePtrIdxPair& a, const ValuePtrIdxPair& b) const
    {
        return Compare(*a.First, *b.First) < 0.0;
    }
};

class CompareValuePtr {
    const bool Desc;
    VM& Vm;
    const Value& Func;

    int Compare(const Value& a, const Value& b) const;
public:
    __forceinline bool operator()(const ValuePtrIdxPair& a, const ValuePtrIdxPair& b) const
    {
        if (Desc)
            return Compare(*b.First, *a.First) < 0;
        return Compare(*a.First, *b.First) < 0;
    }
};

class CompareAsNumber {
    const bool Desc;
public:
    __forceinline bool operator()(const DoubleValIdxTriple& a, const DoubleValIdxTriple& b) const
    {
        if (Desc)
            return b.First < a.First;
        return a.First < b.First;
    }
};

class CompareAsNumberInd {
    const bool Desc;
public:
    __forceinline bool operator()(const DoubleIdxPair& a, const DoubleIdxPair& b) const
    {
        if (Desc)
            return b.First < a.First;
        return a.First < b.First;
    }
};

} // namespace Impl
} // namespace AS3
} // namespace GFx

template bool Alg::QuickSortSlicedSafe<
    ArrayDH<Pair<double, unsigned long>, 2, ArrayDefaultPolicy>,
    GFx::AS3::Impl::CompareAsNumberInd>(
    ArrayDH<Pair<double, unsigned long>, 2, ArrayDefaultPolicy>&,
    UPInt, UPInt, GFx::AS3::Impl::CompareAsNumberInd);

} // namespace Scaleform
}   // namespace ns_Scaleform_Alg_QuickSortSlicedSafe_CompareAsNumberInd

// @f4 0x1422b3560  Scaleform/kernel/sf_alg.h:281
namespace ns_Scaleform_Alg_QuickSortSlicedSafe_CompareAsStringInd {
// src: PC_PDB_2019 0x1422b3560

namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

template <class T>
__declspec(nothrow) __forceinline void Swap(T& a, T& b)
{
    T temp(a);
    a = b;
    b = temp;
}

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH {
public:
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void* pHeap;

    __declspec(nothrow) __forceinline T& operator[](UPInt index) { return Data[index]; }
    __declspec(nothrow) __forceinline const T& operator[](UPInt index) const { return Data[index]; }
};

template <class F, class S>
struct Pair {
    F First;
    S Second;

    __declspec(nothrow) Pair() {}
    __declspec(nothrow) Pair(const F& f, const S& s) : First(f), Second(s) {}

    friend __declspec(nothrow) __forceinline void Swap(Pair& a, Pair& b)
    {
        Swap(a.First, b.First);
        Swap(a.Second, b.Second);
    }
};

namespace Alg {

template <class Array, class Less>
bool QuickSortSlicedSafe(Array& arr, UPInt start, UPInt end, Less less)
{
    enum {
        Threshold = 9,
        MaxStack  = 80
    };

    if (end - start < 2)
        return true;

    SPInt stack[MaxStack];
    SPInt* top   = stack;
    SPInt base   = (SPInt)start;
    SPInt limit  = (SPInt)end;

    for (;;)
    {
        SPInt len = limit - base;
        SPInt i, j, pivot;

        if (len > Threshold)
        {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i]))
                Swap(arr[j], arr[i]);
            if (less(arr[base], arr[i]))
                Swap(arr[base], arr[i]);
            if (less(arr[j], arr[base]))
                Swap(arr[j], arr[base]);

            for (;;)
            {
                do {
                    i++;
                    if (i >= limit)
                        return false;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                    if (j < 0)
                        return false;
                } while (less(arr[base], arr[j]));

                if (i > j)
                    break;

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i)
            {
                top[0] = base;
                top[1] = j;
                base   = i;
            }
            else
            {
                top[0] = i;
                top[1] = limit;
                limit  = j;
            }
            top += 2;
        }
        else
        {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++)
            {
                for (; less(arr[j + 1], arr[j]); j--)
                {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base)
                        break;
                }
            }
            if (top > stack)
            {
                top  -= 2;
                base  = top[0];
                limit = top[1];
            }
            else
            {
                break;
            }
        }
    }
    return true;
}

} // namespace Alg

namespace GFx {

struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    __declspec(nothrow) __forceinline void AddRef() { RefCount++; }
    __declspec(nothrow) __forceinline void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    __declspec(nothrow) void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;
    __declspec(nothrow) explicit ASConstString(ASStringNode* pnode) : pNode(pnode) {}
};

class ASString : public ASConstString {
public:
    __declspec(nothrow) ASString(const ASString& src) : ASConstString(src.pNode)
    {
        pNode->AddRef();
    }
    __declspec(nothrow) ~ASString()
    {
        pNode->Release();
    }
    __declspec(nothrow) __forceinline void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
    __declspec(nothrow) __forceinline void operator=(const ASString& src)
    {
        AssignNode(src.pNode);
    }
};

namespace AS3 {

class Value;

namespace Impl {

template <class F, class S, class T>
struct Triple {
    F First;
    S Second;
    T Third;

    __declspec(nothrow) Triple(const F& f, const S& s, const T& t) : First(f), Second(s), Third(t) {}

};

typedef Pair<ASString, unsigned long> StringIdxPair;
typedef Triple<ASString, const Value*, unsigned long> StringValIdxTriple;

class CompareAsString {
    const bool Desc;
    const bool CaseInsensitive;
    const bool UseLocale;

    __declspec(nothrow) int Compare(const ASString& a, const ASString& b) const;
public:

    __declspec(nothrow) __forceinline bool operator()(const StringValIdxTriple& a, const StringValIdxTriple& b) const
    {
        return Compare(a.First, b.First) < 0;
    }
};

class CompareAsStringInd {
    const bool Desc;
    const bool CaseInsensitive;
    const bool UseLocale;

    __declspec(nothrow) int Compare(const ASString& a, const ASString& b) const;
public:

    __declspec(nothrow) __forceinline bool operator()(const StringIdxPair& a, const StringIdxPair& b) const
    {
        return Compare(a.First, b.First) < 0;
    }
};

} // namespace Impl
} // namespace AS3
} // namespace GFx

template bool Alg::QuickSortSlicedSafe<
    ArrayDH<Pair<GFx::ASString, unsigned long>, 2, ArrayDefaultPolicy>,
    GFx::AS3::Impl::CompareAsStringInd>(
    ArrayDH<Pair<GFx::ASString, unsigned long>, 2, ArrayDefaultPolicy>&,
    UPInt, UPInt, GFx::AS3::Impl::CompareAsStringInd);

} // namespace Scaleform
}   // namespace ns_Scaleform_Alg_QuickSortSlicedSafe_CompareAsStringInd
