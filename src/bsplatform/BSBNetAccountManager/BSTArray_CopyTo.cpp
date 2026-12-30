#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// src: PC_PDB_2019 0x1425b8320 (function name, parameter)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (class template, members)
template <class T, int iSize>
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 0x140044040 (Set), 0x14004f6c0 (QString), 0x1404e5f50 (assignment); src: PDB 1.10.155 (class template BSStringT, private base, members)
template <class TChar, int iMaxLength, template <class, int> class TPolicy>
class BSStringT : private TPolicy<TChar, iMaxLength>
{
public:
    BSStringT();
    ~BSStringT();

    bool Set(const char* apString, unsigned __int64 auiMaxLen);
    const char* QString() const { return pString ? pString : ""; }

    BSStringT& operator=(const BSStringT& arString)
    {
        Set(arString.QString(), 0);
        return *this;
    }

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    unsigned char unknown00c[0x4];
};

namespace BSPlatform
{
    // src: PDB 1.10.155 (class, nested enumeration Status and its enumerators, members; the size, 0x30)
    class BSEntitlement
    {
    public:
        enum Status
        {
            ACTIVE = 0,
            INACTIVE = 1,
            ALL = 2,
            NONE = 3
        };

        int iEntitlementId;
        int iMappingId;
        Status eStatus;
        BSStringT<char, -1, DynamicMemoryManagementPol> sName;
        BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;
    };
}

// src: PDB 1.10.155 (class template, friend, destructor, comparison, dereference, increment, constructor and member)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template, protected allocator base, public base, QSize, QAllocSize, SetAllocSize with its parameter, operator[] with its parameter, begin, end, SetSize with its parameter, Add with its parameter and the member template CopyTo)
#include "BSTArray_inst.h"

template <>
class BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator> : protected BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QSize in the PDB, which the shared header does not declare
    unsigned int QSize() const { return size; }
    unsigned int QAllocSize() const { return BSTArrayHeapAllocator::QAllocSize(); }

    bool SetAllocSize(unsigned int aiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QAllocSize(), aiAllocSize, sizeof(BSPlatform::BSEntitlement));
    }

    BSPlatform::BSEntitlement& operator[](unsigned int aiIndex) { return static_cast<BSPlatform::BSEntitlement*>(this->QBuffer())[aiIndex]; }

    BSTArrayConstIterator<BSPlatform::BSEntitlement> begin() const { return BSTArrayConstIterator<BSPlatform::BSEntitlement>(size == 0 ? 0 : static_cast<const BSPlatform::BSEntitlement*>(this->QBuffer())); }
    BSTArrayConstIterator<BSPlatform::BSEntitlement> end() const { return BSTArrayConstIterator<BSPlatform::BSEntitlement>(size == 0 ? 0 : static_cast<const BSPlatform::BSEntitlement*>(this->QBuffer()) + size); }
    bool SetSize(unsigned int aiNewSize);
    unsigned int Add(const BSPlatform::BSEntitlement& aValue);

    template <class TDestElement, class TDestAllocator>
    bool CopyTo(BSTArray<TDestElement, TDestAllocator>& arDestArray) const;
};

// src: PC_PDB_2019 0x1425b8320
template<>
bool BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::CopyTo<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>(
    BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>& arDestArray) const
{
    if (arDestArray.QSize() >= QSize())
    {
        unsigned int uiIndex = 0;
        BSTArrayConstIterator<BSPlatform::BSEntitlement> iterRaw = begin(), iterEndRaw = end();
        BSTArrayConstIterator<BSPlatform::BSEntitlement> iter = iterRaw, iterEnd = iterEndRaw;
        for (; iter != iterEnd; ++iter)
            arDestArray[uiIndex++] = *iter;
        arDestArray.SetSize(QSize());
        return true;
    }
    if (arDestArray.QAllocSize() < QSize() && !arDestArray.SetAllocSize(QSize()))
        return false;
    {
        const unsigned int uiDestSize = arDestArray.QSize();
        unsigned int uiIndex = 0;
        BSTArrayConstIterator<BSPlatform::BSEntitlement> iterRaw = begin(), iterEndRaw = end();
        BSTArrayConstIterator<BSPlatform::BSEntitlement> iter = iterRaw, iterEnd = iterEndRaw;
        for (; iter != iterEnd; ++iter)
        {
            if (uiIndex < uiDestSize)
                arDestArray[uiIndex++] = *iter;
            else
                arDestArray.Add(*iter);
        }
    }
    return true;
}
