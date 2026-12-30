// Functions of Scaleform/gfx/as3/abc/AS3_Abc_Read in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <atomic>
#include <intrin.h>

// @f4 0x1421b1130  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_ClassInfo {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class ClassInfo;
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b1130
template <>
void ArrayBase<ArrayData<Scaleform::GFx::AS3::Abc::ClassInfo*, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo*, 338>, ArrayDefaultPolicy> >::PushBack(Scaleform::GFx::AS3::Abc::ClassInfo* const& val)
{
    Data.PushBack(val);
}
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_ClassInfo

// @f4 0x1421b11a0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_MetadataInfo {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class MetadataInfo;
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b11a0
template <>
void ArrayBase<ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo*, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo*, 338>, ArrayDefaultPolicy> >::PushBack(Scaleform::GFx::AS3::Abc::MetadataInfo* const& val)
{
    Data.PushBack(val);
}
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_MetadataInfo

// @f4 0x1421b1210  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_MethodBodyInfo {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class MethodBodyInfo;
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b1210
template <>
void ArrayBase<ArrayData<Scaleform::GFx::AS3::Abc::MethodBodyInfo*, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo*, 338>, ArrayDefaultPolicy> >::PushBack(Scaleform::GFx::AS3::Abc::MethodBodyInfo* const& val)
{
    Data.PushBack(val);
}
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_MethodBodyInfo

// @f4 0x1421b1280  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_MethodInfo {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class MethodInfo;
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b1280
template <>
void ArrayBase<ArrayData<Scaleform::GFx::AS3::Abc::MethodInfo*, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo*, 338>, ArrayDefaultPolicy> >::PushBack(Scaleform::GFx::AS3::Abc::MethodInfo* const& val)
{
    Data.PushBack(val);
}
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_MethodInfo

// @f4 0x1421b12f0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_ScriptInfo {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class ScriptInfo;
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b12f0
template <>
void ArrayBase<ArrayData<Scaleform::GFx::AS3::Abc::ScriptInfo*, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo*, 338>, ArrayDefaultPolicy> >::PushBack(Scaleform::GFx::AS3::Abc::ScriptInfo* const& val)
{
    Data.PushBack(val);
}
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_ScriptInfo

// @f4 0x1421b1360  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_TraitInfo {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class TraitInfo;
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b1360
template <>
void ArrayBase<ArrayData<Scaleform::GFx::AS3::Abc::TraitInfo*, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo*, 338>, ArrayDefaultPolicy> >::PushBack(Scaleform::GFx::AS3::Abc::TraitInfo* const& val)
{
    Data.PushBack(val);
}
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_TraitInfo

// @f4 0x1421b13f0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_NamespaceSetInfo {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class NamespaceSetInfo
{
public:
    const unsigned char* Data;
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b13f0
template <>
void ArrayBase<ArrayData<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339>, ArrayDefaultPolicy> >::PushBack(Scaleform::GFx::AS3::Abc::NamespaceSetInfo const& val)
{
    Data.PushBack(val);
}
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_NamespaceSetInfo

// @f4 0x1421b16b0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_ClassInfo {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Abc { class ClassInfo; } } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b16b0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Abc::ClassInfo*, AllocatorLH_POD<GFx::AS3::Abc::ClassInfo*, 338>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Abc::ClassInfo* const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_ClassInfo

// @f4 0x1421b1720  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Abc_MetadataInfo {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Abc { class MetadataInfo; } } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b1720
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Abc::MetadataInfo*, AllocatorLH_POD<GFx::AS3::Abc::MetadataInfo*, 338>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Abc::MetadataInfo* const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Abc_MetadataInfo

// @f4 0x1421b1790  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Abc_MethodBodyInfo {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Abc { class MethodBodyInfo; } } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b1790
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Abc::MethodBodyInfo*, AllocatorLH_POD<GFx::AS3::Abc::MethodBodyInfo*, 338>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Abc::MethodBodyInfo* const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Abc_MethodBodyInfo

// @f4 0x1421b1800  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_MethodInfo {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Abc { class MethodInfo; } } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b1800
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Abc::MethodInfo*, AllocatorLH_POD<GFx::AS3::Abc::MethodInfo*, 338>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Abc::MethodInfo* const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_MethodInfo

// @f4 0x1421b1870  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_ScriptInfo {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Abc { class ScriptInfo; } } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b1870
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Abc::ScriptInfo*, AllocatorLH_POD<GFx::AS3::Abc::ScriptInfo*, 338>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Abc::ScriptInfo* const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_ScriptInfo

// @f4 0x1421b18e0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_TraitInfo {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Abc { class TraitInfo; } } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b18e0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Abc::TraitInfo*, AllocatorLH_POD<GFx::AS3::Abc::TraitInfo*, 338>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Abc::TraitInfo* const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_TraitInfo

// @f4 0x1421b1950  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Item {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class MetadataInfo
{
public:
    class Item
    {
    public:
        long KeyInd;
        long ValueInd;
    };
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b1950
template <>
void ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::MetadataInfo::Item const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Item

// @f4 0x1421b19d0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Multiname_339 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
enum MultinameKind : int;

class Multiname
{
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    Scaleform::GFx::AS3::Abc::MultinameKind Kind;
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b19d0
template <>
void ArrayData<Scaleform::GFx::AS3::Abc::Multiname, AllocatorLH<Scaleform::GFx::AS3::Abc::Multiname, 339>, ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::Multiname const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Multiname_339

// @f4 0x1421b1a60  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_NamespaceInfo {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array storage (SF_Array.h): appending one ABC namespace record.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void InsertMultipleAt(UPInt index, UPInt num, const ValueType& val)
    {
        Data.Resize(Data.Size + num);
        if (index < Data.Size - num)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + num, Data.Data + index, Data.Size - num - index);
        }
        for (UPInt i = 0; i < num; ++i)
            ArrayData::AllocatorType::Construct(Data.Data + index + i, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace GFx { namespace AS3 { namespace Abc {
class NamespaceInfo
{
public:
    NamespaceInfo(const NamespaceInfo& other) : Kind(other.Kind), pName(other.pName), pUri(other.pUri) {}

    int Kind;
    const char* pName;   // field names not known
    const char* pUri;
};
} } }

// src: PC_PDB_2019 0x1421b1a60
template void ArrayData<GFx::AS3::Abc::NamespaceInfo, AllocatorLH<GFx::AS3::Abc::NamespaceInfo, 339>, ArrayDefaultPolicy>::PushBack(const GFx::AS3::Abc::NamespaceInfo& val);

}
}   // namespace ns_Scaleform_ArrayData_PushBack_NamespaceInfo

// @f4 0x1421b1af0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_NamespaceSetInfo {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class NamespaceSetInfo
{
public:
    const unsigned char* Data;
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b1af0
template <>
void ArrayData<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339>, ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::NamespaceSetInfo const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace ns_Scaleform_ArrayData_PushBack_NamespaceSetInfo

// @f4 0x1421b1b60  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_StringView {
namespace Scaleform {

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
    uint64_t GetCapacity() const { return Capacity; }
};

template <class T, int SID> struct AllocatorLH {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    uint64_t Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, uint64_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
    {
        uint64_t oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val);
};

namespace GFx { namespace AS3 { namespace Abc {

class StringView
{
public:
    const unsigned char* Data;
};

}}}

// src: PC_PDB_2019 0x1421b1b60
template <class T, class Allocator, class SizePolicy>
void ArrayData<T, Allocator, SizePolicy>::PushBack(const T& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    new (&this->Data[this->Size - 1]) T(val);
}

typedef GFx::AS3::Abc::StringView StringView_t;
template void ArrayData<StringView_t, AllocatorLH<StringView_t, 339>, ArrayDefaultPolicy>::PushBack(const StringView_t&);

}
}   // namespace ns_Scaleform_ArrayData_PushBack_StringView

// @f4 0x1421b1be0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_ValueDetail {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class ValueDetail
{
public:
    unsigned char Kind;
    long ValueIndex;
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b1be0
template <>
void ArrayData<Scaleform::GFx::AS3::Abc::ValueDetail, AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::ValueDetail const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace ns_Scaleform_ArrayData_PushBack_ValueDetail

// @f4 0x1421b1c60  Scaleform/kernel/sf_array.h:525
namespace ns_Scaleform_ArrayBase_PushDefault_Abc {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat> struct AllocatorLH {};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void PushBack(const T& val)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(this, oldSize + 1);
        T* slot = this->Data + this->Size - 1;
        if (slot)
            *slot = val;
    }
};

template <class D>
struct ArrayBase
{
    D Data;

    typename D::ValueType& PushDefault();
};

namespace GFx { namespace AS3 { namespace Abc {

class MetadataInfo
{
public:
    class Item
    {
    public:
        Item() : a(0), b(0) {}
        int a;
        int b;
    };
};

} } }

}

namespace Scaleform {

template <class T, class Allocator, class SizePolicy>
struct ArrayDataV : ArrayData<T, Allocator, SizePolicy>
{
    typedef T ValueType;
};

typedef ArrayBase<ArrayDataV<GFx::AS3::Abc::MetadataInfo::Item, AllocatorLH<GFx::AS3::Abc::MetadataInfo::Item, 338>, ArrayDefaultPolicy> > MetadataItemArray;

// src: PC_PDB_2019 0x1421b1c60
template <>
GFx::AS3::Abc::MetadataInfo::Item& MetadataItemArray::PushDefault()
{
    GFx::AS3::Abc::MetadataInfo::Item def;
    Data.PushBack(def);
    return Data.Data[Data.Size - 1];
}

}
}   // namespace ns_Scaleform_ArrayBase_PushDefault_Abc

// @f4 0x1421b1ce0  Scaleform/gfx/as3/abc/AS3_Abc.h:1867
uint16_t Scaleform_GFx_AS3_Abc_Read16_unsigned_char(void* self);

bool Scaleform_GFx_AS3_Abc_Reader_Read16(void* self, uint16_t* out)
{
    uint16_t result = Scaleform_GFx_AS3_Abc_Read16_unsigned_char((char*)self + 8);
    *out = result;
    return true;
}

// @f4 0x1421b1f80  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:338
namespace ns_Scaleform_GFx_AS3_Abc_Read_ValueDetail {
struct ValueDetail;
struct Object2;
struct Object3;

struct ValueDetail
{
    uint8_t pad0[0x4];
    int m4;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    unsigned char m0;
};

int Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(void*, void*);

bool Scaleform_GFx_AS3_Abc_Read_ValueDetail(Object2* apArg1, ValueDetail* obj)
{
    obj->m4 = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(apArg1, obj);
    Object3* ptr = apArg1->m0;
    unsigned char value = ptr->m0;
    ptr++;
    apArg1->m0 = ptr;
    bool result = obj->m4 >= 0;
    obj->pad0[0] = value;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Read_ValueDetail

// @f4 0x1421b1fc0  Scaleform/gfx/as3/abc/AS3_Abc.h:1882
struct State;
uint32_t Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(State*);

bool Scaleform_GFx_AS3_Abc_Reader_Read_long(void* self, uint32_t* result)
{
    *result = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char((State*)((char*)self + 8));
    return true;
}

// @f4 0x1421b1fe0  Scaleform/gfx/as3/abc/AS3_Abc.h:1881
struct State;
uint32_t Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(State*);

bool Scaleform_GFx_AS3_Abc_Reader_Read_ulong(void* self, uint32_t* result)
{
    *result = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char((State*)((char*)self + 8));
    return true;
}

// @f4 0x1421b2000  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:831
namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_Code {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
    typedef uint8_t UInt8;

    template<typename T>
    int ReadU30(const T*& cp);

    class StringView
    {
    public:
        StringView(const UInt8* data) : Data(data) {}

        const UInt8* Data;
    };

    class Code
    {
    public:
        virtual ~Code();

        StringView code;
    };

    class Reader
    {
    public:
        Reader(const UInt8* data, size_t size) : Size(size), CP(data) {}

        bool Read(Code& obj);

        const size_t Size;
        const UInt8* CP;
    };

    // The method body is the U30 length followed by that many bytes of code.
    // src: PC_PDB_2019 0x1421b2000
    bool Reader::Read(Code& obj)
    {
        obj.code = StringView(CP);
        CP += ReadU30(CP);
        return true;
    }
} } } }
}   // namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_Code

// @f4 0x1421b2a60  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:864
namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_ExceptionInfo {
struct State;

struct Reader {
    uint64_t unk00;
};

struct ExceptionInfo {
    uint32_t values[5];
};
uint32_t Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(State*);

bool Scaleform_GFx_AS3_Abc_Reader_Read_ExceptionInfo(Reader* stream, ExceptionInfo* obj)
{
    Reader* reader = (Reader*)((char*)stream + 8);
    obj->values[0] = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char((State*)reader);
    obj->values[1] = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char((State*)reader);
    obj->values[2] = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char((State*)reader);
    obj->values[3] = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char((State*)reader);
    obj->values[4] = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char((State*)reader);
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_ExceptionInfo

// @f4 0x1421b2ac0  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:23
namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_File {
struct Reader;
struct File;

struct Reader
{
    uint8_t pad0[0x8];
    unsigned char m8;
    bool Read(File* apArg2);
};

struct File
{
    uint8_t pad0[0x20];
    unsigned short MinorVersion;
    unsigned short MajorVersion;
    uint8_t pad24[0x4];
    unsigned char m28;
    uint8_t pad29[0xb7];
    unsigned char me0;
    uint8_t pade1[0x17];
    unsigned char mf8;
    uint8_t padf9[0x17];
    unsigned char m110;
    uint8_t pad111[0x17];
    unsigned char m128;
    uint8_t pad129[0x17];
    unsigned char m140;
    uint8_t pad141[0x17];
    unsigned char m158;
};

extern "C" unsigned short Scaleform_GFx_AS3_Abc_Read16_unsigned_char(void*);
extern "C" void Scaleform_GFx_AS3_Abc_File_Clear(void*, void*);
extern "C" unsigned char Scaleform_GFx_AS3_Abc_Reader_Read_ConstPool(void*, void*);
extern "C" unsigned char Scaleform_GFx_AS3_Abc_Reader_Read_MethodTable(void*, void*);
extern "C" unsigned char Scaleform_GFx_AS3_Abc_Reader_Read_ClassTable(void*, void*, void*);
extern "C" unsigned char Scaleform_GFx_AS3_Abc_Reader_Read_MethodBodyTable(void*, void*, void*, void*);
extern "C" unsigned char Scaleform_GFx_AS3_Abc_Reader_Read_ScriptTable(void*, void*, void*);
extern "C" unsigned char Scaleform_GFx_AS3_Abc_Reader_Read_MetadataTable(void*, void*, void*);

bool Reader::Read(File* obj)
{
    Scaleform_GFx_AS3_Abc_File_Clear(obj, obj);
    (&obj->MinorVersion)[0] = Scaleform_GFx_AS3_Abc_Read16_unsigned_char(&m8);
    unsigned short minor = Scaleform_GFx_AS3_Abc_Read16_unsigned_char(&m8);
    (&obj->MajorVersion)[0] = minor;
    if (minor == 0x2e && obj->MinorVersion == 0x10)
    {
        if (!Scaleform_GFx_AS3_Abc_Reader_Read_ConstPool(this, &obj->m28))
            goto fail;
        if (!Scaleform_GFx_AS3_Abc_Reader_Read_MethodTable(this, &obj->me0))
            goto fail;
        if (!Scaleform_GFx_AS3_Abc_Reader_Read_MetadataTable(this, &obj->m28, &obj->mf8))
            goto fail;
        if (!Scaleform_GFx_AS3_Abc_Reader_Read_ClassTable(this, &obj->m110, &obj->m128))
            goto fail;
        if (!Scaleform_GFx_AS3_Abc_Reader_Read_ScriptTable(this, &obj->m110, &obj->m140))
            goto fail;
        if (!Scaleform_GFx_AS3_Abc_Reader_Read_MethodBodyTable(this, &obj->m110, &obj->me0, &obj->m158))
            goto fail;
        return true;
    }
fail:
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_File

// @f4 0x1421b2bc0  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:716
namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_Interfaces {
namespace Scaleform {

template <int N>
class NewOverrideBase {};

template<class T, int N> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, int Stat, class Pol>
class ArrayLH_POD : public ArrayDataBase<T, AllocatorLH_POD<T, Stat>, Pol>
{
public:
    typedef ArrayDataBase<T, AllocatorLH_POD<T, Stat>, Pol> BaseType;

    void ResizeNoConstruct(uint64_t newSize)
    {
        if (newSize < this->Size)
        {
            if (newSize < (this->Policy.Capacity >> 1))
                this->Reserve(this, newSize);
        }
        else if (newSize > this->Policy.Capacity)
        {
            this->Reserve(this, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void PushBack(const T& val)
    {
        ResizeNoConstruct(this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

namespace GFx { namespace AS3 { namespace Abc {

template <class T> int ReadU30(const T*& pos);

namespace Instance {
class Interfaces : public NewOverrideBase<338>
{
public:
    ArrayLH_POD<int, 338, ArrayDefaultPolicy> info;
};
}

class Reader : public NewOverrideBase<338>
{
public:
    bool Read(Instance::Interfaces& obj);

    const uint64_t Size;
    const unsigned char* CP;
};

// src: PC_PDB_2019 0x1421b2bc0
bool Reader::Read(Instance::Interfaces& obj)
{
    int count = ReadU30(CP);
    if ((uint64_t)(int64_t)count > obj.info.Policy.Capacity)
        obj.info.Reserve(&obj.info, count);
    for (int i = 0; i < count; ++i)
    {
        int val = ReadU30(CP);
        obj.info.PushBack(val);
    }
    return true;
}

} } } }
}   // namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_Interfaces

// @f4 0x1421b2c80  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:486
namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_Item {
struct Reader {
    uint64_t unk00;
};

struct Item {
    uint32_t first;
    uint32_t second;
};

uint32_t Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(Reader* state);

bool Scaleform_GFx_AS3_Abc_Reader_Read_Item(Reader* state, Item* obj)
{
    Reader* generator = &state[1];
    obj->first = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(generator);
    obj->second = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(generator);
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_Item

// @f4 0x1421b2cc0  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:627
namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_MetaInfo {
namespace Scaleform {

template <int N>
class NewOverrideBase {};

template<class T, int N> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, int Stat, class Pol>
class ArrayLH_POD : public ArrayDataBase<T, AllocatorLH_POD<T, Stat>, Pol>
{
public:
    typedef ArrayDataBase<T, AllocatorLH_POD<T, Stat>, Pol> BaseType;

    void ResizeNoConstruct(uint64_t newSize)
    {
        if (newSize < this->Size)
        {
            if (newSize < (this->Policy.Capacity >> 1))
                this->Reserve(this, newSize);
        }
        else if (newSize > this->Policy.Capacity)
        {
            this->Reserve(this, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void PushBack(const T& val)
    {
        ResizeNoConstruct(this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

namespace GFx { namespace AS3 { namespace Abc {

template <class T> int ReadU30(const T*& pos);

namespace TraitInfo {
class MetaInfo : public NewOverrideBase<338>
{
public:
    ArrayLH_POD<long, 338, ArrayDefaultPolicy> info;
};
}

class Reader : public NewOverrideBase<338>
{
public:
    bool Read(TraitInfo::MetaInfo& obj);

    const uint64_t Size;
    const unsigned char* CP;
};

// src: PC_PDB_2019 0x1421b2cc0
bool Reader::Read(TraitInfo::MetaInfo& obj)
{
    int count = ReadU30(CP);
    if ((uint64_t)(int64_t)count > obj.info.Policy.Capacity)
        obj.info.Reserve(&obj.info, count);
    for (int i = 0; i < count; ++i)
    {
        long val = ReadU30(CP);
        obj.info.PushBack(val);
    }
    return true;
}

} } } }
}   // namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_MetaInfo

// @f4 0x1421b2f60  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:108
namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_NamespaceSetInfo {
namespace Scaleform {

template <int N>
class NewOverrideBase {};

namespace GFx { namespace AS3 { namespace Abc {

template <class T> int ReadU30(const T*& pos);

class NamespaceSetInfo
{
public:
    const unsigned char* Data;
};

class Reader : public NewOverrideBase<338>
{
public:
    bool Read(NamespaceSetInfo& obj);

    const uint64_t Size;
    const unsigned char* CP;
};

// src: PC_PDB_2019 0x1421b2f60
bool Reader::Read(NamespaceSetInfo& obj)
{
    obj.Data = CP;
    unsigned int count = ReadU30(CP);
    unsigned int i = 0;
    bool result = true;
    bool done = false;
    while (!done)
    {
        if (i >= count)
            done = true;
        else if (!ReadU30(CP))
        {
            result = false;
            done = true;
        }
        else
            ++i;
    }
    return result;
}

} } } }
}   // namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_NamespaceSetInfo

// @f4 0x1421b3340  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:679
namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_HasCode {
struct State;

struct HasCode
{
    uint8_t unk00[0x18];
    int32_t index;
};
uint32_t Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(State*);
bool Scaleform_GFx_AS3_Abc_Reader_ReadTraits(void *self, void *key, HasCode *result);

bool Scaleform_GFx_AS3_Abc_Reader_Read_HasCode(void *self, void *t, HasCode *obj)
{
    int index = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char((State*)((char *)self + 8));
    obj->index = index;
    bool found = Scaleform_GFx_AS3_Abc_Reader_ReadTraits(self, t, obj);
    int32_t resultIndex = obj->index;
    return found && resultIndex >= 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_HasCode

// @f4 0x1421b33b0  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:693
namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_TraitTable_Instance {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                class TraitTable;

                struct HasCode
                {
                    uint64_t unk00;
                    uint64_t unk08;
                    uint64_t unk10;
                    uint64_t unk18;
                };

                struct InstanceInterfaces
                {
                    uint64_t unk00;
                    uint64_t unk08;
                };

                class Instance : public HasCode
                {
                public:
                    uint8_t flags;
                    int32_t name_ind;
                    int32_t super_name_ind;
                    int32_t protected_namespace_ind;
                    InstanceInterfaces implemented_interfaces;
                };

                class Reader
                {
                public:
                    uint64_t Size;
                    const uint8_t* CP;

                    bool Read(TraitTable& t, Instance& obj);
                };
            }
        }
    }
}

extern "C" int Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(const uint8_t*& cp);
extern "C" bool Scaleform_GFx_AS3_Abc_Reader_Read_Interfaces(void* reader, void* interfaces);
extern "C" bool Scaleform_GFx_AS3_Abc_Reader_Read_HasCode(void* reader, void* t, void* hasCode);

bool Scaleform::GFx::AS3::Abc::Reader::Read(Scaleform::GFx::AS3::Abc::TraitTable& t,
                                                     Scaleform::GFx::AS3::Abc::Instance& obj)
{
    obj.name_ind = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(CP);
    obj.super_name_ind = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(CP);

    uint8_t flags = *CP;
    ++CP;
    obj.flags = flags;

    bool valid = obj.name_ind >= 0 && obj.super_name_ind >= 0;

    if ((flags & 8) != 0)
    {
        if (valid)
            obj.protected_namespace_ind = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(CP);
        else
            valid = false;
    }
    else if (!valid)
    {
        valid = false;
    }

    if (valid && Scaleform_GFx_AS3_Abc_Reader_Read_Interfaces(this, &obj.implemented_interfaces) && Scaleform_GFx_AS3_Abc_Reader_Read_HasCode(this, &t, &obj))
        return true;
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_TraitTable_Instance

// @f4 0x1421b3460  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:844
namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_TraitTable_MethodBodyInfo {
struct Reader;
struct MethodBodyInfo;

struct Reader
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char Read(void* apArg2, MethodBodyInfo* apArg3);
};

struct MethodBodyInfo
{
    uint8_t pad0[0x18];
    int method_info_ind; // +0x18
    int max_stack; // +0x1c
    int local_reg_count; // +0x20
    int init_scope_depth; // +0x24
    int max_scope_depth; // +0x28
    uint8_t pad2c[0xc];
    void* code_code; // +0x38
    unsigned char m40; // +0x40
};

int Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(void*);
unsigned char Scaleform_GFx_AS3_Abc_Reader_Read_Exception(void*, void*);
unsigned char Scaleform_GFx_AS3_Abc_Reader_ReadTraits(void*, void*, void*);

unsigned char Reader::Read(void* t, MethodBodyInfo* obj)
{
    obj->method_info_ind = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(&m8);
    obj->max_stack = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(&m8);
    obj->local_reg_count = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(&m8);
    obj->init_scope_depth = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(&m8);
    obj->max_scope_depth = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(&m8);
    obj->code_code = m8;
    (*(__int64*)&m8) += (__int64)Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(&m8);
    unsigned char value2;
    if (((Scaleform_GFx_AS3_Abc_Reader_Read_Exception(this, &obj->m40)) != 0 && (Scaleform_GFx_AS3_Abc_Reader_ReadTraits(this, t, obj)) != 0) && obj->method_info_ind >= 0)
    {
        value2 = 1;
    }
    else
    {
        value2 = 0;
    }
    return value2;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_TraitTable_MethodBodyInfo

// @f4 0x1421b36e0  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:797
namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_ScriptInfo {
namespace Scaleform {

template <int N>
class NewOverrideBase {};

struct ArrayDefaultPolicy {};

template <class T, int Stat, class Policy>
class ArrayLH_POD
{
public:
    T* Data;
    uint64_t Size;
    uint64_t Policy_;
};

namespace GFx { namespace AS3 { namespace Abc {

template <class T> int ReadU30(const T*& pos);

class TraitTable : public NewOverrideBase<338>
{
public:
    char data[0x18];
};

class HasCode
{
public:
    ArrayLH_POD<long, 338, ArrayDefaultPolicy> Traits;     // 0x00
};

class ScriptInfo : public HasCode
{
public:
    int MethodInfoInd;                                    // 0x18
};

class Reader : public NewOverrideBase<338>
{
public:
    bool Read(TraitTable& t, ScriptInfo& obj);
    bool ReadTraits(TraitTable& t, ArrayLH_POD<long, 338, ArrayDefaultPolicy>& traits);

    const uint64_t Size;
    const unsigned char* CP;
};

// src: PC_PDB_2019 0x1421b36e0
bool Reader::Read(TraitTable& t, ScriptInfo& obj)
{
    obj.MethodInfoInd = ReadU30(CP);
    if (ReadTraits(t, obj.Traits) && obj.MethodInfoInd >= 0)
        return true;
    return false;
}

} } } }
}   // namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_ScriptInfo

// @f4 0x1421b3910  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:730
namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_StaticInfo {
struct Result;
struct State;

struct StaticInfo
{
    uint8_t unk00[0x18];
    int32_t method_info_ind;
};
uint32_t Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(State*);
bool Scaleform_GFx_AS3_Abc_Reader_ReadTraits(void*,void*,Result*);

bool Scaleform_GFx_AS3_Abc_Reader_Read_StaticInfo(void *self, void *t, StaticInfo *obj)
{
    int index = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char((State*)((char *)self + 8));
    obj->method_info_ind = index;
    bool found = Scaleform_GFx_AS3_Abc_Reader_ReadTraits(self, t, (Result*)obj);
    int32_t resultIndex = obj->method_info_ind;
    return found && resultIndex >= 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_StaticInfo

// @f4 0x1421b3970  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:451
extern "C" int Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(__int64);
extern "C" void Scaleform_GFx_AS3_Abc_StringView_ToStringDataPtr(__int64, __int64);
extern "C" __int64 Scaleform_ArrayBase_PushDefault(__int64);
extern "C" int Scaleform_ArrayDataBase_Reserve_Item(__int64, __int64, __int64);

bool Scaleform_GFx_AS3_Abc_Reader_Read_ConstPool_MetadataInfo(__int64 self, __int64 cp, __int64 obj)
{
    struct { __int64 q[2]; } lframe;

    __int64 v1008;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1017;
    __int64 v1026;
    __int64 v1027;

    __int64 v1029;
    __int64 v1043;
    __int64 v1044;
    __int64 v1045;
    unsigned int v1050;
    __int64 v1059;
    bool v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;

    __int64 v1093;
    __int64 v1094;
    unsigned int v1099;
    __int64 v1109;
    __int64 v1110;

    unsigned int v1116;
    __int64 t17;
    __int64 t3;
    v1008 = (__int64)((__int64)(self) + (__int64)8);
    __int64 v1009;
    v1009 = (__int64)((__int64)(obj));
    v1010 = (__int64)((__int64)(cp));
    v1011 = (__int64)(v1008);
    v1012 = (unsigned int)((unsigned int)0);
    v1017 = (int)Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char((__int64)(v1011));
    __int64 v1028;
    if (v1017 == (unsigned int)0) {
        *(__int64*)((char*)(v1009)) = (__int64)(v1012);
        *(__int64*)((char*)(v1009) + 8) = (__int64)(v1012);
    } else {
        v1026 = (unsigned int)(v1017);
        v1027 = (__int64)(*(__int64*)((char*)(v1010) + 64));
        v1028 = (__int64)((__int64)&lframe);
        t3 = (__int64)(v1026 << (int)3);
        v1029 = (__int64)(v1027 + t3);
        Scaleform_GFx_AS3_Abc_StringView_ToStringDataPtr((__int64)(v1029), (__int64)(v1028));
        v1043 = lframe.q[0];
        v1044 = lframe.q[1];
        std::atomic_signal_fence(std::memory_order_seq_cst);
        *(__int64*)((char*)(v1009)) = (__int64)(v1043);
        *(__int64*)((char*)(v1009) + 8) = (__int64)(v1044);
    }
    v1045 = (__int64)(v1008);
    v1050 = (int)Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char((__int64)(v1045));
    v1059 = (__int64)(v1009 + (__int64)16);
    v1060 = true;
    v1062 = (unsigned int)(v1050);
    v1061 = (__int64)((int)(v1050));
    if ((unsigned __int64)(v1061) > (unsigned __int64)*(__int64*)((char*)(v1059) + 16)) {
        v1063 = (__int64)(v1061);
        v1064 = (__int64)(v1059);
        v1065 = (__int64)(v1059);
        Scaleform_ArrayDataBase_Reserve_Item((__int64)(v1065), (__int64)(v1064), (__int64)(v1063));
    }
    __int64 pushDefault;
    if ((int)((unsigned int)(v1062)) > (int)0) {
        __int64 v1079;
        do {
            v1079 = (__int64)(v1059);
            pushDefault = (__int64)Scaleform_ArrayBase_PushDefault((__int64)(v1079));
            v1093 = (__int64)(pushDefault);
            if (v1060) {
                v1094 = (__int64)(v1008);
                v1099 = (int)Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char((__int64)(v1094));
                *(int*)((char*)(v1093)) = (int)(v1099);
                v1060 = true;
            } else {
                v1060 = false;
            }
            v1062 = (__int64)(v1062 - (__int64)1);
        } while (v1062 != (__int64)0);
    }
    __int64 v1111;
    if (v1061 > (__int64)0) {
        do {
            v1109 = (__int64)(*(__int64*)((char*)(v1059)));
            t17 = (__int64)(v1012 << (int)3);
            v1110 = (__int64)(v1109 + t17);
            if (v1060) {
                v1111 = (__int64)(v1008);
                v1116 = (int)Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char((__int64)(v1111));
                *(int*)((char*)(v1110) + 4) = (int)(v1116);
                v1060 = true;
            } else {
                v1060 = false;
            }
            v1012 = (__int64)(v1012 + (__int64)1);
        } while (v1012 < v1061);
    }
    return v1060;
}

// @f4 0x1421b3c30  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:130
namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_Multiname {
extern int Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(const unsigned char *&cursor);

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
enum NameKind {
    QName, RTQName, MultinameKind, RTQNameL = 5, MultinameL,
    QNameA = 8, RTQNameA, MultinameA, RTQNameLA = 13, MultinameLA,
    TypeName = 16, InvalidName = 32
};
class Multiname {
public:
    int nameSpace, typeParameter, name;
    NameKind kind;
};
class ConstPool {
public:
    char precedingPools[0x88];
    Multiname *names;
};
class Reader {
public:
    const unsigned char *start, *cursor;
    bool Read(const ConstPool &pool, Multiname &out);
    bool readIndex(int &out) { out = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(cursor); return true; }
};

bool Reader::Read(const ConstPool &cp, Multiname &obj) {
    bool ok = true;
    NameKind kind;
    const unsigned char byte = *cursor;
    ++cursor;
    switch (byte) {
    case 7: kind = QName; break;
    case 13: kind = QNameA; break;
    case 15: kind = RTQName; break;
    case 16: kind = RTQNameA; break;
    case 17: kind = RTQNameL; break;
    case 18: kind = RTQNameLA; break;
    case 9: kind = MultinameKind; break;
    case 27: kind = MultinameL; break;
    case 14: kind = MultinameA; break;
    case 28: kind = MultinameLA; break;
    case 29: kind = TypeName; break;
    default: kind = InvalidName; ok = false; break;
    }
    obj.kind = kind;
    switch (kind) {
    case QName: case QNameA:
        ok = ok && readIndex(obj.nameSpace) && readIndex(obj.name);
        break;
    case RTQName: case RTQNameA:
        ok = ok && readIndex(obj.name);
        break;
    case MultinameKind: case MultinameA:
        ok = ok && readIndex(obj.name) && readIndex(obj.nameSpace);
        break;
    case MultinameL: case MultinameLA:
        ok = ok && readIndex(obj.nameSpace);
        break;
    case TypeName: {
        int index, count;
        ok = ok && readIndex(index);
        if (ok) obj = cp.names[index];
        ok = ok && readIndex(count) && count == 1 && readIndex(obj.typeParameter);
        break;
    }
    }
    if (!ok) obj.kind = InvalidName;
    return ok;
}

} } } }
}   // namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_Multiname

// @f4 0x1421b3eb0  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:64
namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_NamespaceInfo {
extern const char str_empty[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UInt8;
    typedef unsigned long UInt32;

    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}

        const char* pStr;
        UPInt Size;
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                template <typename T>
                int ReadU30(const T*& p);

                enum NamespaceKind
                {
                    NS_Public = 0,
                    NS_Protected = 1,
                    NS_StaticProtected = 2,
                    NS_Private = 3,
                    NS_Explicit = 4,
                    NS_PackageInternal = 5
                };

                enum
                {
                    CONSTANT_PrivateNs = 0x05,
                    CONSTANT_Namespace = 0x08,
                    CONSTANT_PackageNamespace = 0x16,
                    CONSTANT_PackageInternalNs = 0x17,
                    CONSTANT_ProtectedNamespace = 0x18,
                    CONSTANT_ExplicitNamespace = 0x19,
                    CONSTANT_StaticProtectedNs = 0x1A
                };

                class StringView
                {
                public:
                    StringDataPtr ToStringDataPtr() const;

                    const char* pStr;
                };

                class ConstPool
                {
                public:
                    const StringView& GetString(UPInt ind) const { return Strings[ind]; }

                    char pad00[0x40];
                    StringView* Strings;
                };

                class NamespaceInfo
                {
                public:
                    void SetKind(NamespaceKind k) { Kind = k; }

                    NamespaceKind Kind;
                    StringDataPtr NameURI;
                };

                class Reader
                {
                public:
                    UInt8 ReadU8() { return *CP++; }
                    bool Read(const ConstPool& cp, NamespaceInfo& obj);

                    const void* pFile;
                    const UInt8* CP;
                };

                // src: PC_PDB_2019 0x1421b3eb0
                bool Reader::Read(const ConstPool& cp, NamespaceInfo& obj)
                {
                    const UInt8 kind = ReadU8();
                    const StringDataPtr empty(str_empty, 0);
                    const UInt32 name_ind = ReadU30(CP);
                    if (name_ind == 0)
                        obj.NameURI = empty;
                    else
                    {
                        const StringDataPtr s = cp.GetString(name_ind).ToStringDataPtr();
                        obj.NameURI = StringDataPtr(s.pStr, s.Size);
                    }
                    bool ok = true;
                    switch (kind)
                    {
                    case CONSTANT_Namespace:
                    case CONSTANT_PackageNamespace:
                        obj.Kind = NS_Public;
                        break;
                    case CONSTANT_PackageInternalNs:
                        obj.Kind = NS_PackageInternal;
                        break;
                    case CONSTANT_ProtectedNamespace:
                        obj.Kind = NS_Protected;
                        break;
                    case CONSTANT_ExplicitNamespace:
                        obj.Kind = NS_Explicit;
                        break;
                    case CONSTANT_StaticProtectedNs:
                        obj.Kind = NS_StaticProtected;
                        break;
                    case CONSTANT_PrivateNs:
                        obj.Kind = NS_Private;
                        break;
                    default:
                        ok = false;
                        break;
                    }
                    return ok;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_NamespaceInfo

// @f4 0x1421b3fe0  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:48
namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_StringDataPtr {
// src: PC_PDB_2019 0x1421b3fe0
// Scaleform::GFx::AS3::Abc::Reader::Read(ConstPool const&, StringDataPtr&, StringDataPtr const&)
namespace Scaleform {
class StringDataPtr { public: const char* pStr; unsigned __int64 Size; };
namespace GFx { namespace AS3 { namespace Abc {

class ConstPool;
template <class T> int ReadU30(const T*& data);

class Reader {
public:
    const unsigned __int64 Size;
    const unsigned char* CP;
    bool Read(ConstPool const& cp, Scaleform::StringDataPtr& obj, Scaleform::StringDataPtr const& zero_val);
};

class StringView { public: unsigned __int64 Data; Scaleform::StringDataPtr ToStringDataPtr() const; };

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };
template <class T> struct ArrayLH_POD { T* Data; unsigned __int64 Size; ArrayDefaultPolicy Policy; };

class ConstPool {
public:
    unsigned long DoubleCount;
    const unsigned char* Doubles;
    ArrayLH_POD<long> ConstInt;
    ArrayLH_POD<unsigned long> ConstUInt;
    ArrayLH_POD<StringView> ConstStr;
};

inline StringDataPtr Make(const char* p, unsigned __int64 s)
{
    StringDataPtr r;
    r.pStr = p;
    r.Size = s;
    return r;
}

bool Reader::Read(ConstPool const& cp, Scaleform::StringDataPtr& obj, Scaleform::StringDataPtr const& zero_val)
{
    unsigned int i = ReadU30<unsigned char>(CP);
    if (i == 0) { obj = zero_val; return true; }
    Scaleform::StringDataPtr tmp = cp.ConstStr.Data[i].ToStringDataPtr();
    obj = Make(tmp.pStr, tmp.Size);
    return true;
}

} // namespace Abc
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Abc_Reader_Read_StringDataPtr

// @f4 0x1421b4060  Scaleform/gfx/as3/abc/AS3_Abc_Read.cpp:645
namespace ns_Scaleform_GFx_AS3_Abc_Reader_ReadTraits {
// src: PC_PDB_2019 0x1421b4060 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    typedef size_t UPInt;

    // src: PDB 1.10.155 (struct, member StatId, the constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its slots up to AllocAutoHeap)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (struct: a heap address given by an address inside it)
    struct MemAddressPtr
    {
        MemAddressPtr(const void* p) : Ptr(p) {}

        const void* Ptr;
    };

    // src: PDB 1.10.155 (Free, AllocAutoHeap)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }

        static void* AllocAutoHeap(const void* addr, UPInt size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(addr, size, &info);
        }
    };

    // src: PDB 1.10.155 (class template; the new operators that take a heap address, and the delete operators)
    template <int Id>
    class NewOverrideBase
    {
    public:
        static void* operator new(UPInt sz, MemAddressPtr adr)
        {
            return Memory::AllocAutoHeap(adr.Ptr, sz, AllocInfo(Id, 0, 0));
        }

        static void operator delete(void* p) { Memory::Free(p); }
        static void operator delete(void* p, MemAddressPtr) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (struct, member Capacity, GetCapacity, SetCapacity)
    struct ArrayDefaultPolicy
    {
        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }

        UPInt Capacity;
    };

    // src: PDB 1.10.155 (class template; the allocator of the global heap for plain data)
    template <class T, int Id>
    struct AllocatorLH_POD
    {
        static void Free(void* p) { Memory::Free(p); }

        // a plain value is stored by assignment
        static void Construct(void* p, const T& source) { *static_cast<T*>(p) = source; }
    };

    // src: PDB 1.10.155 (class template, members, Reserve, ResizeNoConstruct)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;

            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }

            Size = newSize;
        }

        void PushBack(const T& val)
        {
            ResizeNoConstruct(this, Size + 1);
            AllocT::Construct(Data + Size - 1, val);
        }

        T* Data;
        UPInt Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (class template, the array of plain data in the global heap: the constructor, the destructor, GetSize,
    // Reserve, PushBack, PopBack, Back, operator[])
    template <class T, int Id, class PolicyT>
    class ArrayLH_POD
    {
    public:
        ArrayLH_POD()
        {
            Data.Data = 0;
            Data.Size = 0;
            Data.Policy.Capacity = 0;
        }

        ~ArrayLH_POD() { AllocatorLH_POD<T, Id>::Free(Data.Data); }

        UPInt GetSize() const { return Data.Size; }

        void Reserve(UPInt newCapacity)
        {
            if (newCapacity > Data.Policy.GetCapacity())
                Data.Reserve(this, newCapacity);
        }

        void PushBack(const T& val) { Data.PushBack(val); }

        void PopBack(UPInt count = 1) { Data.ResizeNoConstruct(this, Data.Size - count); }

        T& Back() { return Data.Data[Data.Size - 1]; }

        ArrayDataBase<T, AllocatorLH_POD<T, Id>, PolicyT> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                class TraitTable;

                // src: PDB 1.10.155 (the 30-bit variable-length read of the byte stream)
                template <class T>
                int ReadU30(const T*& cp);

                // src: PDB 1.10.155 (the read of a signed value out of the byte stream)
                inline bool Read(const unsigned char*& ptr, long& v)
                {
                    v = ReadU30(ptr);
                    return true;
                }

                // src: PDB 1.10.155 (class, members Kind and ValueIndex, the constructor)
                class ValueDetail
                {
                public:
                    ValueDetail() : Kind(0), ValueIndex(-1) {}

                private:
                    unsigned char Kind;
                    long ValueIndex;
                };

                // src: PDB 1.10.155 (class, members kind, name_ind, SlotId, Ind, default_value and meta_info, the constructor,
                // the nested MetaInfo with its list of indices)
                class TraitInfo : public NewOverrideBase<338>
                {
                public:
                    TraitInfo() : name_ind(-1), SlotId(-1), Ind(-1) {}

                    class MetaInfo : public NewOverrideBase<338>
                    {
                    private:
                        ArrayLH_POD<long, 338, ArrayDefaultPolicy> info;
                    };

                private:
                    friend class Reader;

                    unsigned char kind;
                    long name_ind;
                    long SlotId;
                    long Ind;
                    ValueDetail default_value;
                    MetaInfo meta_info;
                };

                // src: PDB 1.10.155 (class, member TraitInfos)
                class TraitTable : public NewOverrideBase<338>
                {
                private:
                    friend class Reader;

                    ArrayLH_POD<TraitInfo*, 338, ArrayDefaultPolicy> TraitInfos;
                };

                // src: PDB 1.10.155 (class, member CP, the reads, the out-of-line read of a trait)
                class Reader : public NewOverrideBase<338>
                {
                public:
                    typedef ArrayLH_POD<long, 338, ArrayDefaultPolicy> ObjectTraits;

                    bool ReadTraits(TraitTable& t, ObjectTraits& obj_traits);

                    bool Read(TraitInfo& obj);

                private:
                    unsigned char unknown008[0x8];
                    const unsigned char* CP;

                    bool Read(long& v) { return Abc::Read(CP, v); }
                };

                // src: PC_PDB_2019 0x1421b4060 (function name, parameter names)
                // written after the Scaleform GFx 4.3 source
                bool Reader::ReadTraits(TraitTable& t, ObjectTraits& obj_traits)
                {
                    bool result = true;

                    long count = 0;
                    result = result && Read(count);

                    obj_traits.Reserve(count);
                    t.TraitInfos.Reserve(t.TraitInfos.GetSize() + count);
                    for (int i = 0; i < count; ++i)
                    {
                        obj_traits.PushBack(static_cast<long>(t.TraitInfos.GetSize()));
                        t.TraitInfos.PushBack(new (MemAddressPtr(this)) TraitInfo());

                        result = result && Read(*t.TraitInfos.Back());
                        if (!result)
                        {
                            obj_traits.PopBack();
                            delete t.TraitInfos.Back();
                            t.TraitInfos.PopBack();
                            break;
                        }
                    }

                    return result;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Reader_ReadTraits

// @f4 0x1421b47f0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Item {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class MetadataInfo
{
public:
    class Item
    {
    public:
        long KeyInd;
        long ValueInd;
    };
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b47f0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Abc::MetadataInfo::Item*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Abc::MetadataInfo::Item) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Abc::MetadataInfo::Item*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Abc::MetadataInfo::Item) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Item

// @f4 0x1421b4890  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ValueDetail {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class ValueDetail
{
public:
    unsigned char Kind;
    long ValueIndex;
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b4890
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Abc::ValueDetail, AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Abc::ValueDetail*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Abc::ValueDetail) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Abc::ValueDetail*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Abc::ValueDetail) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ValueDetail

// @f4 0x1421b4ad0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Item {
namespace Scaleform {

template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace GFx { namespace AS3 { namespace Abc { namespace MetadataInfo { class Item; } } } }

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x1421b4ad0
template<>
void ArrayDataBase<GFx::AS3::Abc::MetadataInfo::Item, AllocatorLH<GFx::AS3::Abc::MetadataInfo::Item, 338>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw()
{
    if (newSize < Size)
    {
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Item

// @f4 0x1421b4b30  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ValueDetail {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class ValueDetail
{
public:
    unsigned char Kind;
    long ValueIndex;
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b4b30
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Abc::ValueDetail, AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ValueDetail
