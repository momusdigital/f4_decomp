// src/f4staging/f4blk_141410000_e_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x14141e210
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14141e210 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one GameScript's mem_ObjectReference_GetLinkedRefChildren passes to this ForEachLinkedRefChildPair instance.
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after each addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure's members,
// layouts)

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

// src: PDB 1.10.155 (the enumerator used here)
enum EXTRA_DATA_TYPE
{
    EXTRA_LINKED_REF_CHILDREN = 0x51
};

class BGSKeyword;
class HandleManager;

// src: PDB 1.10.155 (members, virtual slots 0 and 1)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (base, IncRefCount, DecRefCount, QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    // The low ten bits count the references; the bits from 11 up hold the object's handle entry index.
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, getPtr, the conversion, the arrow, the assignment from an
// object, Acquire, Release and their parameters); an assignment takes the new object through Acquire, stores it, then lets the
// old one go through Release, as the game does
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(apObject);
            Release(previous);
        }
        return *this;
    }

    T* getPtr() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases); a private stand-in until include/ has it
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): an entry index in the low bits, the entry's
// age above it
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor and its parameter, member-wise)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
};

// src: PDB 1.10.155 (the nested entry with its members, IsInUse, QAge and IsValid)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // In use: the bit above the index and age bits.
        unsigned int IsInUse() const { return iHandleEntryBits & (1 << 26); }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[0x200000];

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The header's body: the game keeps it out of line, and this unit's code shows it saw the body. A handle that no
    // longer resolves is cleared.
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiIndex = aHandle.QIndex();
            const unsigned int uiAge = aHandle.QAge();
            BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& entry = DAT_1438cd030[uiIndex];
            spSmartPointerOut = static_cast<T*>(entry.spPointer.m_pObject);
            if (!entry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR>& ahHandle) { Interface::GetSmartPointer(ahHandle, *this); }
};

class ScrapHeap;

// src: PDB 1.10.155 (members, QAllocSize and QBuffer); a private stand-in until include/ has it
class BSScrapArrayAllocator
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return pBuffer; }
    const void* QBuffer() const { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PDB 1.10.155 (members; QBuffer with the body of the game's own copies 0x14000e7d0); a private stand-in until
// include/ has it
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the comparison with their parameters); the copy
// constructor member-wise and the destructor empty, as the game's own copies of this instance are (0x1400a8050,
// 0x1400ab040)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor, dereference and increment with their parameters); the copy
// constructor member-wise and the destructor empty, as the game's own copies of this instance are (0x1400a8120,
// 0x1400ab0d0)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, QEmpty, begin, end, operator[], Add,
// AddUninitialized and ConstructItems with their parameters); the inline members with their bodies as the template
// defines them; an empty array gives null iterators, as the game's own copies of begin and end do (0x1400149a0,
// 0x1400149c0)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare, with the body of its copy 0x140014810
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }

    unsigned int Add(const T& aValue)
    {
        unsigned int index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            ConstructItems<const T&>(index, 1, aValue);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0);
            ++item;
        }
    }
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (base); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

// src: PDB 1.10.155 (the comparison and its parameters)
template <class Item, class Sought>
struct ArrayEqualFunctor
{
    bool operator()(const Item& arOne, const Sought& arTwo) const { return arOne == arTwo; }
};

// src: PDB 1.10.155 (Find with its parameters)
template <class Item, class EqualFunctor, class BlockAllocator, class Sought>
unsigned int Find(const BSTArray<Item, BlockAllocator>& arArray, const Sought& arValue, unsigned int aiStartIndex,
                  const EqualFunctor& arFunctor)
{
    unsigned int index = 0xFFFFFFFF;
    for (unsigned int i = aiStartIndex; i < arArray.size && index == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray[i], arValue))
            index = i;
    }
    return index;
}

// src: PDB 1.10.155 (Find with its parameters)
template <class Item, class BlockAllocator, class Sought>
unsigned int Find(const BSTArray<Item, BlockAllocator>& arArray, const Sought& arValue)
{
    return Find(arArray, arValue, 0, ArrayEqualFunctor<Item, Sought>());
}

// src: PDB 1.10.155 (AddUnique with its parameters)
template <class Item, class BlockAllocator>
unsigned int AddUnique(BSTArray<Item, BlockAllocator>& arArray, const Item& arValue)
{
    unsigned int index = Find(arArray, arValue);
    if (index == 0xFFFFFFFF)
        index = arArray.Add(arValue);
    return index;
}

// src: PDB 1.10.155 (LockForRead and UnlockRead); a private stand-in until include/ has it
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

private:
    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (Lock and Unlock with their parameter): the read-lock policy of the shared header's BSAutoLock
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& aLock) { aLock.LockForRead(); }
    static void Unlock(T& aLock) { aLock.UnlockRead(); }
};

// src: PDB 1.10.155 (members, GetExtraData and its parameter); a private stand-in until include/ has it
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char acType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (member)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (base, members, the nested child type with its members); a private stand-in until include/ has it
class ExtraLinkedRefChildren : public BSExtraData
{
public:
    struct LinkedRefChild
    {
        BGSKeyword* pKeyword;
        BSPointerHandle<TESObjectREFR> hREFR;
    };

    BSTSmallArray<LinkedRefChild, 1> LinkedChildrenA;
};

// src: PDB 1.10.155 (base, members, GetExtraData and its parameter, the member template ForEachLinkedRefChildPair and its
// parameter); GetExtraData with the body of its own copy 0x1400436a0 (the lock is mutable: the const member locks it);
// a private stand-in until include/ has it
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BSExtraData* GetExtraData(unsigned char acType) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(ExtraRWLock);
        return ExtraData.GetExtraData(acType);
    }

    template <class PairFunctor>
    void ForEachLinkedRefChildPair(const PairFunctor& arFunc);

    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its constructor, its call operator with its
// parameters and local; the closure's name is ours): mem_ObjectReference_GetLinkedRefChildren's lambda, which gathers,
// once each, the linked children whose keyword is the one asked for
struct LinkedRefChildCollector
{
    LinkedRefChildCollector(BGSKeyword*& arg1, BSScrapArray<TESObjectREFR*>& childrenA) : arg1(arg1), childrenA(childrenA)
    {
    }

    BSContainer::ForEachResult operator()(BGSKeyword* apKeyword, BSPointerHandle<TESObjectREFR> ahLinkedRef) const
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(ahLinkedRef);
        if (spref && apKeyword == arg1)
            AddUnique(childrenA, spref.getPtr());
        return BSContainer::Continue;
    }

    BGSKeyword*& arg1;
    BSScrapArray<TESObjectREFR*>& childrenA;
};

// The instance is written as its explicit specialization; the body is the template's. Each linked child of the list is
// passed to the functor, keyword and handle, while it answers Continue.
template <>
void ExtraDataList::ForEachLinkedRefChildPair<LinkedRefChildCollector>(const LinkedRefChildCollector& arFunc)
{
    ExtraLinkedRefChildren* pextra = static_cast<ExtraLinkedRefChildren*>(GetExtraData(EXTRA_LINKED_REF_CHILDREN));
    if (pextra)
    {
        for (ExtraLinkedRefChildren::LinkedRefChild& child : pextra->LinkedChildrenA)
        {
            if (arFunc(child.pKeyword, child.hREFR) != BSContainer::Continue)
                break;
        }
    }
}
}   // namespace f4m_14141e210
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
