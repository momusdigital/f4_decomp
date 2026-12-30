// Functions of bsscript/BSScriptStructTypeInfo in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/BSTArrayConstIterator.h"

// @f4 0x14271a270  bsscript/BSScriptStructTypeInfo.cpp:196
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14271a270 (function name, parameter)
// src: PDB 1.10.155 (class, struct, member, method, enumeration, layout and parameter names of the stand-in types;
// untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}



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

// src: PDB 1.10.155 (members, the constructors, the destructor and the assignments)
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


// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin,
// end, operator[], AddUninitialized, Add and Clear with its parameter)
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

    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = this->QBuffer();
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

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator set here)
enum MEM_CONTEXT
{
    MC_VM_OBJECT = 0x14
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter and Leave with their parameters): the
// thread's memory context (the kit header's thread-local word at TLS offset 0x9c0) is saved and set for the
// scope and put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

class BSTDefaultScatterTable;

// src: PDB 1.10.155 (class BSTHashMap, the size, 0x30; its layout is a gap here)
template <class TKey, class TValue, class THashPolicy>
class BSTHashMap
{
public:
    uint8_t unknown000[0x30];
};

namespace BSScript
{
    class IComplexType;
    class ObjectTypeInfo;
    class StructTypeInfo;

    // src: PDB 1.10.155 (class TypeInfo, its nested enumeration RawType and union, the static flag, and the
    // methods with their parameters)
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
        TypeInfo(const TypeInfo& arOther);
        void MakeNone();

        RawType GetRawType() const;
        bool QIsArrayType() const;
        static bool IsArrayType(RawType aeType);
        static RawType GetArrayType(RawType aeElementType);

        static const unsigned __int64 uiComplexTypeIsArrayFlagC = 1;

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;

    private:
        IComplexType* QComplexTypePtr() const;
    };

    // src: PDB 1.10.155 (base BSIntrusiveRefCounted, the destructor and virtual slot 1; the size, 0x10)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    inline TypeInfo::TypeInfo()
    {
        IComplexType*& typeDestination = uData.pComplexTypeInfo;
        typeDestination = 0;
        uData.eRawType = NONE;
    }
    inline TypeInfo::TypeInfo(const TypeInfo& arOther)
    {
        IComplexType*& typeDestination = uData.pComplexTypeInfo;
        typeDestination = arOther.uData.pComplexTypeInfo;
    }

    inline TypeInfo::RawType TypeInfo::GetRawType() const
    {
        if (static_cast<unsigned int>(uData.eRawType) < ARRAY_TYPE_MAX)
            return uData.eRawType;

        return static_cast<RawType>(QComplexTypePtr()->GetRawType() + (QIsArrayType() ? ARRAY_TYPE_START : 0));
    }

    inline bool TypeInfo::QIsArrayType() const
    {
        RawType eRawType = uData.eRawType;
        return IsArrayType(eRawType) ||
               (static_cast<unsigned int>(eRawType) >= ARRAY_TYPE_MAX &&
                (reinterpret_cast<unsigned __int64>(uData.pComplexTypeInfo) & uiComplexTypeIsArrayFlagC) != 0);
    }

    inline bool TypeInfo::IsArrayType(RawType aeType) { return aeType >= ARRAY_OBJECT && aeType <= ARRAY_STRUCT; }

    inline TypeInfo::RawType TypeInfo::GetArrayType(RawType aeElementType)
    {
        return static_cast<RawType>(aeElementType + ARRAY_TYPE_START);
    }

    inline IComplexType* TypeInfo::QComplexTypePtr() const
    {
        if (IsArrayType(uData.eRawType) ||
            (reinterpret_cast<unsigned __int64>(uData.pComplexTypeInfo) & uiComplexTypeIsArrayFlagC) != 0)
            return (IComplexType*)((unsigned __int64)uData.pComplexTypeInfo & ~uiComplexTypeIsArrayFlagC);
        return uData.pComplexTypeInfo;
    }

    // src: PDB 1.10.155 (members VarType and uiValue, the constructors with their parameters, Assign; the size, 0x10)
    class Variable
    {
    public:
        Variable() : uiValue(0) {}
        Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}

        Variable& operator=(const Variable& arOther)
        {
            VarType = arOther.VarType;
            uiValue = arOther.uiValue;
            return *this;
        }

        TypeInfo VarType;
        unsigned __int64 uiValue;

    private:
        void Assign(const Variable& arOther);

        friend class StructTypeInfo;
    };

    // src: PDB 1.10.155 (base IComplexType, members, the nested struct StructVar and enumeration LinkValidState,
    // the destructor, virtual slot 1 and ConstructInstanceVars with its parameter; the size, 0x70)
    class StructTypeInfo : public IComplexType
    {
    public:
        enum LinkValidState
        {
            NOT_LINKED = 0,
            CURRENTLY_LINKING = 1,
            LINKED_INVALID = 2,
            LINKED_VALID = 3
        };

        struct StructVar
        {
            Variable InitialValue;
            TypeInfo VarType;
            BSFixedString sDocString;
            unsigned int uiUserFlags;
            bool bIsConst;
            uint8_t unknown025[3];
        };

        virtual ~StructTypeInfo();
        virtual TypeInfo::RawType GetRawType() const;

        void ConstructInstanceVars(Variable* apVars) const;

        static const unsigned int uiInvalidMemberVarIndexC;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;
        BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;
        LinkValidState eLinkedValid;
        uint8_t unknown06c[4];
    };
}

// src: PC_PDB_2019 0x14271a270
void BSScript::StructTypeInfo::ConstructInstanceVars(Variable* apVars) const
{
    Variable*& destination = apVars;
    AutoMemContext memContext(MC_VM_OBJECT, false, __FILE__, __LINE__); // Q14: saved memory context, kept for the bytes (the PDB lists no such local)

    for (const StructVar& var : VariablesA)
    {
        TypeInfo::RawType eRawType = var.InitialValue.VarType.GetRawType(); // Q14: initial value's raw type, kept for the bytes (the PDB lists no such local)
        if (eRawType == TypeInfo::NONE ||
            ((var.InitialValue.VarType.QIsArrayType() || eRawType == TypeInfo::OBJECT || eRawType == TypeInfo::VAR ||
              eRawType == TypeInfo::STRUCT) &&
             var.InitialValue.uiValue == 0))
        {
            if (destination)
                new (destination) Variable(var.VarType);
        }
        else if (destination)
        {
            new (destination) Variable();
            destination->Assign(var.InitialValue);
        }
        ++destination;
    }
}
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
