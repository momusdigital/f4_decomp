// Functions of Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1422ad810  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:938
namespace ns_Scaleform_GFx_AS3_VectorBase_DeleteMultipleAt_long {
struct Object;
struct Object2;
struct Vector_uint;
struct Elem;

struct Object
{
    uint8_t pad0[0x18];
    uint32_t* volatile m18;
    uint64_t m20;
    uint64_t m28;
};

struct Object2
{
    uint64_t m0;
};

struct Elem
{
    uint32_t value;
};

extern Object2* Scaleform_Memory_pGlobalHeap;

__declspec(noalias) void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_PushBack(Vector_uint*, uint32_t);

__forceinline void Help_1(Object2* alloc, uint32_t* data)
{
    uint64_t* vtable = (uint64_t*)alloc->m0;
    ((void(__stdcall*)(Object2*, uint32_t*))vtable[12])(alloc, data);
}

static inline void DestructArray(Elem* p, uint64_t count)
{
    for (; count > 0; count--)
        (p++)->~Elem();
}

void Scaleform_GFx_AS3_VectorBase_DeleteMultipleAt_long(Object* apArg1, uint64_t pos, uint64_t count, Vector_uint* deleted)
{
    uint64_t i = 0;
    if (count != 0)
    {
        uint64_t byteOffset = pos * 4;
        do
        {
            if (i + pos >= (&apArg1->m20)[0])
                break;
            uint32_t* data = (&apArg1->m18)[0];
            Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_PushBack(deleted, *(uint32_t*)((uint8_t*)data + byteOffset));
            i++;
            byteOffset += 4;
        } while (i < count);
    }

    const uint64_t& size = (&apArg1->m20)[0];
    if (size == count)
    {
        if (size != 0 && ((&apArg1->m28)[0] & ~1ULL) > 0)
        {
            uint32_t* data = (&apArg1->m18)[0];
            if (data != 0)
            {
                Help_1(Scaleform_Memory_pGlobalHeap, data);
                (&apArg1->m18)[0] = 0;
            }
            (&apArg1->m28)[0] = 0;
        }
        DestructArray((Elem*)0, size);
        uint64_t n = count;
        do
        {
            (&apArg1->m20)[0] = 0;
            n = 0;
        } while (n != 0);
        return;
    }

    uint64_t tail = size - pos;
    uint32_t* data = (&apArg1->m18)[0];
    tail = tail - count;
    memmove(data + pos, data + (pos + count), tail * 4);
    (&apArg1->m20)[0] = size - count;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_DeleteMultipleAt_long

// @f4 0x1422ad9d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:938
namespace ns_Scaleform_GFx_AS3_VectorBase_DeleteMultipleAt_ulong {
struct Object;
struct Object2;
struct Vector_uint;
struct Elem;

struct Object
{
    uint8_t pad0[0x18];
    uint32_t* volatile m18;
    uint64_t m20;
    uint64_t m28;
};

struct Object2
{
    uint64_t m0;
};

struct Elem
{
    uint32_t value;
};

extern Object2* Scaleform_Memory_pGlobalHeap;

__declspec(noalias) void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_PushBack(Vector_uint*, uint32_t);

__forceinline void Help_1(Object2* alloc, uint32_t* data)
{
    uint64_t* vtable = (uint64_t*)alloc->m0;
    ((void(__stdcall*)(Object2*, uint32_t*))vtable[12])(alloc, data);
}

static inline void DestructArray(Elem* p, uint64_t count)
{
    for (; count > 0; count--)
        (p++)->~Elem();
}

void Scaleform_GFx_AS3_VectorBase_DeleteMultipleAt_ulong(Object* apArg1, uint64_t pos, uint64_t count, Vector_uint* deleted)
{
    uint64_t i = 0;
    if (count != 0)
    {
        uint64_t byteOffset = pos * 4;
        do
        {
            if (i + pos >= (&apArg1->m20)[0])
                break;
            uint32_t* data = (&apArg1->m18)[0];
            Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_PushBack(deleted, *(uint32_t*)((uint8_t*)data + byteOffset));
            i++;
            byteOffset += 4;
        } while (i < count);
    }

    const uint64_t& size = (&apArg1->m20)[0];
    if (size == count)
    {
        if (size != 0 && ((&apArg1->m28)[0] & ~1ULL) > 0)
        {
            uint32_t* data = (&apArg1->m18)[0];
            if (data != 0)
            {
                Help_1(Scaleform_Memory_pGlobalHeap, data);
                (&apArg1->m18)[0] = 0;
            }
            (&apArg1->m28)[0] = 0;
        }
        DestructArray((Elem*)0, size);
        uint64_t n = count;
        do
        {
            (&apArg1->m20)[0] = 0;
            n = 0;
        } while (n != 0);
        return;
    }

    uint64_t tail = size - pos;
    uint32_t* data = (&apArg1->m18)[0];
    tail = tail - count;
    memmove(data + pos, data + (pos + count), tail * 4);
    (&apArg1->m20)[0] = size - count;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_DeleteMultipleAt_ulong

// @f4 0x1422cf3a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:622
namespace ns_Scaleform_GFx_AS3_VectorBase_long_Unshift {
namespace Scaleform {

struct ArrayDefaultPolicy;
template<class T, int Stat> struct AllocatorDH;
template<class T, class Alloc, class Policy> struct ArrayDataDH
{
    typedef T ValueType;
    T* Data;
    size_t Size;
    void Resize(size_t);
};

template<class Storage> class ArrayBase
{
public:
    void InsertMultipleAt(size_t pos, size_t count, const typename Storage::ValueType& value)
    {
        typedef typename Storage::ValueType T;
        Data.Resize(Data.Size + count);
        if (pos < Data.Size - count)
            memmove(Data.Data + (pos + count), Data.Data + pos, (Data.Size - pos - count) * sizeof(T));
        for (size_t i = 0; i < count; ++i)
            new (Data.Data + pos + i) T(value);
    }
    Storage Data;
};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Stat>, Policy> > {};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    class ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString
{
public:
    ~ASConstString() { pNode->Release(); }
    ASStringNode* pNode;
};
class ASString : public ASConstString {};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    union Extra { void* uiUnknown08; /* meaning unknown */ } Bonus;
    struct VU {
        union {
            long VInt;
            void* Object; // inferred from the object representation
        };
        void* uiUnknown18; // meaning unknown
    } value;
};

namespace ClassTraits {
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const;
};
}

class VM
{
public:
    enum ErrorID { TypeErrorID = 0x40a, FixedVectorErrorID = 0x466 }; // inferred names
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void ThrowSecurityError(const Error& error);
    void ThrowUninitializedError(const Error& error);
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class ArrayBase
{
public:
    CheckResult CheckFixed() const
    {
        if (Fixed) {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::FixedVectorErrorID, vm));
        }
        return !Fixed;
    }

    CheckResult OfCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        for (unsigned int i = 0; i < argc; ++i)
            if (!tr.IsParentTypeOf(VMRef.GetClassTraits(argv[i])))
                return false;
        return true;
    }

    CheckResult CheckCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        if (OfCorrectType(argc, argv, tr))
            return true;
        VM& vm = VMRef;
        vm.ThrowUninitializedError(VM::Error(VM::TypeErrorID, vm));
        return false;
    }

protected:
    virtual unsigned long GetArraySize() const = 0;
    bool Fixed; // inferred name
    VM& VMRef; // inferred name
};

template<class T>
class VectorBase : public ArrayBase
{
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
public:
    void Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr);
};

// src: PC_PDB_2019 0x1422cf3a0
template<class T>
void VectorBase<T>::Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed() || !CheckCorrectType(argc, argv, tr))
        return;
    ValueA.InsertMultipleAt(0, argc, T());
    for (unsigned int i = 0; i < argc; ++i)
        ValueA.Data.Data[i] = argv[i].value.VInt;
}

template void VectorBase<long>::Unshift(unsigned int, const Value* const, const ClassTraits::Traits&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_Unshift

// @f4 0x1422cf500  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:622
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Unshift {
namespace Scaleform {

struct ArrayDefaultPolicy;
template<class T, int Stat> struct AllocatorDH;
template<class T, class Alloc, class Policy> struct ArrayDataDH
{
    typedef T ValueType;
    T* Data;
    size_t Size;
    void Resize(size_t);
};

template<class Storage> class ArrayBase
{
public:
    void InsertMultipleAt(size_t pos, size_t count, const typename Storage::ValueType& value)
    {
        typedef typename Storage::ValueType T;
        Data.Resize(Data.Size + count);
        if (pos < Data.Size - count)
            memmove(Data.Data + (pos + count), Data.Data + pos, (Data.Size - pos - count) * sizeof(T));
        for (size_t i = 0; i < count; ++i)
            new (Data.Data + pos + i) T(value);
    }
    Storage Data;
};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Stat>, Policy> > {};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    class ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString
{
public:
    ~ASConstString() { pNode->Release(); }
    ASStringNode* pNode;
};
class ASString : public ASConstString {};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    union Extra { void* uiUnknown08; /* meaning unknown */ } Bonus;
    struct VU {
        union {
            long VInt;
            unsigned long VUInt;
            void* Object; // inferred from the object representation
        };
        void* uiUnknown18; // meaning unknown
    } value;
};

namespace ClassTraits {
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const;
};
}

class VM
{
public:
    enum ErrorID { TypeErrorID = 0x40a, FixedVectorErrorID = 0x466 }; // inferred names
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void ThrowSecurityError(const Error& error);
    void ThrowUninitializedError(const Error& error);
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class ArrayBase
{
public:
    CheckResult CheckFixed() const
    {
        if (Fixed) {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::FixedVectorErrorID, vm));
        }
        return !Fixed;
    }

    CheckResult OfCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        for (unsigned int i = 0; i < argc; ++i)
            if (!tr.IsParentTypeOf(VMRef.GetClassTraits(argv[i])))
                return false;
        return true;
    }

    CheckResult CheckCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        if (OfCorrectType(argc, argv, tr))
            return true;
        VM& vm = VMRef;
        vm.ThrowUninitializedError(VM::Error(VM::TypeErrorID, vm));
        return false;
    }

protected:
    virtual unsigned long GetArraySize() const = 0;
    bool Fixed; // inferred name
    VM& VMRef; // inferred name
};

template<class T>
class VectorBase : public ArrayBase
{
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
public:
    void Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr);
};

// src: PC_PDB_2019 0x1422cf500
template<class T>
void VectorBase<T>::Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed() || !CheckCorrectType(argc, argv, tr))
        return;
    ValueA.InsertMultipleAt(0, argc, T());
    for (unsigned int i = 0; i < argc; ++i)
        ValueA.Data.Data[i] = argv[i].value.VUInt;
}

template void VectorBase<unsigned long>::Unshift(unsigned int, const Value* const, const ClassTraits::Traits&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Unshift
