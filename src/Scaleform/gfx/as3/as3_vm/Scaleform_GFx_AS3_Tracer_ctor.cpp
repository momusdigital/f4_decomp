#include "f4_common.h"
#include <new>
#include <string.h>

// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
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

// src: PDB 1.10.155 (Free, Realloc, AllocAutoHeap)
class Memory
{
public:
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void* Realloc(void* p, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void* AllocAutoHeap(const void* p, size_t size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* AllocInHeap(MemoryHeap* pheap, size_t size, const AllocInfo& info) { return pheap->Alloc(size, &info); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (struct, member Capacity, the size policy functions)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}
    size_t GetMinCapacity() const { return 0; }
    size_t GetGranularity() const { return 4; }
    bool NeverShrinking() const { return 0; }
    size_t GetCapacity() const { return Capacity; }
    void SetCapacity(size_t capacity) { Capacity = capacity; }

private:
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the global-heap allocator base: Alloc gives the heap of the array's own address,
// Free and Realloc go to the global heap)
template <int Tag>
class AllocatorBaseLH
{
public:
    enum { StatId = Tag };
    static void* Alloc(const void* pheapAddr, size_t size, const char*, unsigned)
    {
        return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(StatId, 0, 0));
    }
    static void* Realloc(void* p, size_t newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }
    static void Free(void* p) { Memory::Free(p); }
};

// src: PDB 1.10.155 (class template, the dynamic-heap allocator base: Alloc takes the heap itself, Free and Realloc go to the global heap)
template <int Tag>
class AllocatorBaseDH
{
public:
    enum { StatId = Tag };
    static void* Alloc(const void* pheap, size_t size, const char*, unsigned)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheap, size, AllocInfo(StatId, 0, 0));
    }
    static void* Realloc(void* p, size_t newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }
    static void Free(void* p) { Memory::Free(p); }
};

// src: PDB 1.10.155 (class template, construction and destruction of movable objects)
template <class ElemT>
class ConstructorMov
{
public:
    static void Construct(void* p) { ::new (p) ElemT; }
    static void Construct(void* p, const ElemT& source) { ::new (p) ElemT(source); }
    static void ConstructArray(void* p, size_t count)
    {
        for (size_t i = 0; i < count; ++i)
            Construct(p + i);
    }
    static void Destruct(ElemT* p) { p->~ElemT(); }
    static void DestructArray(ElemT* p, size_t count)
    {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~ElemT();
    }
    static bool IsMovable() { return true; }
};

// src: PDB 1.10.155 (class template, construction of plain data: a value is stored by assignment)
template <class ElemT>
class ConstructorPOD
{
public:
    static void Construct(void*) {}
    static void Construct(void* p, const ElemT& source) { *static_cast<ElemT*>(p) = source; }
    static void ConstructArray(void*, size_t) {}
    static void Destruct(ElemT*) {}
    static void DestructArray(ElemT*, size_t) {}
    static bool IsMovable() { return true; }
};

// src: PDB 1.10.155 (struct templates, the allocators over those bases)
template <class ElemT, int Tag>
struct AllocatorDH : AllocatorBaseDH<Tag>, ConstructorMov<ElemT>
{
};

template <class ElemT, int Tag>
struct AllocatorLH_POD : AllocatorBaseLH<Tag>, ConstructorPOD<ElemT>
{
};

template <class ElemT, int Tag>
struct AllocatorDH_POD : AllocatorBaseDH<Tag>, ConstructorPOD<ElemT>
{
};

// src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy; Reserve and ResizeNoConstruct)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;
    typedef AllocT AllocatorType;
    typedef PolicyT SizePolicyType;
    ArrayDataBase() : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        AllocT::DestructArray(Data, Size);
        AllocT::Free(Data);
    }
    size_t GetCapacity() const { return Policy.GetCapacity(); }
    void Reserve(const void* pheapAddr, size_t newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                AllocT::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            size_t gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (AllocT::IsMovable())
                {
                    Data = (ElemT*)AllocT::Realloc(Data, sizeof(ElemT) * newCapacity, "", 0);
                }
                else
                {
                    ElemT* newData = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
                    size_t i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        AllocT::Construct(&newData[i], Data[i]);
                        AllocT::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        AllocT::Destruct(&Data[i]);
                    }
                    AllocT::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;
        if (newSize < oldSize)
        {
            AllocT::DestructArray(Data + newSize, oldSize - newSize);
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
    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, the general array data: the heap is the array's own address)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    void Reserve(size_t newCapacity) { ArrayDataBase<ElemT, AllocT, PolicyT>::Reserve(this, newCapacity); }
    void Resize(size_t newSize)
    {
        size_t oldSize = this->Size;
        ArrayDataBase<ElemT, AllocT, PolicyT>::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const ElemT& val)
    {
        ArrayDataBase<ElemT, AllocT, PolicyT>::ResizeNoConstruct(this, this->Size + 1);
        AllocT::Construct(this->Data + this->Size - 1, val);
    }
};

// src: PDB 1.10.155 (struct template, the array data with a heap pointer)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataDH : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    ArrayDataDH(MemoryHeap* heap) : ArrayDataBase<ElemT, AllocT, PolicyT>(), pHeap(heap) {}
    void Reserve(size_t newCapacity) { ArrayDataBase<ElemT, AllocT, PolicyT>::Reserve(pHeap, newCapacity); }
    void Resize(size_t newSize)
    {
        size_t oldSize = this->Size;
        ArrayDataBase<ElemT, AllocT, PolicyT>::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const ElemT& val)
    {
        ArrayDataBase<ElemT, AllocT, PolicyT>::ResizeNoConstruct(pHeap, this->Size + 1);
        AllocT::Construct(this->Data + this->Size - 1, val);
    }
    const MemoryHeap* pHeap;
};

// src: PDB 1.10.155 (class template, the resizable array over its data)
template <class ArrayDataT>
class ArrayBase
{
public:
    typedef typename ArrayDataT::ValueType ValueType;
    ArrayBase() : Data() {}
    ArrayBase(MemoryHeap* heap) : Data(heap) {}
    size_t GetSize() const { return Data.Size; }
    void Reserve(size_t newCapacity)
    {
        if (newCapacity > Data.GetCapacity())
            Data.Reserve(newCapacity);
    }
    void Clear() { Data.Resize(0); }
    void Resize(size_t newSize) { Data.Resize(newSize); }
    void PushBack(const ValueType& val) { Data.PushBack(val); }
    ValueType& operator[](size_t index) { return Data.Data[index]; }
    const ValueType& operator[](size_t index) const { return Data.Data[index]; }
    ArrayDataT Data;
};

// src: PDB 1.10.155 (class templates, the arrays of plain data and of movable objects)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH_POD : public ArrayBase<ArrayData<ElemT, AllocatorLH_POD<ElemT, Tag>, PolicyT> >
{
};

template <class ElemT, int Tag, class PolicyT>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH_POD<ElemT, Tag>, PolicyT> >
{
public:
    ArrayDH_POD(MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH_POD<ElemT, Tag>, PolicyT> >(heap) {}
};

template <class ElemT, int Tag, class PolicyT>
class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
{
public:
    ArrayDH(MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >(heap) {}
};

// src: PDB 1.10.155 (class, the reference count core: the volatile count at 0x8)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, the reference count base)
class RefCountImpl : public RefCountImplCore
{
public:
    virtual ~RefCountImpl();
};

// src: PDB 1.10.155 (struct template, the allocator of movable objects in the global heap)
template <class ElemT, int Tag>
struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (class template, the array of movable objects in the global heap)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
{
};

// src: PDB 1.10.155 (class template, members pData and BitsCount, Set, Clear and IsSet)
template <class AllocT>
class FixedBitSetBase
{
public:
    void Set(unsigned bitIndex) { pData[bitIndex >> 3] |= (1 << (bitIndex & 7)); }
    void Set(unsigned bitIndex, bool s) { (s) ? Set(bitIndex) : Clear(bitIndex); }
    void Clear(unsigned bitIndex) { pData[bitIndex >> 3] &= ~(1 << (bitIndex & 7)); }
    bool IsSet(unsigned bitIndex) const { return (pData[bitIndex >> 3] & (1 << (bitIndex & 7))) != 0; }

protected:
    unsigned char* pData;
    unsigned BitsCount;
};

// src: PDB 1.10.155 (class template, base)
template <int Tag>
class FixedBitSetDH : public FixedBitSetBase<AllocatorDH<unsigned char, Tag> >
{
};

// src: PDB 1.10.155 (class template, members up to Pages, GetSize)
template <class ElemT, int PageBits, int Growth, int Id>
class ArrayPagedCC
{
public:
    unsigned __int64 GetSize() const { return Size; }

private:
    unsigned char unknown000[0x8];
    unsigned __int64 Size;
    unsigned __int64 NumPages;
    unsigned __int64 MaxPages;
    ElemT** Pages;
    unsigned char unknown028[0x88];
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignments, GetPtr)
template <class T>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(T* p)
    {
        if (p)
            p->AddRef();
        pObject = p;
    }
    Ptr(const Ptr<T>& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    const Ptr<T>& operator=(T* p)
    {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
    bool operator==(const T* p) const { return pObject == p; }
    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

// src: PDB 1.10.155 (class template, the picked reference that the file's virtual functions name)
template <class T>
class Pickable;

// src: PDB 1.10.155 (class template and struct, the intrusive list: the links of a node and the sentinel of the list)
template <class T>
struct ListNode
{
    union
    {
        T* pPrev;
        void* pVoidPrev;
    };
    union
    {
        T* pNext;
        void* pVoidNext;
    };
};

template <class NodeT, class OwnerT>
class List
{
public:
    List()
    {
        Root.pVoidPrev = &Root;
        Root.pVoidNext = &Root;
    }
    void PushBack(NodeT* node)
    {
        node->pPrev = Root.pPrev;
        node->pNext = reinterpret_cast<NodeT*>(&Root);
        Root.pPrev->pNext = node;
        Root.pPrev = node;
    }
    const NodeT* GetFirst() const { return Root.pNext; }
    ListNode<NodeT> Root;
};

// src: PDB 1.10.155 (class, members pStr and Size, ToCStr, GetSize)
class StringDataPtr
{
public:
    StringDataPtr(const StringDataPtr& other) : pStr(other.pStr), Size(other.Size) {}
    const char* ToCStr() const { return pStr; }
    unsigned __int64 GetSize() const { return Size; }

private:
    const char* pStr;
    unsigned __int64 Size;
};

namespace GFx
{
class ASStringManager;

// src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }
    void ReleaseNode();
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode, the string creators;
// CreateConstStringNode stays out of line)
class ASString;

class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
    ASString CreateEmptyString();
    ASString CreateConstString(const char* str);
    ASStringNode* CreateConstStringNode(const char* str, size_t length, unsigned long flags);

private:
    unsigned char unknown000[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
    unsigned char unknown090[0x10];
};

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}
    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->pManager; }
    bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
};

// src: PDB 1.10.155 (class, base, the constructor from a node, the destructor)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

// src: PDB 1.10.155 (the string manager's creators over the built-in string manager's string manager)
inline ASString ASStringManager::CreateEmptyString() { return ASString(&EmptyStringNode); }

inline ASString ASStringManager::CreateConstString(const char* pstr)
{
    return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
}

// src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateConstString,
// CreateEmptyString)
template <class Builtin, unsigned int Count>
class ASStringBuiltinManagerT
{
public:
    ASString CreateConstString(const char* str) const { return pStringManager->CreateConstString(str); }
    ASString CreateEmptyString() const { return pStringManager->CreateEmptyString(); }

private:
    ASStringNodeHolder Builtins[Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;
};

namespace AS3
{
template <int Id>
class RefCountCollector;

class Object;
class Traits;
class SlotInfo;
class VM;
class VMAppDomain;
struct TypeInfo;

namespace InstanceTraits
{
class Traits;
class Thunk;
class ThunkFunction;
class MethodInd;
class VTableInd;
}

namespace ClassTraits
{
class Traits;
class Function;
class ClassClass;

namespace fl
{
class Boolean;
class Number;
class int_;
class uint;
}
}

extern const TypeInfo Scaleform_GFx_AS3_fl_VerifyErrorTI;   // the verify error's type info (src: PDB 1.10.155)

struct ThunkInfo;

namespace Abc
{
// src: PDB 1.10.155 (class, member Ind, the constructor, Get)
class MiInd
{
public:
    MiInd(long ind) : Ind(ind) {}
    long Get() const { return Ind; }

private:
    long Ind;
};
}

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
// Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
// count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
// the PDB lacks the enumerators); the collector links before it are one gap
class ASRefCountCollector;
class STPtr;

template <class T>
class APtr;

template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
    friend class RefCountCollector<Id>;
    friend class ASRefCountCollector;
    friend class Value;
    friend class STPtr;
    template <class Pointee>
    friend class SPtr;
    template <class Pointee>
    friend class APtr;
    template <class Picked>
    friend class Scaleform::Pickable;

private:
    enum States
    {
        State_InUse = 0,
        State_InCycle = 1,
        State_Garbage = 2,
        State_Root = 3,
        State_Removed = 4,
        State_TempInUse = 5
    };

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;

    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return --RefCount & 0x3fffffu; }

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const;
};

// src: PC_PDB_2019 0x1420c5aa0 (function name); defined after its class, as the library's header does
template <int Id>
inline void RefCountBaseGC<Id>::Release() const
{
    if (IsRefCntZero())
        return;

    Decrement();
    ReleaseInternal();
}

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Namespace : public GASRefCountBase
{
public:
    unsigned char unknown028[0x40];
};
}
}

// src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
class WeakProxy : public NewOverrideBase<328>
{
public:
    void AddRef() const { ++RefCount; }
    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }
    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
// GetPtr, AddRef, Release): a pointer with its low bit set holds no reference
template <class T>
class SPtr
{
public:
    SPtr(T* p = 0) : pObject(p) { AddRef(); }
    ~SPtr() { Release(); }
    SPtr& SetPtr(T* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    mutable T* pObject;
};

// src: PDB 1.10.155 (class, base)
class Object : public GASRefCountBase
{
public:
    Traits& GetTraits() const;
    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
// enumerators, TraceNullType, GetKind, SetTraceNullType, SetWith, the reference helpers, AddRef,
// AddRefInternal, Release, ReleaseInternal)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kMethodInd = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };
    enum TraceNullType
    {
        NotNull = 0,
        Null = 1,
        NullOrNot = 2
    };
    Value() : Flags(0), Bonus() {}
    // __forceinline: measured need; as plain inline the movable construction copy and the two push-back copies differ from the game's
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }
    Value(InstanceTraits::Traits& tr, TraceNullType isNull)
        : Flags(kInstanceTraits)
        , value(tr)
    {
        SetTraceNullType(isNull);
        SetWith(false);
    }
    Value(ClassTraits::Traits& tr, TraceNullType isNull)
        : Flags(kClassTraits)
        , value(tr)
    {
        SetTraceNullType(isNull);
        SetWith(false);
    }
    // a vtable index closure's kind carries the index and the traits it belongs to
    Value(long v, const Traits& tr, KindType k)
        : Flags(k)
        , value(v, tr)
    {
    }
    // a number of the machine's integer kind
    explicit Value(long v)
        : Flags(kInt)
        , value(v)
    {
    }
    // a string value; the null string is the null object
    Value(const ASString& v)
        : Flags(kString)
        , value(v.GetNode())
    {
        if (v.IsNull())
        {
            value = static_cast<ASStringNode*>(0);
            SetKind(kObject);
        }
        else
        {
            AddRefString();
        }
    }
    ~Value() { Release(); }
    Value& operator=(const Value& other)
    {
        Assign(other);
        return *this;
    }
    // a copy of another value over this one
    void Assign(const Value& other);
    static const Value& GetUndefined();
    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    const ThunkInfo& AsThunk() const { return *value.VS._1.VThunk; }
    const Traits& GetTraits() const { return *value.VS._2.pTraits; }
    Abc::MiInd GetMethodInfoInd() const { return Abc::MiInd(value.VS._1.VInt); }
    InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.ITr; }
    ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.CTr; }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    // a null object or string value
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    Object* GetObjectA() const { return value.VS._1.VObj; }
    ASStringNode* GetStringNode() const { return value.VS._1.VStr; }

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
    union V1U
    {
        long VInt;
        ASStringNode* VStr;
        Object* VObj;
        const ThunkInfo* VThunk;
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
        VU() {}
        VU(long v) { VS._1.VInt = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(long v, const Traits& tr)
        {
            VS._1.VInt = v;
            VS._2.pTraits = &tr;
        }
        double VNumber;
        VStruct VS;
    };
    // the weak-reference bit is 0x200, the with bit 0x100, the null-type field the two bits from bit 5
    // (literals, the PDB lacks the enumerators)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }
    void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
    void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }
    void SetTraceNullType(TraceNullType v) { Flags = (Flags & ~0x60u) | (static_cast<unsigned long>(v) << 5); }
    void SetWith(bool v) { Flags = (Flags & ~0x100u) | (-static_cast<long>(v) & 0x100); }
    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const
    {
        if (value.VS._1.VObj)
            value.VS._1.VObj->AddRef();
    }
    void AddRefClosure() const
    {
        if (value.VS._2.VObj)
            value.VS._2.VObj->AddRef();
    }
    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            AddRefString();
            break;
        case kNamespace:
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            AddRefObject();
            break;
        case kThunkClosure:
        case kVTableIndClosure:
            AddRefClosure();
            break;
        default:
            break;
        }
    }
    void ReleaseInternal();
    void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
    void ReleaseWeakRef()
    {
        Bonus.pWeakProxy->Release();
        Bonus.pWeakProxy = 0;
        value.VS._1.VObj = 0;
        value.VS._2.VObj = 0;
        SetWeakRef(false);
        SetKind(kUndefined);
    }
    void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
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
    unsigned long Flags;
    Extra Bonus;
    VU value;
};

//BEGIN 1420ae1d0
// src: PC_PDB_2019 0x1420ae1d0 (function name; the static's name v)
// @f4-second-body 0x1420ae1d0
// The one shared undefined value: a single process-wide value object, returned by reference
const Value& Value::GetUndefined()
{
    static Value v;

    return v;
}
//END 1420ae1d0

//BEGIN 1420c6890
// src: PC_PDB_2019 0x1420c6890 (function name)
// @f4-second-body 0x1420c6890
// The reference the value holds let go: a string's node, or the object of an object or a closure value (an
// object pointer with its low bit set holds no reference: only the bit is cleared)
void Value::ReleaseInternal()
{
    switch (GetKind())
    {
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VNs) & 1)
            value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(value.VS._1.VNs) - 1);
        else if (value.VS._1.VNs)
            value.VS._1.VNs->Release();
        break;
    case kObject:
    case kClass:
    case kFunction:
    case kThunkFunction:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VObj) & 1)
            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._1.VObj) - 1);
        else if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        if (reinterpret_cast<unsigned __int64>(value.VS._2.VObj) & 1)
            value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._2.VObj) - 1);
        else if (value.VS._2.VObj)
            value.VS._2.VObj->Release();
        break;
    default:
        break;
    }
}
//END 1420c6890
}
}

namespace GFx
{
namespace AS3
{
class Tracer;

// src: PDB 1.10.155 (classes, the traits: the slot table and the base data are gaps up to the members used)
class Slots
{
    unsigned char unknown000[0x30];
};

class VMAbcFile;

class Traits : public GASRefCountBase, public Slots
{
public:
    enum QNameFormat
    {
        qnfWithColons = 0,
        qnfWithDot = 1
    };
    virtual bool IsGlobal() const;
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat format) const = 0;
    virtual unsigned int GetFixedMemSize() const;
    virtual VMAbcFile* GetFilePtr() const;
    bool IsClassTraits() const { return (Flags & 0x20) != 0; }

private:
    unsigned char unknown058[0x18];
    __int64 Flags;
    unsigned char unknown078[0x50];
};

namespace InstanceTraits
{
// src: PDB 1.10.155 (class, base, member Ns)
class Traits : public AS3::Traits
{
public:
    SPtr<Instances::fl::Namespace> Ns;
};
}

namespace ClassTraits
{
// src: PDB 1.10.155 (class, base, member ITraits, GetInstanceTraits)
class Traits : public AS3::Traits
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.GetPtr(); }

private:
    SPtr<InstanceTraits::Traits> ITraits;
};

// src: PDB 1.10.155 (class, base)
class ClassClass : public Traits
{
};

namespace fl
{
// src: PDB 1.10.155 (classes, base)
class Object : public Traits
{
};

class Boolean : public Traits
{
};

class Number : public Traits
{
};

class int_ : public Traits
{
};

class uint : public Traits
{
};

class String : public Traits
{
};

class Array : public Traits
{
};
}
}

namespace Abc
{
// src: PDB 1.10.155 (enumeration, the multiname kind)
enum MultinameKind
{
    MN_QName = 0,
    MN_QNameA = 8,
    MN_RTQName = 1,
    MN_RTQNameA = 9,
    MN_RTQNameL = 5,
    MN_RTQNameLA = 13,
    MN_Multiname = 2,
    MN_MultinameA = 10,
    MN_MultinameL = 6,
    MN_MultinameLA = 14,
    MN_Typename = 0x10,
    MN_Invalid = 0x20
};

// src: PDB 1.10.155 (enumeration, the kinds of a constant value)
enum ValueKind
{
    CONSTANT_Undefined = 0,
    CONSTANT_Utf8 = 1,
    CONSTANT_Int = 3,
    CONSTANT_UInt = 4,
    CONSTANT_Double = 6,
    CONSTANT_Namespace = 8,
    CONSTANT_True = 11,
    CONSTANT_False = 10,
    CONSTANT_Null = 12,
    CONSTANT_PackageNamespace = 0x16,
    CONSTANT_PackageInternalNs = 0x17,
    CONSTANT_ProtectedNamespace = 0x18,
    CONSTANT_ExplicitNamespace = 0x19,
    CONSTANT_StaticProtectedNs = 0x1a,
    CONSTANT_PrivateNs = 5
};

// src: PDB 1.10.155 (class, member Data, the constructor, ToStringDataPtr and the conversion to it)
class StringView
{
public:
    StringView(const unsigned char* d) : Data(d) {}
    StringDataPtr ToStringDataPtr() const;
    operator StringDataPtr() const { return ToStringDataPtr(); }

    const unsigned char* Data;
};

// src: PDB 1.10.155 (class, the OpCode enumeration and the enumerators the tracer's pushes use, member code,
// GetCode)
class Code : public NewOverrideBase<338>
{
public:
    enum OpCode
    {
        op_throw = 3,
        op_pushnull = 0x20,
        op_pushundefined = 0x21,
        op_pushtrue = 0x26,
        op_pushfalse = 0x27,
        op_pushnan = 0x28,
        op_pushstring = 0x2c,
        op_pushint = 0x2d,
        op_pushuint = 0x2e,
        op_pushdouble = 0x2f
    };
    virtual ~Code();
    StringView GetCode() const { return code; }

private:
    StringView code;
};

class ConstPool;

// src: PDB 1.10.155 (class, the multiname of a type: index, next index, name index and kind, IsAnyType, the
// type tests, which stay out of line)
class Multiname
{
public:
    bool IsAnyType() const { return Kind == MN_QName && NameIndex == 0 && Ind == 0; }
    bool IsBoolean(const ConstPool& cp) const;
    bool IsInt(const ConstPool& cp) const;
    bool IsUInt(const ConstPool& cp) const;
    bool IsNumber(const ConstPool& cp) const;
    bool IsString(const ConstPool& cp) const;
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;
};

// src: PDB 1.10.155 (class, member Ind, the constructor, Get)
class MbiInd
{
public:
    explicit MbiInd(long ind) : Ind(ind) {}
    long Get() const { return Ind; }

private:
    long Ind;
};

// src: PDB 1.10.155 (struct, members Kind and ValueIndex, GetKind, GetIndex)
struct ValueDetail
{
    ValueKind GetKind() const { return static_cast<ValueKind>(Kind); }
    long GetIndex() const { return ValueIndex; }
    unsigned char Kind;
    long ValueIndex;
};

// src: PDB 1.10.155 (struct, members Kind and ValueIndex, GetKind, GetIndex)
struct ConstValue
{
    ValueKind GetKind() const { return static_cast<ValueKind>(Kind); }
    unsigned short GetIndex() const { return ValueIndex; }
    unsigned short Kind;
    unsigned short ValueIndex;
};

// src: PDB 1.10.155 (class, members ParamTypes and OptionalParams, GetOptionalParamCount, GetOptionalParam,
// GetParamType, GetParamCount)
class MethodInfo : public NewOverrideBase<338>
{
public:
    unsigned __int64 GetOptionalParamCount() const { return OptionalParams.GetSize(); }
    const ValueDetail& GetOptionalParam(unsigned __int64 ind) const { return OptionalParams[ind]; }
    const Multiname& GetParamType(const ConstPool& cp, unsigned __int64 ind) const;
    unsigned __int64 GetParamCount() const { return ParamTypes.GetSize(); }
    bool NeedRest() const { return (Flags & 4) != 0; }
    bool NeedArguments() const { return (Flags & 1) != 0; }

private:
    unsigned char Flags;
    long RetTypeInd;
    long MethodBodyInfoInd;
    ArrayLH_POD<unsigned int, 338, ArrayDefaultPolicy> ParamTypes;
    ArrayLH<ValueDetail, 338, ArrayDefaultPolicy> OptionalParams;
    unsigned char unknown040[0x18];
};

// src: PDB 1.10.155 (class, member Info, Get)
class MethodTable : public NewOverrideBase<338>
{
public:
    const MethodInfo& Get(MiInd ind) const { return *Info[ind.Get()]; }

private:
    ArrayLH_POD<MethodInfo*, 338, ArrayDefaultPolicy> Info;
};

// src: PDB 1.10.155 (class, the exception table of a method body: the info array, GetSize, Get)
class HasTraits
{
    unsigned char unknown000[0x18];
};

class MethodBodyInfo : public HasTraits
{
public:
    // src: PDB 1.10.155 (class, members from .. var_name_ind, the constructor and the getters)
    class ExceptionInfo
    {
    public:
        ExceptionInfo(unsigned long from_, unsigned long to_, unsigned long target_, unsigned long exc_type_ind_,
                      unsigned long var_name_ind_);
        unsigned long GetFrom() const { return from; }
        unsigned long GetTo() const { return to; }
        unsigned long GetTargetPos() const { return target; }
        unsigned long GetExceptionTypeInd() const { return exc_type_ind; }
        unsigned long GetVariableNameInd() const { return var_name_ind; }
    private:
        unsigned long from;
        unsigned long to;
        unsigned long target;
        unsigned long exc_type_ind;
        unsigned long var_name_ind;
    };
    class Exception : public NewOverrideBase<338>
    {
    public:
        unsigned __int64 GetSize() const { return info.GetSize(); }
        const ExceptionInfo& Get(unsigned __int64 num) const { return info[num]; }
        ArrayLH_POD<ExceptionInfo, 338, ArrayDefaultPolicy> info;
    };
    const MethodInfo& GetMethodInfo(const MethodTable& m) const { return m.Get(MiInd(method_info_ind)); }
    const Code& GetCode() const { return code; }
    long GetMaxLocalRegisterIndex() const { return local_reg_count; }
    long method_info_ind;
    long max_stack;
    long local_reg_count;
    long init_scope_depth;
    long max_scope_depth;
    unsigned char unknown02c[4];
    Code code;
    Exception exception;
    const Exception& GetException() const { return exception; }
};

// src: PDB 1.10.155 (class, the table of method bodies: Info, GetSize, Get)
class MethodBodyTable : public NewOverrideBase<338>
{
public:
    const MethodBodyInfo& Get(MbiInd ind) const { return *Info[ind.Get()]; }
    ArrayLH_POD<MethodBodyInfo*, 338, ArrayDefaultPolicy> Info;
};

// src: PDB 1.10.155 (class, the constant pool: the multiname array)
class ConstPool : public NewOverrideBase<339>
{
public:
    long GetInt(unsigned __int64 ind) const { return ConstInt[ind]; }
    unsigned long GetUInt(unsigned __int64 ind) const { return ConstUInt[ind]; }
    double GetDouble(unsigned __int64 ind) const;
    const Multiname& GetMultiname(unsigned __int64 ind) const { return const_multiname[ind]; }

private:
    unsigned long DoubleCount;
    const unsigned char* Doubles;
    ArrayLH_POD<long, 339, ArrayDefaultPolicy> ConstInt;
    ArrayLH_POD<unsigned long, 339, ArrayDefaultPolicy> ConstUInt;
    unsigned char unknown040[0x48];
    ArrayLH<Multiname, 339, ArrayDefaultPolicy> const_multiname;
    unsigned char unknown0a0[0x18];
};

inline const Multiname& MethodInfo::GetParamType(const ConstPool& cp, unsigned __int64 ind) const
{
    return cp.GetMultiname(ParamTypes[ind]);
}

// src: PDB 1.10.155 (class, bases, the pool at 0x28 and the table of method bodies at 0x158)
class File : public NewOverrideBase<338>, public RefCountImpl
{
public:
    const ConstPool& GetConstPool() const { return Const_Pool; }
    const MethodTable& GetMethods() const { return Methods; }
    const MethodBodyTable& GetMethodBodyTable() const { return MethodBodies; }

private:
    unsigned char unknown010[0x18];
    ConstPool Const_Pool;
    MethodTable Methods;
    unsigned char unknown0f8[0x60];
    MethodBodyTable MethodBodies;
};
}

// src: PDB 1.10.155 (class, the namespace set that the file's virtual functions name)
class NamespaceSet;

// src: PDB 1.10.155 (struct, members Flags, Name and PkgName, IsBoolean; the other type tests stay out of line)
struct TypeInfo
{
    bool IsBoolean() const { return (PkgName == 0 || PkgName[0] == 0) && strcmp(Name, "Boolean") == 0; }
    bool IsInt() const;
    bool IsUInt() const;
    bool IsNumber() const;
    bool IsString() const;
    unsigned long Flags;
    unsigned short InstanceSize;
    unsigned short ClassMethodNum;
    unsigned short ClassMemberNum;
    unsigned short InstanceMethodNum;
    unsigned short InstanceMemberNum;
    const char* Name;
    const char* PkgName;
    const TypeInfo* Parent;
    const TypeInfo** Implements;
};

// src: PDB 1.10.155 (struct, members ArgType, Name and the packed counts, DefArgValue, the count accessors)
struct ThunkInfo
{
    unsigned __int64 GetMinArgNum() const { return MinArgNum_; }
    unsigned __int64 GetMaxArgNum() const { return MaxArgNum_; }
    unsigned __int64 GetDefArgNum() const { return DefArgNum_; }
    bool HasEllipsis() const { return Ellipsis_ != 0; }
    void (*Method)(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
    const TypeInfo** ArgType;
    const char* Name;
    const char* NamespaceName;
    unsigned __int64 NsKind : 4;
    unsigned __int64 CodeType_ : 2;
    unsigned __int64 MinArgNum_ : 3;
    unsigned __int64 MaxArgNum_ : 12;
    unsigned __int64 Ellipsis_ : 1;
    unsigned __int64 DefArgNum_ : 10;
    const Abc::ConstValue* DefArgValue;
};

extern const char* Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_Strings[];   // GlobalObjectCPP::Strings (src: PDB 1.10.155; no map name)
extern long Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_Ints[];   // GlobalObjectCPP::Ints (src: PDB 1.10.155; no map name)
extern unsigned long Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_UInts[];   // GlobalObjectCPP::UInts (src: PDB 1.10.155; no map name)
extern double Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_Numbers[];   // GlobalObjectCPP::Numbers (src: PDB 1.10.155; no map name)
extern const TypeInfo Scaleform_GFx_AS3_fl_ArgumentErrorTI;   // the argument error's type info, fl::ArgumentErrorTI (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (class, base, member VMRef, GetVM)
class VMFile : public GASRefCountBase
{
public:
    VM& GetVM() const { return VMRef; }

private:
    VM& VMRef;
    unsigned char unknown030[0x68];
};

// src: PDB 1.10.155 (class, base, member File, GetConstPool, GetMethodBody)
class VMAbcFile : public VMFile
{
public:
    const Abc::ConstPool& GetConstPool() const { return File->GetConstPool(); }
    const Abc::MethodTable& GetMethods() const { return File->GetMethods(); }
    const Abc::MethodBodyTable& GetMethodBody() const { return File->GetMethodBodyTable(); }
    const Abc::MethodInfo& GetMethodInfo(Abc::MiInd ind) const { return GetMethods().Get(ind); }

private:
    Ptr<Abc::File> File;
    unsigned char unknown0a0[0x48];
};

// src: PDB 1.10.155 (class, members pFile, MBIIndex, OriginationTraits and Invoker, GetFile,
// GetMethodBodyInfo, GetOriginationTraits, GetInvoker)
class CallFrame
{
public:
    VMAbcFile& GetFile() const { return *pFile; }
    const Abc::MethodBodyInfo& GetMethodBodyInfo() const { return GetFile().GetMethodBody().Get(MBIIndex); }
    const Traits& GetOriginationTraits() const { return *OriginationTraits; }
    const Value& GetInvoker() const { return Invoker; }

private:
    unsigned char unknown000[0x28];
    VMAbcFile* pFile;
    Abc::MbiInd MBIIndex;
    unsigned char unknown038[0x8];
    const Traits* OriginationTraits;
    unsigned char unknown048[0x20];
    Value Invoker;
};

// src: PDB 1.10.155 (struct, members MaxOpStackSize, OpCode and Exception)
struct MethodInfo
{
    unsigned __int64 MaxOpStackSize;
    ArrayLH_POD<unsigned __int64, 338, ArrayDefaultPolicy> OpCode;
    Abc::MethodBodyInfo::Exception Exception;
};

// src: PDB 1.10.155 (enumeration, the built-in string kinds; the enumerators are not used here)
enum BuiltinType
{
};

// src: PDB 1.10.155 (class, base: the string manager of the machine)
class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
{
};

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
class CheckResult
{
public:
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    CheckResult(bool r) : Result(r) {}
    ~CheckResult() {}
    void DoNotCheck() const {}

private:
    bool Result;
};

class FlashUI;

// src: PDB 1.10.155 (class, the nested Error with its constructor; HandleException and IsException;
// Resolve2ClassTraits, ThrowVerifyError, ThrowErrorInternal, the object class of the machine)
class VM
{
public:
    enum ErrorID
    {
        eWrongArgumentCountError = 1063,
        eClassNotFoundError = 1014
    };
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString Message;
    };
    const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);
    // the verify error record is a global type info
    void ThrowVerifyError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_VerifyErrorTI); }
    FlashUI& GetUI() const { return UI; }
    const ArrayPagedCC<CallFrame, 6, 64, 329>& GetCallStack() const { return CallStack; }
    InstanceTraits::Traits& GetITraitsObject() const { return TraitsObject->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsBoolean() const { return TraitsBoolean->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsNumber() const { return TraitsNumber->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsSInt() const { return TraitsInt->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsUInt() const { return TraitsUint->GetInstanceTraits(); }
    ClassTraits::Traits& GetClassTraitsArray() const { return *TraitsArray.GetPtr(); }
    StringManager& GetStringManager() const { return StringManagerRef; }

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
    unsigned char unknown000[0x10];
    StringManager& StringManagerRef;
    unsigned char unknown018[0x8];
    FlashUI& UI;
    unsigned char unknown028[0xc0];
    ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
    unsigned char unknown198[0x40];
    SPtr<ClassTraits::fl::Object> TraitsObject;
    unsigned char unknown1e0[0x10];
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

namespace TR
{
// src: PDB 1.10.155 (class, base, members pTracer, BCP, OpcodeCP, Registers, OpStack, ScopeStack and
// RegistersAlive, the constructor; the field access stays with the tracer)
class State : public NewOverrideBase<2>
{
    friend class AS3::Tracer;

public:
    State(Tracer& tr, unsigned __int64 cp);

private:
    Tracer* pTracer;
    unsigned __int64 BCP;
    unsigned __int64 OpcodeCP;
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    unsigned char unknown038[0x40];
    FixedBitSetDH<341> RegistersAlive;
};

// src: PDB 1.10.155 (class, the node of the list of blocks: the type flags, the state, the origin and the
// stack size, SetCatchBlock, SetTryBlock, GetState, SetInitialized)
class Block : public NewOverrideBase<341>, public ListNode<Block>
{
    friend class AS3::Tracer;

public:
    enum EType
    {
        tUnknown = 0,
        tDead = 1,
        tExcTry = 2,
        tExcCatch = 4,
        tExcFinally = 8,
        tLoopBody = 0x10,
        tLoopCondition = 0x20,
        tSwitchCase = 0x40
    };
    Block(State& st, unsigned __int64 f, EType t)
        : IsInitialized(true), Type(t), State(&st), From(f), CurOpStackSize(0)
    {
    }
    void SetType(EType t) { Type |= t; }
    void SetCatchBlock()
    {
        CurOpStackSize = 1;
        SetType(tExcCatch);
    }
    void SetTryBlock() { SetType(tExcTry); }
    TR::State& GetState() const { return *State; }

private:
    void SetInitialized(bool flag = true) { IsInitialized = flag; }
    unsigned long IsInitialized : 1;
    unsigned long Type;
    TR::State* State;
    unsigned __int64 From;
    unsigned __int64 CurOpStackSize;
};
}

// src: PDB 1.10.155 (class, base, members Done, CF, MI, PosToRecalculate, Orig2newPosMap and Blocks)
class FlashUI
{
public:
    enum OutputMessageType
    {
        Output_Message = 0,
        Output_Error = 1,
        Output_Warning = 2,
        Output_Action = 3
    };
    enum StateType
    {
        sError = 0,
        sBreakpoint = 1,
        sPreStep = 2,
        sStep = 3
    };
    FlashUI() : State(sError), NeedToCheck(false) {}
    virtual ~FlashUI();
    virtual void Output(OutputMessageType, const char*) = 0;
    virtual bool OnOpCode(unsigned __int64) = 0;
    bool NeedToCheckOpCode() const { return NeedToCheck; }
    void SetState(StateType _state) { State = _state; }
    void SetNeedToCheckOpCode(bool flag) { NeedToCheck = flag; }

private:
    StateType State;
    bool NeedToCheck;
};

//BEGIN 14206bf90
// src: PDB 1.10.155 0x14206bf90 (function name; no shared-map name)
// @f4-second-body 0x14206bf90
// written after the Scaleform GFx 4.3 source
// The interface's destructor releases nothing
FlashUI::~FlashUI()
{
}
//END 14206bf90

// src: PDB 1.10.155 (class, base, member Catch)
namespace InstanceTraits
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Catch : public AS3::Traits
{
};
}
}

// src: PDB 1.10.155 (class, base, members Done, Heap, CF, MI, CurrOffset, BCode, pCode, CodeEnd,
// PrintOffset, CurrBlock, OrigOpcodePos, NewOpcodePos, PosToRecalculate, Orig2newPosMap, States, Blocks
// and CatchTraits; the constructor, the destructor, CanBeNull and the private helpers the work uses)
class Tracer : private FlashUI
{
public:
    Tracer(MemoryHeap* heap, const CallFrame& cf, MethodInfo& mi);
    virtual ~Tracer();
    virtual void Output(OutputMessageType, const char*);
    virtual bool OnOpCode(unsigned __int64);
    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const;

private:
    // src: PDB 1.10.155 (struct, members pos and base, the constructor)
    struct Recalculate
    {
        Recalculate(unsigned __int64 p, int b) : pos(p), base(b) {}
        unsigned __int64 pos;
        int base;
    };
    MemoryHeap* GetHeap() const { return Heap; }
    VMAbcFile& GetFile() const { return CF.GetFile(); }
    VM& GetVM() const { return GetFile().GetVM(); }
    const Abc::MethodBodyInfo& GetMethodBodyInfo() const { return CF.GetMethodBodyInfo(); }
    InstanceTraits::Traits& GetObjectType() const { return GetVM().GetITraitsObject(); }
    InstanceTraits::Traits& GetBooleanType() const { return GetVM().GetITraitsBoolean(); }
    InstanceTraits::Traits& GetNumberType() const { return GetVM().GetITraitsNumber(); }
    InstanceTraits::Traits& GetSIntType() const { return GetVM().GetITraitsSInt(); }
    InstanceTraits::Traits& GetUIntType() const { return GetVM().GetITraitsUInt(); }
    bool IsNumberType(const Traits* tr) const { return tr == &GetNumberType(); }
    bool IsSIntType(const Traits* tr) const { return tr == &GetSIntType(); }
    bool IsUIntType(const Traits* tr) const { return tr == &GetUIntType(); }
    bool IsNumericType(const Traits* tr) const { return IsSIntType(tr) || IsUIntType(tr) || IsNumberType(tr); }
    bool IsNotNullableType(const InstanceTraits::Traits* tr) const { return IsNumericType(tr) || tr == &GetBooleanType(); }
    bool Done;
    unsigned char unknown011[0x7];
    MemoryHeap* Heap;
    const CallFrame& CF;
    MethodInfo& MI;
    unsigned __int64 CurrOffset;
    const StringDataPtr BCode;
    const unsigned char* pCode;
    const unsigned __int64 CodeEnd;
    unsigned __int64 PrintOffset;
    TR::Block* CurrBlock;
    ArrayDH_POD<unsigned __int64, 328, ArrayDefaultPolicy> OrigOpcodePos;
    ArrayDH_POD<unsigned __int64, 328, ArrayDefaultPolicy> NewOpcodePos;
    ArrayDH_POD<Recalculate, 328, ArrayDefaultPolicy> PosToRecalculate;
    ArrayDH_POD<unsigned __int64, 328, ArrayDefaultPolicy> Orig2newPosMap;
    ArrayDH<TR::State*, 328, ArrayDefaultPolicy> States;
    List<TR::Block, TR::Block> Blocks;
    ArrayDH<SPtr<InstanceTraits::fl::Catch>, 2, ArrayDefaultPolicy> CatchTraits;
};

//BEGIN 142082bd0
// src: PC_PDB_2019 0x142082bd0 (function name, parameter name)
// @f4-second-body 0x142082bd0
// written after the Scaleform GFx 4.3 source
// Whether a value of the type may be null: the numeric and boolean types hold no reference, so their
// values are never null; every other type may be
Value::TraceNullType Tracer::CanBeNull(const InstanceTraits::Traits& tr) const
{
    return IsNotNullableType(&tr) ? Value::NotNull : Value::NullOrNot;
}
//END 142082bd0

//BEGIN 142063a30
// A tracer is set up for one method body: the code bytes are taken from the body, the output code starts
// empty, and a first state is created whose register file holds the receiver in register zero (a class
// traits receiver, the object type for a constructor function, otherwise the origination type), undefined
// values in the remaining locals, and the declared types of the parameters (a class that cannot be found
// is a verify error and the tracer is left unfinished); a rest or arguments register for the extra
// arguments follows when the method asks for one. The first block is then created for that state.
// src: PC_PDB_2019 0x142063a30 (function name, parameter names)
// written after the Scaleform GFx 4.3 source
Tracer::Tracer(MemoryHeap* heap, const CallFrame& cf, MethodInfo& mi)
    : Done(false)
    , Heap(heap)
    , CF(cf)
    , MI(mi)
    , CurrOffset(0)
    , BCode(cf.GetMethodBodyInfo().GetCode().GetCode())
    , pCode(reinterpret_cast<const unsigned char*>(BCode.ToCStr()))
    , CodeEnd(BCode.GetSize())
    , PrintOffset(0)
    , CurrBlock(0)
    , OrigOpcodePos(heap)
    , NewOpcodePos(heap)
    , PosToRecalculate(heap)
    , Orig2newPosMap(heap)
    , States(heap)
    , CatchTraits(heap)
{
    VM& machine = GetVM();
    SetNeedToCheckOpCode(machine.GetUI().NeedToCheckOpCode());
    SetState(FlashUI::sStep);
    PrintOffset = machine.GetCallStack().GetSize();
    if (PrintOffset)
        --PrintOffset;

    MI.OpCode.Clear();
    MI.OpCode.Reserve(BCode.GetSize());
    Orig2newPosMap.Resize(BCode.GetSize());

    TR::State* state = static_cast<TR::State*>(GetHeap()->Alloc(sizeof(TR::State), 0));
    state = state ? ::new (state) TR::State(*this, 0) : 0;
    States.PushBack(state);

    ArrayDH<Value, 2, ArrayDefaultPolicy>& registers = state->Registers;
    unsigned registerIndex = 0;

    Traits& originTraits = const_cast<Traits&>(CF.GetOriginationTraits());
    if (originTraits.IsClassTraits())
    {
        registers.PushBack(Value(static_cast<ClassTraits::Traits&>(originTraits), Value::NotNull));
    }
    else if (CF.GetInvoker().GetKind() == Value::kFunction)
    {
        registers.PushBack(Value(GetObjectType(), Value::NotNull));
    }
    else
    {
        registers.PushBack(Value(static_cast<InstanceTraits::Traits&>(originTraits), Value::NotNull));
    }
    state->RegistersAlive.Set(registerIndex++);

    const Abc::MethodInfo& abcMethod = GetMethodBodyInfo().GetMethodInfo(GetFile().GetMethods());
    const long maxLocalRegister = GetMethodBodyInfo().GetMaxLocalRegisterIndex();

    for (long i = 1; i < maxLocalRegister; ++i)
        registers.PushBack(Value::GetUndefined());

    const unsigned __int64 paramCount = abcMethod.GetParamCount();
    for (unsigned __int64 i = 0; i < paramCount; ++i)
    {
        const Abc::Multiname& paramType = abcMethod.GetParamType(GetFile().GetConstPool(), i);
        const ClassTraits::Traits* resolvedTraits = machine.Resolve2ClassTraits(GetFile(), paramType);
        if (resolvedTraits)
        {
            InstanceTraits::Traits& paramTraits = resolvedTraits->GetInstanceTraits();
            registers[registerIndex] = Value(paramTraits, CanBeNull(paramTraits));
            state->RegistersAlive.Set(registerIndex++);
        }
        else
        {
            machine.ThrowVerifyError(VM::Error(VM::eClassNotFoundError, machine));
            return;
        }
    }

    if (abcMethod.NeedRest())
    {
        InstanceTraits::Traits& arrayTraits = machine.GetClassTraitsArray().GetInstanceTraits();  // Q14: the array type's instance traits, kept for the bytes (the PDB lists no such local); 2160 B and identical with it, 2160 B but 44 bytes differ without; 2160 B identical with it, without it also 2160 B but 44 B differ
        registers[registerIndex] = Value(arrayTraits, Value::NotNull);
        state->RegistersAlive.Set(registerIndex++);
    }
    else if (abcMethod.NeedArguments())
    {
        InstanceTraits::Traits& arrayTraits = machine.GetClassTraitsArray().GetInstanceTraits();  // Q14: the array type's instance traits, kept for the bytes (the PDB lists no such local); 2160 B and identical with it, 2160 B but 44 bytes differ without; 2160 B identical with it, without it also 2160 B but 44 B differ
        registers[registerIndex] = Value(arrayTraits, Value::NotNull);
        state->RegistersAlive.Set(registerIndex++);
    }

    TR::Block* block = static_cast<TR::Block*>(GetHeap()->Alloc(sizeof(TR::Block), 0));
    block = block ? ::new (block) TR::Block(*state, 0, TR::Block::tUnknown) : 0;
    Blocks.PushBack(block);
}
//END 142063a30

}
}
}
