#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <new>
#include <utility>

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the assignments)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefCountPolicy<T>::Acquire(arOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* pOldPtr = pPtr;
        RefCountPolicy<T>::Acquire(aRhs.pPtr);
        pPtr = aRhs.pPtr;
        RefCountPolicy<T>::Release(pOldPtr);
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, SetSize
// with its parameter, operator[] and Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    bool SetSize(unsigned int aiNewSize);

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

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
    class Array;
    class IComplexType;
    class IVirtualMachine;

    // src: PDB 1.10.155 (enumeration RawType: the values; member uData; the static flag)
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

        TypeInfo();

        RawType GetRawType() const;
        bool QIsArrayType() const;
        static bool IsArrayType(RawType aeType);

        static const unsigned __int64 uiComplexTypeIsArrayFlagC = 1;

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: PDB 1.10.155 (TypeInfo's inline members)
    inline TypeInfo::TypeInfo() { uData.pComplexTypeInfo = 0; }
    // src: PDB 1.10.155 (QIsArrayType)
    inline bool TypeInfo::QIsArrayType() const
    {
        return IsArrayType(uData.eRawType) ||
               (static_cast<unsigned int>(uData.eRawType) >= ARRAY_TYPE_MAX &&
                (static_cast<unsigned int>(uData.eRawType) & uiComplexTypeIsArrayFlagC) != 0);
    }

    // src: PDB 1.10.155 (IsArrayType)
    inline bool TypeInfo::IsArrayType(RawType aeType) { return aeType >= ARRAY_OBJECT && aeType <= ARRAY_STRUCT; }

    // src: PDB 1.10.155 (members VarType and uiValue, the destructor, the move assignment with its parameter,
    // AsVar, AsArrayReference, Swap and Cleanup; the size, 0x10)
    class Variable
    {
    public:
        ~Variable() { Cleanup(); }

        Variable& operator=(Variable&& arOther)
        {
            Swap(arOther);
            return *this;
        }

        Variable AsVar() const;
        const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& AsArrayReference() const;

        TypeInfo VarType;
        unsigned __int64 uiValue;

    private:
        void Swap(Variable& arOther)
        {
            TypeInfo kOtherType = arOther.VarType;
            arOther.VarType = VarType;
            VarType = kOtherType;

            unsigned __int64 uiOtherValue = arOther.uiValue;
            arOther.uiValue = uiValue;
            uiValue = uiOtherValue;
        }

        void Cleanup();
    };

    // src: PDB 1.10.155 (base BSIntrusiveRefCounted, the destructor, members; the size, 0x30)
    class Array : public BSIntrusiveRefCounted
    {
    public:
        ~Array();

        TypeInfo ElementType;
        BSSpinLock ElementsLock;
        BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;
    };

    // src: PDB 1.10.155 (member kWrappedVar; the member template GetArrayCopy with its parameters)
    template <class T>
    class ArrayWrapper
    {
    public:
        template <class TAllocator>
        void GetArrayCopy(BSTArray<Variable, TAllocator>& arsArrayOut, IVirtualMachine& arVM) const;

        Variable kWrappedVar;
    };

    // src: PC_PDB_2019 0x1413dde40
    template <>
    template <>
    void ArrayWrapper<Variable>::GetArrayCopy<BSScrapArrayAllocator>(BSTArray<Variable, BSScrapArrayAllocator>& arsArrayOut, IVirtualMachine& arVM) const
    {
        TypeInfo::RawType eRawType = kWrappedVar.VarType.GetRawType();
        if (eRawType == TypeInfo::NONE ||
            ((kWrappedVar.VarType.QIsArrayType() || eRawType == TypeInfo::OBJECT || eRawType == TypeInfo::VAR ||
              eRawType == TypeInfo::STRUCT) &&
             kWrappedVar.uiValue == 0))
        {
            arsArrayOut.Clear(true);
        }
        else
        {
            BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount> spArray(kWrappedVar.AsArrayReference());
            if (spArray)
            {
                spArray->ElementsLock.Lock();
                arsArrayOut.SetSize(spArray->ElementsA.size);
                for (unsigned int uiIndex = 0; uiIndex < spArray->ElementsA.size; ++uiIndex)
                {
                    Variable kArrayElement = spArray->ElementsA[uiIndex].AsVar();  // Q14: the element copy and its std::move, kept for the bytes (the PDB lists no such local; assigned straight from AsVar(), or from the local without std::move, the target DIFFERS)
                    arsArrayOut[uiIndex] = std::move(kArrayElement);
                }
                spArray->ElementsLock.Unlock();
            }
        }
    }
}
