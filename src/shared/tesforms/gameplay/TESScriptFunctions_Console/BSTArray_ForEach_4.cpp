// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one PrintPapyrusObject passes over the object type's property groups: it keeps the ungrouped group
// in the caller's smart pointer and prints every other group, remembering whether anything was printed.
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure's members,
// layouts)

// src: PDB 1.10.155 (the game's global delete over the memory manager, its parameter)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy (0x140011fe0);
// the game's code inlines it.
inline void* BSTArrayHeapAllocator::QBuffer()
{
    return data;
}

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

namespace BSStringPool
{
struct Entry;
}

// src: PDB 1.10.155 (member, QString); a private stand-in until include/ has it
class BSFixedString
{
public:
    const char* QString() const;

    // two pooled strings are equal when they are the same pool entry
    bool operator==(const BSFixedString& aString) const { return pData == aString.pData; }

private:
    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (member, IncRef and DecRef); the count changed atomically
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire, Release and their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, GetPtr, the copy assignment with its parameter, operator->), the copy assignment after the
// game's own copy (0x14054b260)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pold = pPtr;
            pPtr = RefManager<T>::Acquire(aRhs.pPtr);
            RefManager<T>::Release(pold);
        }
        return *this;
    }

private:
    T* pPtr;
};



// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor);
};

template <class T>
class BSScrapArray;

namespace BSScript
{
class Object;
class ObjectTypeInfo;
class IVirtualMachine;

// src: PDB 1.10.155 (base, member, the destructor, QName); a private stand-in until include/ has it
class PropertyGroupInfo : public BSIntrusiveRefCounted
{
public:
    ~PropertyGroupInfo();

    const BSFixedString& QName() const { return sGroupName; }

private:
    BSFixedString sGroupName;
    uint8_t unknown010[0x28];
};
}

// sUngroupedPropertyGroupNameC (src: PDB 1.10.155), the name of the property group that holds the ungrouped
// properties: a global the shared map does not name, read through its placeholder
extern BSFixedString sUngroupedPropertyGroupNameC_TESScriptFunctions_Console;

// PrintPapyrusObject's header-printing lambda (the closure's name is ours); only
// referred to here
struct PropertyHeaderPrinter4;

// `anonymous namespace'::PrintPapyrusPropertyGroupToConsole<PropertyHeaderPrinter4> (src: PDB 1.10.155, the parameter
// names): an instance of a function template in the anonymous namespace, which the shared map does not name, called
// through its placeholder
bool PrintPapyrusPropertyGroupToConsole_lambda_f87049fc(const BSTSmartPointer<BSScript::Object>& apObj, const BSTSmartPointer<BSScript::ObjectTypeInfo>& apType,
                   const BSTSmartPointer<BSScript::PropertyGroupInfo>& apPropertyGroup, BSScrapArray<BSFixedString>& arVarNamesA,
                   const BSTSmartPointer<BSScript::IVirtualMachine>& apVM, const BSFixedString& asVarMatchPattern,
                   const PropertyHeaderPrinter4& aPrintHeader);

// src: PDB 1.10.155 (the closure's members in its order and kind; the closure's name and the call operator's parameter
// name are ours): PrintPapyrusObject's lambda over the object type's property groups
struct PropertyGroupPrinter4
{
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::PropertyGroupInfo>& apGroup) const
    {
        if (apGroup.GetPtr())
        {
            if (apGroup->QName() == sUngroupedPropertyGroupNameC_TESScriptFunctions_Console)
                pungroupedGroup = apGroup;
            else
                bprintedProperties = PrintPapyrusPropertyGroupToConsole_lambda_f87049fc(spobj, ptype, apGroup, svarNamesA, apVM, asVarMatchPattern, printLocalHeader) ||
                                     bprintedProperties;
        }
        return BSContainer::Continue;
    }

    BSTSmartPointer<BSScript::PropertyGroupInfo>& pungroupedGroup;
    bool& bprintedProperties;
    BSTSmartPointer<BSScript::Object>& spobj;
    BSTSmartPointer<BSScript::ObjectTypeInfo>& ptype;
    BSScrapArray<BSFixedString>& svarNamesA;
    const BSTSmartPointer<BSScript::IVirtualMachine>& apVM;
    const BSFixedString& asVarMatchPattern;
    PropertyHeaderPrinter4& printLocalHeader;
};

// The instance is written as its explicit specialization; the body is the template's: each item is passed to the
// functor until it answers anything but Continue, which is then returned.
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo>, BSTArrayHeapAllocator>::ForEach<PropertyGroupPrinter4>(
    const PropertyGroupPrinter4& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BSTArrayIterator<BSTSmartPointer<BSScript::PropertyGroupInfo> > it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
