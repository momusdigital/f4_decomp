// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_Read.cpp:899 (Reader::Read(TraitTable&, MethodTable&, MethodBodyTable&)),
//      with the declarations it needs from Kernel/SF_Memory.h, Kernel/SF_ArrayBase.h, Kernel/SF_Array.h, GFx/AS3/Abc/AS3_Abc.h
// src: PC_PDB_2019 0x1421b3520
namespace Scaleform {
typedef size_t              UPInt;
typedef unsigned char       UInt8;
typedef long                SInt32;
typedef unsigned long       UInt32;

// src: Scaleform GFx 4.3.28 Kernel/SF_Memory.h (AllocInfo)
struct AllocInfo
{
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
};

// src: Scaleform GFx 4.3.28 Kernel/SF_MemoryHeap.h (MemoryHeap virtual table, slots 0x60 Free and 0x70 AllocAutoHeap)
class MemoryHeap
{
protected:
    virtual ~MemoryHeap();
public:
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void    SetLimitHandler(void* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Memory.h (Memory; pGlobalHeap is Scaleform_Memory_pGlobalHeap)
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void Free(void *p)
    {
        Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Memory.h (NewOverrideBase, the delete operator it defines)
template<int Stat>
class NewOverrideBase
{
public:
    void operator delete(void *p)
    {
        Memory::Free(p);
    }
};

// src: Scaleform GFx 4.3.28 Kernel/SF_ArrayBase.h, Kernel/SF_Array.h (the members this function uses)
struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const
    {
        return Capacity;
    }
private:
    UPInt Capacity;
};

template<class T, int SID>
struct AllocatorLH_POD
{
    static void Construct(void *p, const T& source)
    {
        *(T*)p = source;
    }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T ValueType;
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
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
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy> struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    void Reserve(UPInt newCapacity)
    {
        BaseType::Reserve(this, newCapacity);
    }
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;
    void Reserve(UPInt newCapacity)
    {
        if (newCapacity > Data.GetCapacity())
            Data.Reserve(newCapacity);
    }
    ValueType& At(UPInt index)
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    void PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
    void PopBack(UPInt count = 1)
    {
        Data.Resize(Data.Size - count);
    }
    ValueType& Back()
    {
        return At(Data.Size - 1);
    }
protected:
    ArrayData Data;
};

template<class T, int SID>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, ArrayDefaultPolicy> >
{
};
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
// src: Scaleform GFx 4.3.28 Kernel/SF_Stats.h, GFx/GFx_Stats.h (StatMV_VM_AbcFile_Mem)
enum { StatMV_VM_AbcFile_Mem = 0x152 };

typedef SInt32 SInd;

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_AbcDataBuffer.h, GFx/AS3/Abc/AS3_Abc_Type.h (MiInd, MbiInd)
class MiInd
{
public:
    explicit MiInd(SInd ind = -1) : Ind(ind) {}
    SInd Get() const
    {
        return Ind;
    }
private:
    SInd Ind;
};

class MbiInd
{
public:
    explicit MbiInd(SInd ind = -1) : Ind(ind) {}
    SInd Get() const
    {
        return Ind;
    }
private:
    SInd Ind;
};

template <typename T>
inline int ReadU30(const T*& cp);

// src: Scaleform GFx 4.3.28 GFx/AS3/Abc/AS3_Abc.h (MethodInfo, MethodTable, MethodBodyInfo, MethodBodyTable, TraitTable)
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
    friend class Reader;
private:
    void SetMethodBodyInfoInd(MbiInd ind)
    {
        MethodBodyInfoInd = ind.Get();
    }
public:
    UInt8 Flags;
    SInd  RetTypeInd;
    SInd  MethodBodyInfoInd;
};

class MethodTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
    friend class Reader;
private:
    ArrayLH_POD<MethodInfo*, StatMV_VM_AbcFile_Mem> Info;
};

class TraitTable;

class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<SInd, StatMV_VM_AbcFile_Mem> obj_traits;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/Abc/AS3_Abc_ConstPool.h (StringView)
class StringView
{
private:
    const UInt8* Data;
};

class Code : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    virtual ~Code();
private:
    StringView code;
};

class MethodBodyInfo : public HasTraits
{
public:
    ~MethodBodyInfo();

    class ExceptionInfo
    {
    private:
        UInt32 from;
        UInt32 to;
        UInt32 target;
        UInt32 exc_type_ind;
        UInt32 var_name_ind;
    };
    class Exception : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
    {
    private:
        ArrayLH_POD<ExceptionInfo, StatMV_VM_AbcFile_Mem> info;
    };

    MiInd GetMethodInfoInd() const
    {
        return MiInd(method_info_ind);
    }
private:
    SInd      method_info_ind;
    SInt32    max_stack;
    SInt32    local_reg_count;
    SInt32    init_scope_depth;
    SInt32    max_scope_depth;
    Code      code;
    Exception exception;
};

class MethodBodyTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
    friend class Reader;
private:
    ArrayLH_POD<MethodBodyInfo*, StatMV_VM_AbcFile_Mem> Info;
};

// MethodBodyInfo::MethodBodyInfo() (the constructor the library defines in AS3_Abc.cpp); returns the object
MethodBodyInfo* Scaleform_GFx_AS3_Abc_MethodBodyInfo_ctor(void* memory);

inline bool Read(const UInt8*& ptr, SInt32& v)
{
    v = ReadU30(ptr);
    return true;
}

class Reader : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    bool Read(SInt32& v)
    {
        return Abc::Read(CP, v);
    }
    bool Read(TraitTable& t, MethodBodyInfo& obj);
    bool Read(TraitTable& t, MethodTable& mt, MethodBodyTable& obj);
private:
    const UPInt  Size;
    const UInt8* CP;
};

bool Reader::Read(TraitTable& t, MethodTable& mt, MethodBodyTable& obj)
{
    bool result = true;

    SInd count = 0;
    result = result && Read(count);

    obj.Info.Reserve(count);
    for (SInd i = 0; i < count; ++i)
    {
        // obj.Info stores pointers.
        // Q14: the library writes SF_HEAP_AUTO_NEW(this) MethodBodyInfo(); the constructor is reached by its address here,
        //      so the allocation and the null-checked constructor call are spelled out.
        void* memory = Memory::AllocAutoHeap(this, sizeof(MethodBodyInfo), AllocInfo(StatMV_VM_AbcFile_Mem, __FILE__, __LINE__));
        obj.Info.PushBack(memory ? Scaleform_GFx_AS3_Abc_MethodBodyInfo_ctor(memory) : 0);
        MethodBodyInfo& mbi = *obj.Info.Back();

        result = result && Read(t, mbi);
        if (result)
        {
            // Establish connection between MethodBodyInfo and MethodInfo.
            mt.Info[mbi.GetMethodInfoInd().Get()]->SetMethodBodyInfoInd(MbiInd(i));
        }
        else
        {
            delete obj.Info.Back();
            obj.Info.PopBack();
            break;
        }
    }

    return result;
}
}}}}
