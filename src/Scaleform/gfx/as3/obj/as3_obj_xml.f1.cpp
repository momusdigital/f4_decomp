// Functions of Scaleform/gfx/as3/obj/as3_obj_xml in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <math.h>

// @f4 0x14215b210  Scaleform/gfx/as3/obj/as3_obj_function.cpp:141
namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_toStringProto {
// src: PC_PDB_2019 0x14215b210 (declaration types; members are read and written at byte offsets)

extern uint8_t str_empty_35[];
extern uint8_t Scaleform_String_InitStruct_vftable[];
extern uint8_t str_function_Function[];
extern uint8_t str_object_Function[];
uint8_t* Scaleform_GFx_ASStringManager_CreateConstStringNode(uint8_t*, uint8_t*, uint64_t, uint32_t);
uint8_t* Scaleform_LongFormatter_ctor_ulong(uint8_t*, uint32_t);
void Scaleform_GFx_AS3_Value_Assign_ASString(uint8_t*, uint8_t*);
void Scaleform_GFx_ASString_Append_char(uint8_t*, uint8_t*, uint64_t);
void Scaleform_GFx_ASStringNode_ReleaseNode(uint8_t*);
void Scaleform_Formatter_dtor(uint8_t*);

void Scaleform_GFx_AS3_Instances_FunctionBase_toStringProto(uint8_t* ti, uint8_t* vm, uint8_t* _this, uint8_t* result, uint32_t argc, uint8_t* argv)
{
    uint64_t s;
    uint8_t f[96];
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint8_t* createConstStringNode;
    uint32_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t t6;
    uint8_t* createConstStringNode2;
    uint32_t t8;
    uint64_t t9;
    uint64_t t10;
    uint64_t t11;
    uint8_t* createConstStringNode3;
    uint32_t t13;
    uint64_t t14;
    if (((*(uint32_t*)(_this) & 0x1f) != 0xe)) {
        if (((*(uint32_t*)(_this) & 0x1f) == 5)) {
            Scaleform_LongFormatter_ctor_ulong((f), *(uint32_t*)(_this + 0x10));
            t0 = *(uint64_t*)(vm + 0x10);
            t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x208);
            createConstStringNode = Scaleform_GFx_ASStringManager_CreateConstStringNode((uint8_t*)t1, str_object_Function, (uint64_t)0x11, 0);
            s = (uint64_t)createConstStringNode;
            *(uint32_t*)(createConstStringNode + 0x18) = (*(uint32_t*)(createConstStringNode + 0x18) + 1);
            *(uint32_t*)(f + 0x30) = ((*(uint32_t*)(f + 0x30) & 0xfffffff0u) | 0x10);
            ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(f) + 0x18))((f));
            v0 = 0xffffffffffffffffull;
            do {
                v0 = (v0 + (uint64_t)1);
            } while ((*(uint8_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(f + 0x28) + v0)) != (uint8_t)0x0));
            Scaleform_GFx_ASString_Append_char((uint8_t*)&s, (uint8_t*)*(uint64_t*)(f + 0x28), v0);
            Scaleform_GFx_ASString_Append_char((uint8_t*)&s, str_empty_35, (uint64_t)1);
            Scaleform_GFx_AS3_Value_Assign_ASString(result, (uint8_t*)&s);
            t3 = *(uint32_t*)((uint8_t*)(uint8_t*)s + 0x18);
            t4 = s;
            *(uint32_t*)((uint8_t*)(uint8_t*)t4 + 0x18) = (t3 - 1);
            if (((t3 - 1) == 0)) {
                Scaleform_GFx_ASStringNode_ReleaseNode((uint8_t*)t4);
            }
            *(uint64_t*)(f + 0x18) = (uint64_t)Scaleform_String_InitStruct_vftable;
            Scaleform_Formatter_dtor((f));
        } else {
            t5 = *(uint64_t*)(vm + 0x10);
            t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x208);
            createConstStringNode2 = Scaleform_GFx_ASStringManager_CreateConstStringNode((uint8_t*)t6, str_function_Function, (uint64_t)0x16, 0);
            s = (uint64_t)createConstStringNode2;
            *(uint32_t*)(createConstStringNode2 + 0x18) = (*(uint32_t*)(createConstStringNode2 + 0x18) + 1);
            Scaleform_GFx_AS3_Value_Assign_ASString(result, (uint8_t*)&s);
            t8 = *(uint32_t*)((uint8_t*)(uint8_t*)s + 0x18);
            t9 = s;
            *(uint32_t*)((uint8_t*)(uint8_t*)t9 + 0x18) = (t8 - 1);
            if (((t8 - 1) == 0)) {
                Scaleform_GFx_ASStringNode_ReleaseNode((uint8_t*)t9);
            }
        }
    } else {
        t10 = *(uint64_t*)(vm + 0x10);
        t11 = *(uint64_t*)((uint8_t*)(uint8_t*)t10 + 0x208);
        createConstStringNode3 = Scaleform_GFx_ASStringManager_CreateConstStringNode((uint8_t*)t11, str_function_Function, (uint64_t)0x16, 0);
        s = (uint64_t)createConstStringNode3;
        *(uint32_t*)(createConstStringNode3 + 0x18) = (*(uint32_t*)(createConstStringNode3 + 0x18) + 1);
        Scaleform_GFx_AS3_Value_Assign_ASString(result, (uint8_t*)&s);
        t13 = *(uint32_t*)((uint8_t*)(uint8_t*)s + 0x18);
        t14 = s;
        *(uint32_t*)((uint8_t*)(uint8_t*)t14 + 0x18) = (t13 - 1);
        if (((t13 - 1) == 0)) {
            Scaleform_GFx_ASStringNode_ReleaseNode((uint8_t*)t14);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_toStringProto

// @f4 0x14215fb40  Scaleform/kernel/sf_alg.h:281
namespace ns_Scaleform_Alg_QuickSortSlicedSafe_CompareOn {
// src: PC_PDB_2019 0x14215fb40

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
    ArrayDH<Pair<const GFx::AS3::Value*, unsigned long>, 2, ArrayDefaultPolicy>,
    GFx::AS3::Impl::CompareOn>(
    ArrayDH<Pair<const GFx::AS3::Value*, unsigned long>, 2, ArrayDefaultPolicy>&,
    UPInt, UPInt, GFx::AS3::Impl::CompareOn);

} // namespace Scaleform
}   // namespace ns_Scaleform_Alg_QuickSortSlicedSafe_CompareOn

// @f4 0x14215fef0  Scaleform/kernel/sf_alg.h:281
namespace ns_Scaleform_Alg_QuickSortSlicedSafe_Pair_Value {
// src: PC_PDB_2019 0x14215fef0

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
    ArrayDH<Pair<const GFx::AS3::Value*, unsigned long>, 2, ArrayDefaultPolicy>,
    GFx::AS3::Impl::CompareValuePtr>(
    ArrayDH<Pair<const GFx::AS3::Value*, unsigned long>, 2, ArrayDefaultPolicy>&,
    UPInt, UPInt, GFx::AS3::Impl::CompareValuePtr);

} // namespace Scaleform
}   // namespace ns_Scaleform_Alg_QuickSortSlicedSafe_Pair_Value

// @f4 0x1421602d0  Scaleform/kernel/sf_alg.h:281
namespace ns_Scaleform_Alg_QuickSortSlicedSafe_CompareAsNumber {
// src: PC_PDB_2019 0x1421602d0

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
    ArrayDH<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>, 2, ArrayDefaultPolicy>,
    GFx::AS3::Impl::CompareAsNumber>(
    ArrayDH<GFx::AS3::Impl::Triple<double, const GFx::AS3::Value*, unsigned long>, 2, ArrayDefaultPolicy>&,
    UPInt, UPInt, GFx::AS3::Impl::CompareAsNumber);

} // namespace Scaleform
}   // namespace ns_Scaleform_Alg_QuickSortSlicedSafe_CompareAsNumber

// @f4 0x14217d760  Scaleform/gfx/as3/obj/as3_obj_date.cpp:251
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3toDateString {
struct Date;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct ASString;
struct ASStringNode;

struct Date
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x18];
    double m48;
    void AS3toDateString(ASString* apArg2);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    void* m208;
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18;
};

struct ASString
{
    ASStringNode* m0;
};

struct ASStringNode
{
    uint8_t pad0[0x18];
    int m18;
};

extern "C" int Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA(void*, void*);
extern "C" void* Scaleform_GFx_AS3_Instances_fl_Date_formatDateTimeString(void*, uint64_t, double, int, bool, bool, bool);
extern "C" Object5* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(void*, void*, void*);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Date::AS3toDateString(ASString* result)
{
    char out[128];
    int localTZA = Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA(this, result);
    uint64_t len = (uint64_t)(Scaleform_GFx_AS3_Instances_fl_Date_formatDateTimeString(out, 0x80, m48, localTZA, true, false, false));
    Object5* node = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(m28->m80->m10->m208, out, (void*)len);
    node->m18 += 2;
    ASStringNode* oldNode = result->m0;
    if (--oldNode->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(oldNode);
    }
    result->m0 = (ASStringNode*)node;
    if (--node->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3toDateString

// @f4 0x14217e220  Scaleform/gfx/as3/obj/as3_obj_date.cpp:235
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3toString {
class Scaleform_unused;

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int32_t refCount;                   // 0x18
    void ReleaseNode() throw();
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->refCount; }
    ~ASString() throw()
    {
        if (--pNode->refCount == 0)
            pNode->ReleaseNode();
    }
    ASString& operator=(const ASString& other) throw()
    {
        ASStringNode* node = other.pNode;
        ++node->refCount;
        ASStringNode* old = pNode;
        if (--old->refCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }

    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long flags) throw();
    ASStringNode* CreateStringNode(const char* pstr, size_t length) throw();
};

struct VMHeap { char pad[0x208]; ASStringManager* pStringManager; };
struct VMImpl { char pad[0x10]; VMHeap* pHeap; };
struct VMHolder { char pad[0x80]; VMImpl* pVM; };

namespace AS3 {

class Object;

class Class
{
public:
    Object& GetPrototype() throw();
};

}}}

Scaleform::GFx::AS3::Class* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void* traits) throw();

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

class Date
{
public:
    int GetLocalTZA() const throw();
    static size_t formatDateTimeString(char* buf, size_t bufSize, double time, int tza, bool a, bool b, bool c) throw();
    void AS3toString(ASString& result);

    char pad00[0x28];
    VMHolder* pTraits;                  // 0x28
    char pad30[0x40 - 0x30];
    int32_t LocalTZA;                   // 0x40
    bool UseDST;                        // 0x44
    char pad45[3];
    double TimeValue;                   // 0x48
};

// src: PC_PDB_2019 0x14217e220
void Date::AS3toString(ASString& result)
{
    VMHeap* heap = pTraits->pVM->pHeap;
    char buf[0x80];
    ASStringNode* node;
    if (this == (void*)&Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(pTraits)->GetPrototype())
        node = heap->pStringManager->CreateConstStringNode("Invalid Date", 12, 0);
    else
        node = heap->pStringManager->CreateStringNode(buf, formatDateTimeString(buf, 0x80, TimeValue, GetLocalTZA(), true, true, false));
    ASString out(node);
    result = out;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3toString

// @f4 0x14217e950  Scaleform/gfx/as3/obj/as3_obj_int.cpp:130
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_int_AS3toString {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// Minimal Scaleform types used by this thunk (layouts from the 1.10.155 symbols).
namespace Scaleform {

struct ASStringNode
{
    uint8_t pad[0x18];
    int RefCount;
};

struct ASString
{
    ASStringNode* pNode;
};

struct StringDataPtr
{
    const char* pStr;
    unsigned __int64 Size;
};

struct NumericBase
{
    unsigned __int32 Precision : 5;
    unsigned __int32 Width : 5;
    __int8 PrefixChar : 7;
    __int8 SeparatorChar : 7;
    __int8 ShowSign : 1;
    __int8 BigLetters : 1;
    __int8 AlignLeft : 1;
    __int8 BlankPrefix : 1;
    __int8 SharpSign : 1;
    char* ValueStr;
};

struct Formatter
{
    virtual void unusedSlot0();
    virtual void unusedSlot1();
    virtual void unusedSlot2();
    virtual void Convert() = 0;
};

struct LongFormatter : Formatter
{
    LongFormatter(long value);
    void Convert();

    char formatterData[0x10];
    const unsigned char* stringVftable;
    NumericBase numeric;
    unsigned int Base;
    char basePad[4];
    const __int64 Value;
    uint8_t Buff[29];
};

namespace GFx {

namespace AS3 {

struct CheckResult
{
    bool Result;
};

struct Value
{
    unsigned long Flags;
    char flagsPad[4];
    char bonus[8];
    unsigned int VUInt;
    char valueRest[0x14];
};

struct StringManager
{
    char pad[0x208];
    void* __restrict pStringManager;
};

struct VM
{
    char pad[0x10];
    StringManager& StringManagerRef;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" {
extern const unsigned char Scaleform_String_InitStruct_vftable[];
void* Scaleform_GFx_AS3_VM_Error_ctor(void* error, int id, void* vm);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* vm, void* error);
void Scaleform_GFx_AS3_VM_ThrowRangeError(void* vm, void* error);
Scaleform::GFx::AS3::CheckResult* Scaleform_GFx_AS3_Value_Convert2UInt32(const Scaleform::GFx::AS3::Value* value,
                                                Scaleform::GFx::AS3::CheckResult* check,
                                                unsigned int* radix);
void Scaleform_GFx_AS3_Value_Assign_ASString(Scaleform::GFx::AS3::Value* result, const Scaleform::ASString* str);
Scaleform::ASStringNode* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(void* manager, const char* text, unsigned __int64 length);
void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform::ASStringNode* node);
void Scaleform_LongFormatter_GetResult(Scaleform::LongFormatter* formatter, Scaleform::StringDataPtr* result);
void Scaleform_Formatter_dtor(Scaleform::LongFormatter* formatter);
}

// A single slot reused as an Error and as the string handed to Assign.
struct ErrorOrString
{
    void* id;
    Scaleform::ASStringNode* message;
};

// Scaleform::GFx::AS3::InstanceTraits::fl::int_::AS3toString in the 2019 PC symbols; placeholder name kept (rename did not check: static int_::AS3toString: does not build  Z:\tmp\tmp1m091t94\candidate.cpp(119) : error C2159: mor)
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_int_AS3toString(const void* ti,
                              Scaleform::GFx::AS3::VM* vm,
                              const Scaleform::GFx::AS3::Value& _this,
                              Scaleform::GFx::AS3::Value& result,
                              unsigned int argc,
                              const Scaleform::GFx::AS3::Value* argv)
{
    Scaleform::GFx::AS3::CheckResult check;
    unsigned int radix;
    ErrorOrString errorOrString;
    Scaleform::StringDataPtr r;

    auto t1 = _this.Flags;
    uint32_t kind = t1 & 0x1F;
    bool validKind = kind >= 2 && kind <= 3;
    if (!validKind)
    {
        void* error = Scaleform_GFx_AS3_VM_Error_ctor(&errorOrString, 1004, vm);
        Scaleform_GFx_AS3_VM_ThrowTypeError(vm, error);
        Scaleform::ASStringNode* node = errorOrString.message;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        return;
    }

    radix = 10;
    if (argc > 0 && (0x1F & argv->Flags) != 0)
    {
        Scaleform::GFx::AS3::CheckResult* conversion = Scaleform_GFx_AS3_Value_Convert2UInt32(argv, &check, &radix);
        if (!conversion->Result)
            return;
        if ((radix - 2) > 0xE)
        {
            Scaleform_GFx_AS3_VM_ThrowRangeError(vm, (Scaleform_GFx_AS3_VM_Error_ctor(&errorOrString, 1003, vm)));
            Scaleform::ASStringNode* node = errorOrString.message;
            if (--node->RefCount == 0)
                Scaleform_GFx_ASStringNode_ReleaseNode(node);
            return;
        }
    }

    auto t2 = _this.VUInt;
    Scaleform::LongFormatter f(t2);
    f.Base ^= 0x1F & (f.Base ^ radix);
    f.numeric.BigLetters = 0;
    Scaleform::Formatter* baseFormatter = &f;
    baseFormatter->Convert();
    Scaleform_LongFormatter_GetResult(&f, &r);
    void* manager;
    manager = vm->StringManagerRef.pStringManager;
    const char* textPtr = r.pStr;
    unsigned __int64 textLength = r.Size;
    Scaleform::ASStringNode* node =
        Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(manager, textPtr, textLength);
    errorOrString.id = node;
    ++node->RefCount;
    Scaleform_GFx_AS3_Value_Assign_ASString(&result, (const Scaleform::ASString*)&errorOrString);
    Scaleform::ASStringNode* stored = (Scaleform::ASStringNode*)errorOrString.id;
    if (--stored->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(stored);
    f.stringVftable = Scaleform_String_InitStruct_vftable;
    Scaleform_Formatter_dtor(&f);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_int_AS3toString

// @f4 0x14217eac0  Scaleform/gfx/as3/obj/as3_obj_uint.cpp:130
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_uint_AS3toString {
// Minimal Scaleform types used by this thunk (layouts from the 1.10.155 symbols).
namespace Scaleform {

struct ASStringNode
{
    char pad[0x18];
    int RefCount;
};

struct ASString
{
    ASStringNode* pNode;
};

struct StringDataPtr
{
    const char* pStr;
    unsigned __int64 Size;
};

struct NumericBase
{
    unsigned __int32 Precision : 5;
    unsigned __int32 Width : 5;
    __int8 PrefixChar : 7;
    __int8 SeparatorChar : 7;
    __int8 ShowSign : 1;
    __int8 BigLetters : 1;
    __int8 BlankPrefix : 1;
    __int8 AlignLeft : 1;
    __int8 SharpSign : 1;
    char* ValueStr;
};

struct Formatter
{
    virtual void unusedSlot0();
    virtual void unusedSlot1();
    virtual void unusedSlot2();
    virtual void Convert() = 0;
};

struct LongFormatter : Formatter
{
    LongFormatter(unsigned long value);
    void Convert();

    char formatterData[0x10];
    const unsigned char* stringVftable;
    NumericBase numeric;
    unsigned int Base;
    char basePad[4];
    const __int64 Value;
    char Buff[29];
};

namespace GFx {

namespace AS3 {

struct CheckResult
{
    bool Result;
};

struct Value
{
    unsigned long Flags;
    char flagsPad[4];
    char bonus[8];
    unsigned int VUInt;
    char valueRest[0x14];
};

struct StringManager
{
    char pad[0x208];
    void* pStringManager;
};

struct VM
{
    char pad[0x10];
    StringManager& StringManagerRef;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" {
extern const unsigned char Scaleform_String_InitStruct_vftable[];
void* Scaleform_GFx_AS3_VM_Error_ctor(void* error, int id, void* vm);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* vm, void* error);
void Scaleform_GFx_AS3_VM_ThrowRangeError(void* vm, void* error);
Scaleform::GFx::AS3::CheckResult* Scaleform_GFx_AS3_Value_Convert2UInt32(const Scaleform::GFx::AS3::Value* value,
                                                Scaleform::GFx::AS3::CheckResult* check,
                                                unsigned int* radix);
void Scaleform_GFx_AS3_Value_Assign_ASString(Scaleform::GFx::AS3::Value* result, const Scaleform::ASString* str);
Scaleform::ASStringNode* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(void* manager, const char* text, unsigned __int64 length);
void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform::ASStringNode* node);
void Scaleform_LongFormatter_GetResult(Scaleform::LongFormatter* formatter, Scaleform::StringDataPtr* result);
void Scaleform_Formatter_dtor(Scaleform::LongFormatter* formatter);
}

// A single slot reused as an Error and as the string handed to Assign.
struct ErrorOrString
{
    void* id;
    Scaleform::ASStringNode* message;
};

extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_uint_AS3toString(const void* ti,
                              Scaleform::GFx::AS3::VM* vm,
                              const Scaleform::GFx::AS3::Value& _this,
                              Scaleform::GFx::AS3::Value& result,
                              unsigned int argc,
                              const Scaleform::GFx::AS3::Value* argv)
{
    Scaleform::GFx::AS3::CheckResult check;
    unsigned int radix;
    ErrorOrString errorOrString;
    Scaleform::StringDataPtr r;

    unsigned int kind = _this.Flags & 0x1F;
    bool validKind = kind >= 2 && kind <= 3;
    if (!validKind)
    {
        void* error = Scaleform_GFx_AS3_VM_Error_ctor(&errorOrString, 1004, vm);
        Scaleform_GFx_AS3_VM_ThrowTypeError(vm, error);
        Scaleform::ASStringNode* node = errorOrString.message;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        return;
    }

    radix = 10;
    if (argc > 0 && (argv->Flags & 0x1F) != 0)
    {
        Scaleform::GFx::AS3::CheckResult* conversion = Scaleform_GFx_AS3_Value_Convert2UInt32(argv, &check, &radix);
        if (!conversion->Result)
            return;
        if ((radix - 2) > 0xE)
        {
            void* error = Scaleform_GFx_AS3_VM_Error_ctor(&errorOrString, 1003, vm);
            Scaleform_GFx_AS3_VM_ThrowRangeError(vm, error);
            Scaleform::ASStringNode* node = errorOrString.message;
            if (--node->RefCount == 0)
                Scaleform_GFx_ASStringNode_ReleaseNode(node);
            return;
        }
    }

    Scaleform::LongFormatter f(_this.VUInt);
    f.numeric.BigLetters = 0;
    f.Base ^= (f.Base ^ radix) & 0x1F;
    Scaleform::Formatter* baseFormatter = &f;
    baseFormatter->Convert();
    Scaleform_LongFormatter_GetResult(&f, &r);
    void* manager = vm->StringManagerRef.pStringManager;
    const char* textPtr = r.pStr;
    unsigned __int64 textLength = r.Size;
    Scaleform::ASStringNode* node =
        Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(manager, textPtr, textLength);
    errorOrString.id = node;
    ++node->RefCount;
    Scaleform_GFx_AS3_Value_Assign_ASString(&result, (const Scaleform::ASString*)&errorOrString);
    Scaleform::ASStringNode* stored = (Scaleform::ASStringNode*)errorOrString.id;
    if (--stored->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(stored);
    f.stringVftable = Scaleform_String_InitStruct_vftable;
    Scaleform_Formatter_dtor(&f);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_uint_AS3toString

// @f4 0x14217ec30  Scaleform/gfx/as3/obj/as3_obj_date.cpp:259
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3toTimeString {
class Scaleform_unused;

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int32_t refCount;                   // 0x18
    void ReleaseNode() throw();
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->refCount; }
    ~ASString() throw()
    {
        if (--pNode->refCount == 0)
            pNode->ReleaseNode();
    }
    ASString& operator=(const ASString& other) throw()
    {
        ASStringNode* node = other.pNode;
        ++node->refCount;
        ASStringNode* old = pNode;
        if (--old->refCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }

    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long flags) throw();
    ASStringNode* CreateStringNode(const char* pstr, size_t length) throw();
};

struct VMHeap { char pad[0x208]; ASStringManager* pStringManager; };
struct VMImpl { char pad[0x10]; VMHeap* pHeap; };
struct VMHolder { char pad[0x80]; VMImpl* pVM; };

namespace AS3 {

class Object;

class Class
{
public:
    Object& GetPrototype() throw();
};

}}}


namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

class Date
{
public:
    int GetLocalTZA() const throw();
    static size_t formatDateTimeString(char* buf, size_t bufSize, double time, int tza, bool a, bool b, bool c) throw();
    void AS3toTimeString(ASString& result);

    char pad00[0x28];
    VMHolder* pTraits;                  // 0x28
    char pad30[0x40 - 0x30];
    int32_t LocalTZA;                   // 0x40
    bool UseDST;                        // 0x44
    char pad45[3];
    double TimeValue;                   // 0x48
};

// src: PC_PDB_2019 0x14217e220
// src: PC_PDB_2019 0x14217ec30
void Date::AS3toTimeString(ASString& result)
{
    char buf[0x80];
    size_t length = formatDateTimeString(buf, 0x80, TimeValue, GetLocalTZA(), false, true, false);
    VMHeap* heap = pTraits->pVM->pHeap;
    ASString out(heap->pStringManager->CreateStringNode(buf, length));
    result = out;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3toTimeString

// @f4 0x14217ecf0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:285
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3toUTCString {
class Scaleform_unused;

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int32_t refCount;                   // 0x18
    void ReleaseNode() throw();
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->refCount; }
    ~ASString() throw()
    {
        if (--pNode->refCount == 0)
            pNode->ReleaseNode();
    }
    ASString& operator=(const ASString& other) throw()
    {
        ASStringNode* node = other.pNode;
        ++node->refCount;
        ASStringNode* old = pNode;
        if (--old->refCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }

    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long flags) throw();
    ASStringNode* CreateStringNode(const char* pstr, size_t length) throw();
};

struct VMHeap { char pad[0x208]; ASStringManager* pStringManager; };
struct VMImpl { char pad[0x10]; VMHeap* pHeap; };
struct VMHolder { char pad[0x80]; VMImpl* pVM; };

namespace AS3 {

class Object;

class Class
{
public:
    Object& GetPrototype() throw();
};

}}}


namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

class Date
{
public:
    int GetLocalTZA() const throw();
    static size_t formatDateTimeString(char* buf, size_t bufSize, double time, int tza, bool a, bool b, bool c) throw();
    void AS3toUTCString(ASString& result);

    char pad00[0x28];
    VMHolder* pTraits;                  // 0x28
    char pad30[0x40 - 0x30];
    int32_t LocalTZA;                   // 0x40
    bool UseDST;                        // 0x44
    char pad45[3];
    double TimeValue;                   // 0x48
};

// src: PC_PDB_2019 0x14217ecf0
void Date::AS3toUTCString(ASString& result)
{
    char buf[0x80];
    size_t length = formatDateTimeString(buf, 0x80, TimeValue, 0, true, true, true);
    VMHeap* heap = pTraits->pVM->pHeap;
    ASString out(heap->pStringManager->CreateStringNode(buf, length));
    result = out;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_AS3toUTCString

// @f4 0x142181340  Scaleform/gfx/as3/obj/as3_obj_date.cpp:1700
namespace ns_Scaleform_GFx_AS3_Classes_fl_Date_Call {
struct __timeb64
{
    long long time;
    unsigned short millitm;
    short timezone;
    short dstflag;
};

extern "C" void __cdecl _ftime64(struct __timeb64* timeptr);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTimeZoneInformation(void* lpTimeZoneInformation);

extern const double real_408f400000000000;

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int32_t refCount;                   // 0x18
    void ReleaseNode() throw();
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->refCount; }
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->refCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr, size_t length) throw();
};

struct VMHeap { char pad[0x208]; ASStringManager* pStringManager; };
struct VMImpl { char pad[0x10]; VMHeap* pHeap; };
struct VMHolder { char pad[0x80]; VMImpl* pVM; };

namespace AS3 {

class Value
{
public:
    void Assign(const ASString& str) throw();
    char data[0x20];
};

namespace Instances { namespace fl {

class Date
{
public:
    static size_t formatDateTimeString(char* buf, size_t bufSize, double time, int tza, bool a, bool b, bool c) throw();
};

}}

struct TimeZoneInformation
{
    long Bias;
    char rest[0xac - 4];
};

namespace Classes { namespace fl {

class Date
{
public:
    virtual void Call(const Value&, Value& result, unsigned int argc, const Value* const argv);

    char pad[0x28 - 8];
    VMHolder* pTraits;                  // 0x28
};

static inline double GetCurrentTimeValue(int& tza)
{
    struct __timeb64 tb;
    _ftime64(&tb);
    TimeZoneInformation tz;
    GetTimeZoneInformation(&tz);
    tza = tz.Bias * -60000;
    return (double)tb.time * real_408f400000000000 + (double)tb.millitm;
}

// src: PC_PDB_2019 0x142181340
void Date::Call(const Value&, Value& result, unsigned int argc, const Value* const argv)
{
    int tza;
    double timeValue = GetCurrentTimeValue(tza);
    char out[0x80];
    size_t len = Instances::fl::Date::formatDateTimeString(out, 0x80, timeValue, tza, true, true, false);
    ASStringManager* mgr = pTraits->pVM->pHeap->pStringManager;
    result.Assign(ASString(mgr->CreateStringNode(out, len)));
}

} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Date_Call

// @f4 0x142192360  Scaleform/gfx/as3/obj/as3_obj_date.cpp:1423
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_GetCurrentTimeValue {
extern double real_408f400000000000;

extern void ftime64(void* timeptr);

struct TimeZoneInfo
{
    uint32_t bias;
    uint16_t standardName[32];
    void* standardDate;
    uint32_t standardBias;
    uint16_t daylightName[32];
    void* daylightDate;
    uint32_t daylightBias;
};

extern void* imp_GetTimeZoneInformation;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

class Date
{
public:
    // src: PC_PDB_2019 0x142192360
    static void GetCurrentTimeValue(double* timeValue, int* localTZA);
};

}
}
}
}
}

// src: PC_PDB_2019 0x142192360
void Scaleform::GFx::AS3::Instances::fl::Date::GetCurrentTimeValue(double* timeValue, int* localTZA)
{
    void* t;
    TimeZoneInfo tz;
    ftime64(&t);
    ((uint32_t(__stdcall*)(TimeZoneInfo*))imp_GetTimeZoneInformation)(&tz);
    int bias = tz.bias;
    double value = (double)*(int64_t*)&t;
    bias = bias * 0xffff15a0;
    *localTZA = bias;
    value = value * real_408f400000000000 + (double)(uint32_t)*(uint16_t*)((uint8_t*)&t + 8);
    *timeValue = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_GetCurrentTimeValue

// @f4 0x142192780  Scaleform/gfx/as3/obj/as3_obj_function.cpp:803
// src: PC_PDB_2019 0x142192780 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_String_InitStruct_vftable[];
extern uint8_t str_Function[];
uint8_t* Scaleform_GFx_ASStringManager_CreateConstStringNode(uint8_t*, uint8_t*, uint64_t, uint32_t);
void Scaleform_GFx_ASString_Append_char(uint8_t*, uint8_t*, uint64_t);
void Scaleform_LongFormatter_ctor_ulong(uint8_t*, uint32_t);
void Scaleform_Formatter_dtor(uint8_t*);

uint8_t* Scaleform_GFx_AS3_InstanceTraits_Function_GetFunctionName(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t l78[96];
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* createConstStringNode;
    Scaleform_LongFormatter_ctor_ulong((l78), *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a2 + 0x10) + 0x28) + 0xf0));
    t0 = *(uint64_t*)(self + 0x80);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x208);
    createConstStringNode = Scaleform_GFx_ASStringManager_CreateConstStringNode((uint8_t*)t2, str_Function, (uint64_t)9, 0);
    *(uint64_t*)(a1) = (uint64_t)createConstStringNode;
    *(uint32_t*)(createConstStringNode + 0x18) = (*(uint32_t*)(createConstStringNode + 0x18) + 1);
    *(uint32_t*)(l78 + 0x30) = ((*(uint32_t*)(l78 + 0x30) & 0xfffffff0u) | 0x10);
    ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(l78) + 0x18))((l78));
    v0 = 0xffffffffffffffffull;
    do {
        v0 = (v0 + (uint64_t)1);
    } while ((*(uint8_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(l78 + 0x28) + v0)) != (uint8_t)0x0));
    Scaleform_GFx_ASString_Append_char(a1, (uint8_t*)*(uint64_t*)(l78 + 0x28), v0);
    *(uint64_t*)(l78 + 0x18) = (uint64_t)Scaleform_String_InitStruct_vftable;
    Scaleform_Formatter_dtor((l78));
    return a1;
}

// @f4 0x142192b60  Scaleform/gfx/as3/obj/as3_obj_date.cpp:1077
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Date
{
public:
    uint8_t unknown000[0x40];
    uint32_t unknown040;
    uint8_t unknown044;
    int GetLocalTZA(void) const;
};

int Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA(Date const * object)
{
    uint32_t offset = object->unknown040;
    if (object->unknown044 != 0)
    {
        TIME_ZONE_INFORMATION tz;
        uint32_t result = GetTimeZoneInformation(&tz);
        uint32_t bias = tz.Bias;
        if (result == 1)
            bias += tz.StandardBias;
        else if (result == 2)
            bias += tz.DaylightBias;
        offset = bias * 0xffff15a0;
    }
    return (int)offset;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA

// @f4 0x142192d40  Scaleform/gfx/as3/obj/as3_obj_function.cpp:607
namespace ns_Scaleform_GFx_AS3_InstanceTraits_MethodInd_GetMethodIndName {
// src: PC_PDB_2019 0x142192d40 (Scaleform GFx 4.3.28, AS3_Obj_All.cpp). The stand-ins below carry only what this function
// reads; every offset comes from the image (constructor 0x1421b5960 LongFormatter::LongFormatter, the Formatter family's
// vtables 0x142ec4110 / 0x142ec4190 / 0x142eaf310) and the layouts the development build's symbols give.

extern uint8_t Scaleform_String_InitStruct_vftable[];        // Scaleform::String::InitStruct vftable: the text's buffer base in ~LongFormatter
extern uint8_t str_Function[];        // "Function-" (9 characters)

uint8_t* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* manager, const char* text, uint64_t length, uint32_t flags);   // ASStringManager::CreateConstStringNode
void Scaleform_GFx_ASString_Append_char(void* result, const char* text, uint64_t length);                        // ASString::Append
void Scaleform_LongFormatter_ctor_ulong(void* formatter, unsigned long value);                                   // LongFormatter::LongFormatter
void Scaleform_Formatter_dtor(void* formatter);                                                       // Formatter::~Formatter

namespace Scaleform {

// Scaleform::LongFormatter (96 bytes): Formatter's vtable pointer, the text as a Scaleform::String subobject (+0x18, a
// polymorphic buffer base), the format flags (the radix in the low five bits), the value, the inline text buffer.
struct LongFormatterVTable                     // 0x142ec4110: Formatter's virtual table as LongFormatter sees it
{
    void (*slots[8])(class LongFormatter* self);
};

class LongFormatter
{
public:
    const LongFormatterVTable* vftable;        // +0x00: slot 3 is LongFormatter::Convert
    uint8_t unk08[0x10];                       // +0x08
    void** pBufferVftable;                     // +0x18: the String subobject's vftable (0x142ec4190 while it lives)
    uint8_t unk20[8];                          // +0x20
    const char* pText;                         // +0x28: the formatted text (the inline buffer at +0x5c while short)
    unsigned long Radix : 5;                   // +0x30: bits 0-4 (10 after construction)
    unsigned long unk30 : 27;                  // +0x30: the rest of the format flags
    uint8_t unk34[4];                          // +0x34
    uint64_t Value;                            // +0x38: the number being formatted
    uint8_t unk40[0x1c];                       // +0x40
    char InlineBuffer[4];                      // +0x5c
};

namespace GFx {

// Scaleform::GFx::ASStringNode: the refcount sits at +0x18.
class ASStringNode
{
public:
    uint8_t unk00[0x18];
    unsigned long RefCount;                    // +0x18
};

// Scaleform::GFx::ASString: one pointer to a refcounted string node.
class ASString
{
public:
    ASString() {}
    ASStringNode* pNode;
};

namespace AS3 {

// Scaleform::GFx::AS3::Value (32 bytes): Flags, the Bonus union (not read here) and the value union, which this function
// reads as a 32-bit unsigned; Flags, Bonus and value are the development build's names.
class Value
{
public:
    unsigned long Flags;                       // +0x00
    uint8_t Bonus[8];                          // +0x08: union Extra
    union VU                                   // +0x10
    {
        unsigned long VUInt32;
        uint64_t VUInt64;
        void* pObj;
    } value;
    uint8_t unk18[8];                          // +0x18
};

namespace InstanceTraits {

// The two hops from the traits to the AS3 string manager (nothing else of them is read here).
struct MethodIndHeap { uint8_t unk00[0x10]; struct MethodIndVM* pVM; };   // the traits' memory heap, +0x10 = its VM
struct MethodIndVM { uint8_t unk00[0x208]; void* pStringManager; };       // the VM, +0x208 = GetStringManager()

// Scaleform::GFx::AS3::InstanceTraits::MethodInd (240 bytes): the CTraits base holds the memory heap at +0x80.
class MethodInd
{
public:
    ASString GetMethodIndName(const Value& _this) const;

    uint8_t unk00[0x80];
    MethodIndHeap* pHeap;                      // +0x80
};

// src: PC_PDB_2019 0x142192d40
ASString MethodInd::GetMethodIndName(const Value& _this) const
{
    ASString result;
    LongFormatter f;
    // Q14: the method index is parked in a one-element array before it is handed to the constructor: the original's frame
    // keeps the third parameter's home slot free for the saved rbx (+0x18), which only happens when the load is not the
    // constructor call's own argument.
    unsigned long methodInd[1];
    methodInd[0] = _this.value.VUInt32;
    Scaleform_LongFormatter_ctor_ulong(&f, methodInd[0]);

    ASStringNode* pNode = (ASStringNode*)Scaleform_GFx_ASStringManager_CreateConstStringNode(pHeap->pVM->pStringManager, (const char*)str_Function, 9, 0);
    result.pNode = pNode;
    pNode->RefCount++;

    f.Radix = 16;
    f.vftable->slots[3](&f);                   // LongFormatter::Convert
    // The length of the text, as the original's byte loop counts it: the index starts one below the first character.
    int64_t length = -1;
    do
    {
        length++;
    } while (f.pText[length] != 0);
    Scaleform_GFx_ASString_Append_char(&result, f.pText, (uint64_t)length);

    f.pBufferVftable = (void**)Scaleform_String_InitStruct_vftable;  // ~LongFormatter: the String subobject's base takes over the buffer
    Scaleform_Formatter_dtor(&f);                         // ~Formatter
    return result;
}

}}}}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_MethodInd_GetMethodIndName

// @f4 0x1421944d0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:555
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Thunk_GetThunkName {
// src: PC_PDB_2019 0x1421944d0 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_String_InitStruct_vftable[];
extern uint8_t str_Function[];
uint8_t* Scaleform_GFx_ASStringManager_CreateConstStringNode(uint8_t*, uint8_t*, uint64_t, uint32_t);
void Scaleform_GFx_ASString_Append_char(uint8_t*, uint8_t*, uint64_t);
void Scaleform_LongFormatter_ctor_ulong(uint8_t*, uint32_t);
void Scaleform_Formatter_dtor(uint8_t*);

uint8_t* Scaleform_GFx_AS3_InstanceTraits_Thunk_GetThunkName(uint8_t* self, uint8_t* a1, uint8_t* _this)
{
    uint8_t f[96];
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* createConstStringNode;
    Scaleform_LongFormatter_ctor_ulong((f), *(uint32_t*)(_this + 0x10));
    t0 = *(uint64_t*)(self + 0x80);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x208);
    createConstStringNode = Scaleform_GFx_ASStringManager_CreateConstStringNode((uint8_t*)t2, str_Function, (uint64_t)9, 0);
    *(uint64_t*)(a1) = (uint64_t)createConstStringNode;
    *(uint32_t*)(createConstStringNode + 0x18) = (*(uint32_t*)(createConstStringNode + 0x18) + 1);
    *(uint32_t*)(f + 0x30) = ((*(uint32_t*)(f + 0x30) & 0xfffffff0u) | 0x10);
    ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(f) + 0x18))((f));
    v0 = 0xffffffffffffffffull;
    do {
        v0 = (v0 + (uint64_t)1);
    } while ((*(uint8_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(f + 0x28) + v0)) != (uint8_t)0x0));
    Scaleform_GFx_ASString_Append_char(a1, (uint8_t*)*(uint64_t*)(f + 0x28), v0);
    *(uint64_t*)(f + 0x18) = (uint64_t)Scaleform_String_InitStruct_vftable;
    Scaleform_Formatter_dtor((f));
    return a1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Thunk_GetThunkName

// @f4 0x1421945a0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:712
// src: PC_PDB_2019 0x1421945a0 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_String_InitStruct_vftable[];
extern uint8_t str_Function[];
uint8_t* Scaleform_GFx_ASStringManager_CreateConstStringNode(uint8_t*, uint8_t*, uint64_t, uint32_t);
void Scaleform_GFx_ASString_Append_char(uint8_t*, uint8_t*, uint64_t);
void Scaleform_LongFormatter_ctor_ulong(uint8_t*, uint32_t);
void Scaleform_Formatter_dtor(uint8_t*);

uint8_t* Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_GetThunkName(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t l78[96];
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* createConstStringNode;
    Scaleform_LongFormatter_ctor_ulong((l78), *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a2 + 0x10) + 0x48));
    t0 = *(uint64_t*)(self + 0x80);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x208);
    createConstStringNode = Scaleform_GFx_ASStringManager_CreateConstStringNode((uint8_t*)t2, str_Function, (uint64_t)9, 0);
    *(uint64_t*)(a1) = (uint64_t)createConstStringNode;
    *(uint32_t*)(createConstStringNode + 0x18) = (*(uint32_t*)(createConstStringNode + 0x18) + 1);
    *(uint32_t*)(l78 + 0x30) = ((*(uint32_t*)(l78 + 0x30) & 0xfffffff0u) | 0x10);
    ((void (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(l78) + 0x18))((l78));
    v0 = 0xffffffffffffffffull;
    do {
        v0 = (v0 + (uint64_t)1);
    } while ((*(uint8_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(l78 + 0x28) + v0)) != (uint8_t)0x0));
    Scaleform_GFx_ASString_Append_char(a1, (uint8_t*)*(uint64_t*)(l78 + 0x28), v0);
    *(uint64_t*)(l78 + 0x18) = (uint64_t)Scaleform_String_InitStruct_vftable;
    Scaleform_Formatter_dtor((l78));
    return a1;
}

// @f4 0x1421a3ec0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:1005
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_applyDateArg {
namespace Scaleform { namespace GFx {
namespace NumberUtil { double POSITIVE_INFINITY(); }
namespace AS3 { namespace Instances { namespace fl {
class Date {
    char instanceState[64];
    int LocalTZA;
    bool UseDST;
    double TimeValue;
public:
    enum DateEntry { year, month, day };
    struct DateHolder {
        double entries[3];
        double timeOfDay, zoneAdjustment;
        DateHolder(double time, double tza);
    };
    static double MakeDay(double, double, double);
    void applyDateArg(DateEntry arg, double value, double tza);
};
// src: PC_PDB_2019 0x1421a3ec0
void Date::applyDateArg(DateEntry arg, double value, double tza) {
    DateHolder d(TimeValue, tza);
    d.entries[arg] = value;
    double result = MakeDay(d.entries[0], d.entries[1], d.entries[2]) * 86400000.0 + d.timeOfDay - d.zoneAdjustment;
    union { double value; uint64_t bits; } number;
    number.value = result;
    if ((number.bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL || fabs(result) > 8.64e15)
        TimeValue = NumberUtil::POSITIVE_INFINITY();
    else
        TimeValue = result > 0 ? floor(result) : ceil(result);
}
} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_applyDateArg

// @f4 0x1421a3fa0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:978
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_applyDateArgs {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421a3fa0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
}}}
namespace Scaleform {
namespace GFx {
    typedef Scaleform::Double Double;
}}
namespace Scaleform { namespace GFx {
namespace NumberUtil {
    GFx::Double __cdecl NaN();
    inline bool __stdcall IsNaNOrInfinity(Double v);
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    void SetNumber(Number v)
    {
        Release();
        SetKind(kNumber);
        value = v;
    }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    CheckResult Convert2Number(Number& result) const;
public:
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
private:
    inline
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return VNumber; }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Date : public Instances::fl::Object
    {
    public:
        bool    UseDST;
        Double  TimeValue;
    public:
        enum DateEntry
        {
            Date_Year,
            Date_Month,
            Date_Day,
            Date_Entry_Count
        };
        struct DateHolder
        {
            Double Entries[Date_Entry_Count];
            DateHolder(Double time, Double tza);
            Double MakeDate() const;
        private:
            Double TimeInDay, TZA;
        };
        void            applyDateArgs(Value& result, unsigned argc, const Value* const argv,
                                      DateEntry firstArg, Double tza);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void Date::applyDateArgs(Value& result, unsigned argc, const Value* const argv,
                             DateEntry firstArg, Double tza)
    {
        if (argc > 0)
        {
            DateHolder d(TimeValue, tza);
            if (argc > (unsigned)(Date_Entry_Count-firstArg))
                argc = Date_Entry_Count-firstArg;
            if (!argv[0].Convert2Number(d.Entries[firstArg]))
                return;
            if (argc >= 2)
                if (!argv[1].Convert2Number(d.Entries[firstArg+1]))
                    return;
            if (argc >= 3)
                if (!argv[2].Convert2Number(d.Entries[firstArg+2]))
                    return;
            TimeValue = d.MakeDate();
        }
        result.SetNumber(TimeValue);
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_applyDateArgs

// @f4 0x1421a40e0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:999
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_applyTimeArg {
namespace Scaleform { namespace GFx {

namespace NumberUtil {
double POSITIVE_INFINITY();

inline bool IsNaNOrInfinity(double value)
{
    union { double number; uint64_t bits; } representation;
    representation.number = value;
    const uint64_t exponent = 0x7ff0000000000000ULL;
    return (representation.bits & exponent) == exponent;
}
}

namespace AS3 {
template<int Stat> class RefCountCollector;

template<int Stat> class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();
private:
    // Reconstructed from the collector's list operations.
    RefCountCollector<Stat>* pCollector;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    unsigned RefCount;
};

class Traits;

class Object : public RefCountBaseGC<328>
{
    class UserDataHolder;
    // Inferred from the instance constructor, property lookup and SetUserData.
    Traits* pTraits;
    void* pDynamicAttributeTable;
    UserDataHolder* pUserData;
};

class Instance : public Object {};
namespace Instances { namespace fl {
class Object : public Instance {};

class Date : public Object
{
public:
    enum TimeEntry { Hour, Minute, Second, Millisecond }; // Names inferred from MakeTime.
    void applyTimeArg(TimeEntry arg, double value, double tza);

    static double MakeTime(double hour, double minute, double second, double ms);

    static double TimeClip(double time)
    {
        if (NumberUtil::IsNaNOrInfinity(time) || fabs(time) > 8.64e15)
            return NumberUtil::POSITIVE_INFINITY();
        return time > 0.0 ? floor(time) : ceil(time);
    }

    class TimeHolder
    {
    public:
        TimeHolder(double value, double tza);

        // Member names inferred from the constructor and MakeDate.
        double parts[4]; // Indexed hour, minute, second and millisecond components.
        double day;
        double zoneAdjustment;
    };

private:
    int LocalTZA;
    bool UseDST;
    double TimeValue;
};

// src: PC_PDB_2019 0x1421a40e0
void Date::applyTimeArg(TimeEntry arg, double value, double tza)
{
    TimeHolder t(TimeValue, tza);
    t.parts[arg] = value;
    TimeValue = TimeClip(t.day * 86400000.0
                         + MakeTime(t.parts[Hour], t.parts[Minute], t.parts[Second], t.parts[Millisecond])
                         - t.zoneAdjustment);
}

} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_applyTimeArg

// @f4 0x1421a41d0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:953
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_applyTimeArgs {
// src: PC_PDB_2019 0x1421a41d0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, enum values)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (member, constructors, destructor, operator bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (members, KindType, unions, kind helpers, SetNumber, Convert2Number, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                void SetKind(KindType v) { Flags = (Flags & ~0x1fu) | static_cast<unsigned long>(v); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void SetNumber(double v)
                {
                    Release();
                    SetKind(kNumber);
                    value = v;
                }

                CheckResult Convert2Number(double& result) const;

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            ReleaseInternal();
                        }
                    }
                }

                void ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                uint8_t unknown004[0xc];
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (layout)
            class Object
            {
            public:
                virtual ~Object();

                uint8_t unknown008[0x38];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, members, TimeEntry, TimeHolder with its members, constructor and MakeDate, applyTimeArgs)
                    class Date : public Object
                    {
                    public:
                        enum TimeEntry
                        {
                            Time_Hour = 0,
                            Time_Minute = 1,
                            Time_Second = 2,
                            Time_Ms = 3,
                            Time_Entry_Count = 4
                        };

                        struct TimeHolder
                        {
                            TimeHolder(double timeValue, double tza);
                            double MakeDate() const;

                            double Entries[4];
                            double Day;
                            double TZA;
                        };

                        void applyTimeArgs(Value& result, unsigned int argc, const Value* const argv, TimeEntry firstArg, double tza);

                        uint8_t unknown040[0x8];
                        double TimeValue;
                    };

                    void Date::applyTimeArgs(Value& result, unsigned int argc, const Value* const argv, TimeEntry firstArg, double tza)
                    {
                        if (argc > 0)
                        {
                            // the arguments fill the time fields from firstArg on; extra ones are ignored
                            TimeHolder t(TimeValue, tza);
                            if (argc > (unsigned int)(Time_Entry_Count - firstArg))
                            {
                                argc = Time_Entry_Count - firstArg;
                            }

                            if (!argv[0].Convert2Number(t.Entries[firstArg]))
                            {
                                return;
                            }
                            if (argc >= 2)
                            {
                                if (!argv[1].Convert2Number(t.Entries[firstArg + 1]))
                                {
                                    return;
                                }
                            }
                            if (argc >= 3)
                            {
                                if (!argv[2].Convert2Number(t.Entries[firstArg + 2]))
                                {
                                    return;
                                }
                            }
                            if (argc >= 4)
                            {
                                if (!argv[3].Convert2Number(t.Entries[firstArg + 3]))
                                {
                                    return;
                                }
                            }
                            TimeValue = t.MakeDate();
                        }
                        result.SetNumber(TimeValue);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_applyTimeArgs
