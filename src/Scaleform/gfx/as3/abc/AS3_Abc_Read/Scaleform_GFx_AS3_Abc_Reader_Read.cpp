// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_Read.cpp:226 (Reader::Read(ConstPool&)),
//      with the declarations it needs from Kernel/SF_Memory.h, Kernel/SF_Allocator.h, Kernel/SF_Array.h,
//      Kernel/SF_String.h, GFx/AS3/Abc/AS3_Abc_Type.h, GFx/AS3/Abc/AS3_Abc_ConstPool.h, GFx/AS3/Abc/AS3_Abc_Read.h
// src: PC_PDB_2019 0x1421b2030
extern "C" size_t strlen(const char* text);

namespace Scaleform {
typedef size_t              UPInt;
typedef unsigned char       UInt8;
typedef long                SInt32;
typedef unsigned long       UInt32;
}

// src: Scaleform GFx 4.3.28 Kernel/SF_Memory.h (placement new)
inline void* operator new(Scaleform::UPInt, void *ptr)
{
    return ptr;
}
inline void operator delete(void *, void *)
{
}

namespace Scaleform {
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
    static void* Realloc(void *p, UPInt newSize)
    {
        return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize);
    }
    static void Free(void *p)
    {
        Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template<int Stat>
class NewOverrideBase
{
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Allocator.h:131 (AllocatorBaseLH), :313 (ConstructorMov), :466 (AllocatorLH)
template<int SID>
class AllocatorBaseLH
{
public:
    enum { StatId = SID };
    static void* Alloc(const void* pheapAddr, UPInt size, const char*, unsigned)
    {
        return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(StatId, 0, 0));
    }
    static void* Realloc(void* p, UPInt newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }
    static void Free(void *p)
    {
        Memory::Free(p);
    }
};

template<class T>
class ConstructorPOD
{
public:
    static void Construct(void *p, const T& source)
    {
        *(T*)p = source;
    }
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static bool IsMovable() { return true; }
};

template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void Destruct(T* p)
    {
        p->~T();
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() { return true; }
};

template<class T, int SID> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};

// src: Scaleform GFx 4.3.28 Kernel/SF_Array.h (ArrayDefaultPolicy, ArrayDataBase, ArrayData, ArrayBase, ArrayLH, ArrayLH_POD)
struct ArrayDefaultPolicy
{
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt GetCapacity() const
    {
        return Capacity;
    }
private:
    UPInt Capacity;
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T ValueType;
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    // src: Scaleform GFx 4.3.28 Kernel/SF_Array.h:111
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        // Resize the buffer.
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
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, __FILE__, __LINE__);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, __FILE__, __LINE__);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, __FILE__, __LINE__);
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
    void PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
    ValueType& Back()
    {
        return At(Data.Size - 1);
    }
protected:
    ArrayData Data;
};

template<class T, int SID>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, ArrayDefaultPolicy> >
{
};

template<class T, int SID>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, ArrayDefaultPolicy> >
{
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Std.h (SFstrlen)
inline UPInt SFstrlen(const char* str)
{
    return strlen(str);
}

// src: Scaleform GFx 4.3.28 Kernel/SF_String.h (StringDataPtr)
class StringDataPtr
{
public:
    StringDataPtr(const StringDataPtr& p)
        : pStr(p.pStr), Size(p.Size) {}
    StringDataPtr(const char* pstr)
        : pStr(pstr), Size((pstr != 0) ? SFstrlen(pstr) : 0) {}
protected:
    const char* pStr;
    UPInt       Size;
};
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
// src: Scaleform GFx 4.3.28 Kernel/SF_Stats.h, GFx/GFx_Stats.h (StatMV_VM_AbcFile_Mem, StatMV_VM_AbcConstPool_Mem)
enum
{
    StatMV_VM_AbcFile_Mem      = 0x152,
    StatMV_VM_AbcConstPool_Mem = 0x153
};

// src: Scaleform GFx 4.3.28 GFx/AS3/Abc/AS3_Abc_Type.h
enum NamespaceKind
{
    NS_Undefined = -1,
    NS_Public,
    NS_Protected,
    NS_StaticProtected,
    NS_Private,
    NS_Explicit,
    NS_PackageInternal
};
typedef SInt32 SInd;
typedef UInt32 UInd;

// src: Scaleform GFx 4.3.28 GFx/AS3/Abc/AS3_Abc_ConstPool.h (NamespaceInfo, NamespaceSetInfo, Multiname, StringView, ConstPool)
class NamespaceInfo
{
public:
    NamespaceInfo(NamespaceKind k, const StringDataPtr& uri)
    : Kind(k)
    , NameURI(uri)
    {
    }
private:
    NamespaceKind   Kind;
    StringDataPtr   NameURI;
};

class NamespaceSetInfo
{
    friend class Reader;
private:
    const UInt8*    Data;
};

enum MultinameKind
{
    MN_QName        = 0x00
};

class Multiname
{
    friend class Reader;
public:
    static const Multiname& GetAnyType()
    {
        return AnyType;
    }
private:
    // AnyType
    static const Multiname  AnyType;
public:
    SInd            Ind;
    SInd            NextIndex;
    SInd            NameIndex;
    MultinameKind   Kind;
};

class StringView
{
public:
    StringView()
        : Data(&Empty)
    {
    }
    StringView(const UInt8* d)
        : Data(d)
    {
    }
private:
    // Empty
    static const UInt8  Empty;
    const UInt8*        Data;
};

class ConstPool : public NewOverrideBase<StatMV_VM_AbcConstPool_Mem>
{
    friend class Reader;
public:
    typedef ArrayLH_POD<SInt32, StatMV_VM_AbcConstPool_Mem> IntType;
    typedef ArrayLH_POD<UInt32, StatMV_VM_AbcConstPool_Mem> UIntType;
    typedef ArrayLH<Multiname, StatMV_VM_AbcConstPool_Mem> MultinamesType;
    typedef ArrayLH<StringView, StatMV_VM_AbcConstPool_Mem> StringsType;
    typedef ArrayLH<NamespaceInfo, StatMV_VM_AbcConstPool_Mem> NamespaceType;
    typedef ArrayLH_POD<NamespaceSetInfo, StatMV_VM_AbcConstPool_Mem> NamespaceSetType;
private:
    UInt32              DoubleCount;
    const UInt8*        Doubles;
    IntType             ConstInt;
    UIntType            ConstUInt;
    StringsType         ConstStr;
    NamespaceType       ConstNamespace;
    NamespaceSetType    const_ns_set;
    MultinamesType      const_multiname;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/Abc/AS3_Abc_Read.h (ReadU30 and the readers built on it)
template <typename T>
inline int ReadU30(const T*& cp);

template <typename T>
inline UInt32 ReadU32(const T*& cp)
{
    return ReadU30(cp);
}

template <typename T>
inline SInt32 ReadS32(const T*& cp)
{
    return static_cast<SInt32>(ReadU30(cp));
}

inline bool Read(const UInt8*& ptr, UInt32& v)
{
    v = ReadU30(ptr);
    return true;
}

class Reader : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    bool Read(UInt32& v)
    {
        return Abc::Read(CP, v);
    }
    bool Read(const ConstPool& cp, NamespaceInfo& obj);
    // Q14: the library defines this reader in AS3_Abc_Read.cpp:107; the game inlines it here, so its body is
    //      written in the class.
    bool Read(NamespaceSetInfo& obj)
    {
        bool    result = true;
        UInd    entry = 0;
        UInt32  size = 0;

        obj.Data = CP;
        result = result && Read(size);
        for (UInt32 i = 0; result && (i < size); ++i)
        {
            result = result && Read(entry);
            if (!result || (entry <= 0))
                return false;
        }

        return result;
    }
    bool Read(const ConstPool& cp, Multiname& obj);
    bool Read(ConstPool& obj);
private:
    const UPInt     Size;
    const UInt8*    CP;
};

bool Reader::Read(ConstPool& obj)
{
    bool result = true;
    UInt32 number = 0;

    // Read int.
    result = result && Read(number);
    if (result)
    {
        obj.ConstInt.Reserve(number);
        obj.ConstInt.PushBack(0);
        for (UInt32 i = 1; i < number; ++i)
            obj.ConstInt.PushBack(ReadS32(CP));
    }

    // Read uint.
    number = 0;
    result = result && Read(number);
    if (result)
    {
        obj.ConstUInt.Reserve(number);
        obj.ConstUInt.PushBack(0);
        for (UInt32 i = 1; i < number; ++i)
            obj.ConstUInt.PushBack(ReadU32(CP));
    }

    // Read double.
    obj.DoubleCount = 0;
    obj.Doubles = 0;
    result = result && Read(obj.DoubleCount);
    if (result)
    {
        obj.Doubles = CP;
        if (obj.DoubleCount)
            CP += 8 * (obj.DoubleCount - 1);
    }

    // Read string.
    number = 0;
    result = result && Read(number);
    if (result)
    {
        obj.ConstStr.Reserve(number);
        obj.ConstStr.PushBack(StringView());
        for (UInt32 i = 0; number > 0 && i < number - 1; ++i)
        {
            obj.ConstStr.PushBack(StringView(CP));
            const int size = ReadU30(CP);
            CP += size;
        }
    }

    // Read namespace.
    number = 0;
    result = result && Read(number);
    if (result)
    {
        obj.ConstNamespace.Reserve(number);
        obj.ConstNamespace.PushBack(NamespaceInfo(NS_Public, ""));
        for (UInt32 i = 1; i < number; ++i)
        {
            NamespaceInfo info(NS_Public, "");
            result = result && Read(obj, info);
            obj.ConstNamespace.PushBack(info);
        }
    }

    // Read namespace set.
    number = 0;
    result = result && Read(number);
    if (result)
    {
        obj.const_ns_set.Reserve(number);
        obj.const_ns_set.PushBack(NamespaceSetInfo());
        obj.const_ns_set.Back().Data = 0;
        NamespaceSetInfo info;
        for (UInt32 i = 1; i < number; ++i)
        {
            result = result && Read(info);
            obj.const_ns_set.PushBack(info);
        }
    }

    // Read multiname.
    number = 0;
    result = result && Read(number);
    if (result)
    {
        obj.const_multiname.Reserve(number + 1);
        obj.const_multiname.PushBack(Multiname::GetAnyType());
        for (UInt32 i = 1; i < number; ++i)
        {
            Multiname info = {-1, -1, 0, MN_QName};
            result = result && Read(obj, info);
            obj.const_multiname.PushBack(info);
        }
    }

    return result;
}
}}}}
