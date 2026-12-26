#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x142742f40 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types)


// src: PDB 1.10.155 (enumeration MEM_CONTEXT: the enumerators)
enum MEM_CONTEXT
{
    MC_VM_SYSTEM = 0x12,
    MC_VM_OBJECT = 0x14,
    MC_VM_TYPES = 0x15
};

// src: PDB 1.10.155 (class AutoMemContext: its member and its guard operations)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = (MEM_CONTEXT)DAT_146a8c9c0;
        DAT_146a8c9c0 = (uint32_t)memContext;
    }

    void Leave() { DAT_146a8c9c0 = (uint32_t)iOldMemContext; }

    ~AutoMemContext() { Leave(); }

    MEM_CONTEXT iOldMemContext;
};

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (the helper namespace and its dummy function)
namespace BSTSmartPointerPrivate
{
    typedef void (__cdecl* IfHelper)();
    void IfHelperDummy();
}

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the assignments)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apRhs) : pPtr(apRhs) { RefCountPolicy<T>::Acquire(apRhs); }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apRhs)
    {
        if (apRhs != pPtr)
        {
            T* pOldPtr = pPtr;
            RefCountPolicy<T>::Acquire(apRhs);
            pPtr = apRhs;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        return *this = aRhs.pPtr;
    }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    operator BSTSmartPointerPrivate::IfHelper() const { return !pPtr ? 0 : &BSTSmartPointerPrivate::IfHelperDummy; }

    T* pPtr;
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin, end, operator[],
// AddUninitialized, Add, Clear with its parameter and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& aValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(aValue);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

namespace BSScript
{
    class IComplexType;
    class ObjectTypeInfo;
    class StructTypeInfo;

    // src: PDB 1.10.155 (enumeration RawType: the values)
    class TypeInfo
    {
    public:
        enum RawType
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            TYPE_MAX = 8,
            ARRAY_TYPE_START = 10,
            ARRAY_OBJECT = 11,
            ARRAY_STRING = 12,
            ARRAY_INT = 13,
            ARRAY_FLOAT = 14,
            ARRAY_BOOL = 15,
            ARRAY_VAR = 0x10,
            ARRAY_STRUCT = 0x11,
            ARRAY_TYPE_MAX = 0x12
        };

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    namespace Internal
    {
        class VirtualMachine;
    }

    class Variable;

    // src: PDB 1.10.155 (base, the size, 0x30, members)
    class Array : public BSIntrusiveRefCounted
    {
        friend class Internal::VirtualMachine;

    public:
        static const unsigned int uiMaxArraySizeC;
        ~Array();

        TypeInfo ElementType;
        BSSpinLock ElementsLock;
        BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;

    private:
        Array(const TypeInfo& aType, unsigned int auiElementCount);
    };


    namespace Internal
    {
        // src: PDB 1.10.155 (class, members)
        class VirtualMachine
        {
        private:
            bool CreateArrayImpl(const TypeInfo& akElementType, unsigned int auiElementCount, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& arNewArray);

            uint8_t unknown000[0xbe80];
        public:
            BSSpinLock kArraysLock;
            unsigned int uiNextArrayToClean;
            BSTArray<BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kArrays;
        };
    }
}

// src: PC_PDB_2019 0x142742f40
bool BSScript::Internal::VirtualMachine::CreateArrayImpl(const TypeInfo& akElementType, unsigned int auiElementCount, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& arNewArray)
{
    AutoMemContext memContext(MC_VM_OBJECT, true, "", 0);
    arNewArray = 0;
    arNewArray = new Array(akElementType, auiElementCount);
    if (arNewArray)
    {
        kArrays.Add(arNewArray);
        return true;
    }
    return false;
}
