// src/f4staging/f4blk_1400b0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <new>
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x1400bf040
namespace f4m_1400bf040 {
class BSExtraData
{
public:
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
    BSExtraData(unsigned char type) : pNext(0), usFlags(0), cEtype(type) {}
    virtual ~BSExtraData();
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator { ConstructedHeapAllocator() { FUN_141b10fd0(this); } };
struct ConstructedArrayBase : BSTArrayBase { ConstructedArrayBase() { FUN_141b10d00(this); } };
struct AliasInstanceArray : ConstructedHeapAllocator, ConstructedArrayBase {};
class BSReadWriteLock
{
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
public:
    BSReadWriteLock();
};
class ExtraAliasInstanceArray : public BSExtraData
{
    AliasInstanceArray pAliasArrayA;
    BSReadWriteLock AliasArrayLock;
public:
    ExtraAliasInstanceArray();
    virtual ~ExtraAliasInstanceArray();
};
// src: PC_PDB_2019 0x1400bf040
ExtraAliasInstanceArray::ExtraAliasInstanceArray() : BSExtraData(0x88), AliasArrayLock(BSReadWriteLock()) {}
}   // namespace f4m_1400bf040

// @f4 0x1400bf120
namespace f4m_1400bf120 {
class TESQuest;
class TESPackage;
class BGSRefAlias;

// BSTArrayBase::InsertUninitialized (the header does not declare it yet).
bool FUN_141b10e10(BSTArrayBase& arArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, void* apData, uint32_t auiCapacity, uint32_t auiIndex, uint32_t auiItemSize);

// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }

    // Where the item goes in the sorted array (the name is a guess).
    template <class SortFunc>
    uint32_t FindSortedIndex(const T& arItem, SortFunc aSortFunc) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        int iLow = 0;
        int iHigh = size;
        if (iHigh == 0)
        {
            uiIndex = iLow;
        }
        else
        {
            --iHigh;
            while (iLow <= iHigh && uiIndex == (uint32_t)-1)
            {
                uint32_t uiMid = iLow + ((iHigh - iLow) >> 1);
                int iResult = aSortFunc(arItem, GetData()[uiMid]);
                if (iResult > 0)
                    iLow = uiMid + 1;
                else if (iResult < 0)
                    iHigh = uiMid - 1;
                else
                    uiIndex = uiMid;
            }
            if (uiIndex == (uint32_t)-1)
                uiIndex = iLow;
        }
        return uiIndex;
    }

    bool Insert(uint32_t auiIndex, const T& arItem)
    {
        if (!InsertUninitialized(auiIndex))
            return false;
        T* pItem = GetData() + auiIndex;
        new (pItem) T(arItem);
        return true;
    }

private:
    bool InsertUninitialized(uint32_t auiIndex)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return FUN_141b10e10(*this, functor, this->data, this->capacity, auiIndex, sizeof(T));
    }
};

// One filled alias: the quest, the alias and its package list (field names are reasoned from the parameters).
struct BGSRefAliasInstanceData
{
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<TESPackage*, BSTArrayHeapAllocator>* pPackArrayA;
};

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes; the field names are reasoned).
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

// Write-lock policy for the engine's scoped lock guard (the name is a guess).
template <class T>
struct BSWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

// The base of every extra data entry (the field names are reasoned).
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint8_t ucType;
};

class ExtraAliasInstanceArray : public BSExtraData
{
public:
    void AddAlias(TESQuest* apQuest, const BGSRefAlias* apAlias, const BSTArray<TESPackage*, BSTArrayHeapAllocator>* apPackArrayA);

private:
    static int PrioritySortFunc(const BGSRefAliasInstanceData& arA, const BGSRefAliasInstanceData& arB);

public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    BSReadWriteLock AliasArrayLock;
};

// src: PC_PDB_2019 0x1400bf120
void ExtraAliasInstanceArray::AddAlias(TESQuest* apQuest, const BGSRefAlias* apAlias, const BSTArray<TESPackage*, BSTArrayHeapAllocator>* apPackArrayA)
{
    MemoryContextScope context(94);
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> lock(AliasArrayLock);

        BGSRefAliasInstanceData data;
        data.pQuest = apQuest;
        data.pAlias = apAlias;
        data.pPackArrayA = apPackArrayA;

        BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>& rArray = pAliasArrayA;

        uint32_t uiIndex = rArray.FindSortedIndex(data, PrioritySortFunc);
        if (uiIndex != (uint32_t)-1)
        {
            rArray.Insert(uiIndex, data);
        }
    }
}
}   // namespace f4m_1400bf120

// @f4 0x1400bf330
namespace f4m_1400bf330 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

namespace BSContainer {
enum ForEachResult {
    Continue = 1
};
}

class BGSRefAlias;

namespace TESObjectREFRDef {
class IAliasFunctor {
public:
    virtual ~IAliasFunctor();
    virtual BSContainer::ForEachResult operator()(BGSRefAlias* apAlias);
};
}

struct BGSRefAliasInstanceData {
    void* pQuest;
    BGSRefAlias* pAlias;
    void* pInstancedPackages;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* p = 0;
        if (this->size)
            p = static_cast<T*>(this->data);
        return p;
    }

    T* end()
    {
        T* p = 0;
        if (this->size)
            p = static_cast<T*>(this->data) + this->size;
        return p;
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint64_t unk010;
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    BSReadWriteLock AliasArrayLock;

    void ForEachAlias(TESObjectREFRDef::IAliasFunctor& arkFunctor);
};

// src: PC_PDB_2019 0x1400bf330
void ExtraAliasInstanceArray::ForEachAlias(TESObjectREFRDef::IAliasFunctor& arkFunctor)
{
    BSAutoReadLock lock(&AliasArrayLock);
    BGSRefAliasInstanceData* it = pAliasArrayA.begin();
    BGSRefAliasInstanceData* end = pAliasArrayA.end();
    for (; it != end; ++it) {
        if (it->pAlias && arkFunctor(it->pAlias) != BSContainer::Continue)
            break;
    }
}
}   // namespace f4m_1400bf330

// @f4 0x1400bf3e0
namespace f4m_1400bf3e0 {
class Actor;
class TESQuest;
class BGSRefAlias;

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        const T& operator*() const { return *pCurrent; }
        const T* operator->() const { return pCurrent; }

        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }
};

// src: PC_PDB_2019 (TESPackage::QualifyAsCurrentPackage)
class TESPackage
{
public:
    bool QualifyAsCurrentPackage(Actor* apActor);
};

// One alias a reference fills, with the packages the alias gives it (24 bytes; field names assumed).
// src: PC_PDB_2019 (BGSRefAliasInstanceData)
struct BGSRefAliasInstanceData
{
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    BSTArray<TESPackage*>* pInstancedPackagesA;
};

// src: PC_PDB_2019 (BSExtraData, 24 bytes)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned int uiType;
};

// src: PC_PDB_2019 (ExtraAliasInstanceArray, 56 bytes: pAliasArrayA at 0x18, AliasArrayLock at 0x30)
class ExtraAliasInstanceArray : public BSExtraData
{
public:
    TESPackage* FindCurrentPackage(Actor* apActor);

    BSTArray<BGSRefAliasInstanceData> pAliasArrayA;   // 0x18
    BSReadWriteLock AliasArrayLock;                   // 0x30
};

// The first alias package that qualifies as the actor's current package, or null.
// src: PC_PDB_2019 0x1400bf3e0
TESPackage* ExtraAliasInstanceArray::FindCurrentPackage(Actor* apActor)
{
    TESPackage* pPackage = 0;
    BSAutoReadLock kLock(&AliasArrayLock);
    const BSTArray<BGSRefAliasInstanceData>::const_iterator itEnd = pAliasArrayA.end();
    for (BSTArray<BGSRefAliasInstanceData>::const_iterator it = pAliasArrayA.begin(); it != itEnd && !pPackage; ++it)
    {
        if (it->pInstancedPackagesA)
        {
            const BSTArray<TESPackage*>::const_iterator itPackageEnd = it->pInstancedPackagesA->end();
            for (BSTArray<TESPackage*>::const_iterator itPackage = it->pInstancedPackagesA->begin(); itPackage != itPackageEnd && !pPackage; ++itPackage)
            {
                TESPackage* pCandidate = *itPackage;
                if (pCandidate && pCandidate->QualifyAsCurrentPackage(apActor))
                    pPackage = pCandidate;
            }
        }
    }
    return pPackage;
}
}   // namespace f4m_1400bf3e0

// @f4 0x1400bfb40
namespace f4m_1400bfb40 {
// src: modding community (BSTArray<T, Allocator>, reduced to what this function reads)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return !size ? 0 : (T*)this->data; }
    T* end() { return !size ? 0 : (T*)this->data + size; }
    T& operator[](uint32_t auiIndex) { return ((T*)this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t uiWriterThread;     // 00
    uint32_t uiLock;             // 04
};

// src: PC_PDB_2019 (BSAutoReadLock: holds a read lock for its scope)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (TESForm; only the editor-ID virtual, slot 58)
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual const char* GetFormEditorID() const throw();
};

class TESQuest : public TESForm
{
};

class TESPackage : public TESForm
{
};

// src: PC_PDB_2019 (BGSBaseAlias; only the alias name)
class BGSRefAlias
{
public:
    virtual ~BGSRefAlias();

    BSFixedString aliasName;     // 08
};

// src: PC_PDB_2019 (BGSRefAliasInstanceData)
struct BGSRefAliasInstanceData
{
    TESQuest* pQuest;                                        // 00
    const BGSRefAlias* pAlias;                               // 08
    BSTArray<TESPackage*>* pInstancedPackages;               // 10
};

// src: PC_PDB_2019 (IDebugText: the on-screen debug text sink)
class IDebugText
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void Print(uint32_t auiColumn, uint32_t auiLines, const char* apFormat, ...) throw();
};

// src: PC_PDB_2019 (ExtraAliasInstanceArray; only the parts used here)
class ExtraAliasInstanceArray
{
public:
    void PrinttoDebugtxtPackageList(IDebugText* apDebugText);

    char pad00[0x18];
    BSTArray<BGSRefAliasInstanceData> pAliasArrayA;          // 18
    BSReadWriteLock AliasArrayLock;                          // 30
};

// DAT_142c542e0 and DAT_142c54308.
extern const char DAT_142c542e0[];
extern const char DAT_142c54308[];

// src: PC_PDB_2019 0x1400bfb40 (Shared/ExtraData/ExtraDataObjects.cpp)
// Prints each alias of the reference with the packages it adds.
void ExtraAliasInstanceArray::PrinttoDebugtxtPackageList(IDebugText* apDebugText)
{
    BSAutoReadLock kLock(AliasArrayLock);
    for (BGSRefAliasInstanceData* pData = pAliasArrayA.begin(), *pEnd = pAliasArrayA.end(); pData != pEnd; ++pData)
    {
        const char* pAliasName = pData->pAlias->aliasName.QString();
        apDebugText->Print(0, 1, DAT_142c542e0, pData->pQuest->GetFormEditorID(), pAliasName);
        if (pData->pInstancedPackages)
        {
            for (uint32_t i = 0; i < pData->pInstancedPackages->size; ++i)
            {
                TESPackage* pPackage = (*pData->pInstancedPackages)[i];
                if (pPackage)
                    apDebugText->Print(0, 1, DAT_142c54308, pPackage->GetFormEditorID());
            }
        }
    }
}
}   // namespace f4m_1400bfb40

// @f4 0x1400bfc80
namespace f4m_1400bfc80 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apPtr) : pPtr(apPtr) {}
        ~iterator() {}

        T& operator*() const { return *pPtr; }
        T* operator->() const { return pPtr; }
        iterator& operator++()
        {
            ++pPtr;
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pPtr != aRhs.pPtr; }

        T* pPtr;
    };

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    iterator begin() { return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data)); }
    iterator end()
    {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + this->size);
    }

    bool SetSize(uint32_t auiSize);

    void Clear()
    {
        if (this->data)
            this->size = 0;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == this->size)
        {
            Clear();
        }
        else
        {
            this->MoveItems(this->data, auiIndex, auiIndex + auiCount, this->size - auiIndex - auiCount, sizeof(T));
            this->size -= auiCount;
        }
    }

    iterator Erase(iterator aIter)
    {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        Remove(index, 1);
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + index);
    }
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class TESQuest;
class BGSRefAlias;

struct BGSRefAliasInstanceData
{
    void LoadGame(BGSLoadFormBuffer* apBuffer);

    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    void* pInstancedPackages;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint8_t ucType;
};

class ExtraAliasInstanceArray : public BSExtraData
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSTArray<BGSRefAliasInstanceData> pAliasArrayA;  // 0x18
    BSReadWriteLock AliasArrayLock;                  // 0x30
};

// src: PC_PDB_2019 0x1400bfc80
void ExtraAliasInstanceArray::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> locker(AliasArrayLock);

    uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    pAliasArrayA.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
        pAliasArrayA[i].LoadGame(apLoadGameBuffer);

    // Drop instances whose alias no longer exists.
    BSTArray<BGSRefAliasInstanceData>& aliases = pAliasArrayA;
    BSTArray<BGSRefAliasInstanceData>::iterator it = aliases.begin();
    while (&aliases != 0 && it != aliases.end())
    {
        if (it->pAlias == 0)
            it = aliases.Erase(it);
        else
            ++it;
    }
}
}   // namespace f4m_1400bfc80

// @f4 0x1400bfe00
namespace f4m_1400bfe00 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
};

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes).
class BSReadWriteLock {
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    uint32_t uiWriterThread;      // meaning reasoned
    volatile uint32_t uiLockCount; // meaning reasoned
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

class BaseExtraList {
public:
    bool HasExtra(unsigned char aeType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresenceBits;
};

class BSIntrusiveRefCounted {
public:
    volatile uint32_t uiRefCount;
};

// src: PC_PDB_2019 (class ExtraDataList, 40 bytes)
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    // The game's own copy is 0x140023f30.
    bool HasExtra(unsigned char aeType) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
        return ExtraData.HasExtra(aeType);
    }

    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // The game keeps QBuffer on BSTArrayHeapAllocator (out-of-line copy 0x140011fe0); the shared header lacks it.
    void* QBuffer() { return this->data; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};
class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 name guess
};

class LOADED_REF_DATA;
class BGSInventoryList;

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    TESObjectCELL* pParentCell;       // +B8
    OBJ_REFR data;                    // +C0
    LOADED_REF_DATA* pLoadedData;     // +F0
    BGSInventoryList* pInventoryList; // +F8
    BSTSmartPointer<ExtraDataList> spExtraList; // +100
};

struct QUEST_DATA {
    float fQuestDelayTime;
    uint16_t usFlags;
};

class TESQuest : public TESForm {
public:
    enum { QUEST_FLAG_ENABLED = 1 }; // name reasoned

    bool IsAliasedRef(uint32_t auiAliasID, BSPointerHandle<TESObjectREFR> ahRef) const;

    uint64_t uiUnknown20; // BGSStoryManagerTreeForm data, meaning unknown
    uint64_t uiUnknown28; // TESFullName (vtable)
    uint64_t uiUnknown30; // TESFullName (name)
    BSTArray<void*, BSTArrayHeapAllocator> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    BSTArray<void*, BSTArrayHeapAllocator> FileOffsetA;
    BSTArray<void*, BSTArrayHeapAllocator> pAliasesA;
    uint64_t uiAliasedLocMap88; // pAliasedLocMap (hash map), meaning unknown
    uint64_t uiAliasedLocMap90; // pAliasedLocMap (hash map), meaning unknown
    uint64_t uiAliasedLocMap98; // pAliasedLocMap (hash map), meaning unknown
    uint64_t uiAliasedLocMapA0; // pAliasedLocMap (hash map), meaning unknown
    uint64_t uiAliasedLocMapA8; // pAliasedLocMap (hash map), meaning unknown
    uint64_t uiAliasedLocMapB0; // pAliasedLocMap (hash map), meaning unknown
    BSTArray<void*, BSTArrayHeapAllocator> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    void* pNonDormantLocation;    // BGSLocation*
    void* pQuestCompleteXPGlobal; // TESGlobal*
    void* cSWFFile;               // BSFixedString
    QUEST_DATA data;
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();

    // Alias flag bit 22: "can apply data to non-aliased refs" (the editor's name for it; accessor name reasoned).
    enum { FLAG_APPLY_TO_NON_ALIASED_REFS = 0x400000 };

    bool QApplyToNonAliasedRefs() const { return (uiFlags & FLAG_APPLY_TO_NON_ALIASED_REFS) != 0; }

    uint32_t GetID() const { return uiAliasID; }

    uint64_t uiUnknown08;  // AliasName (BSFixedString), unused here
    TESQuest* pOwningQuest;
    uint32_t uiAliasID;
    uint32_t uiFlags;
};

class BGSRefAlias : public BGSBaseAlias {
public:
    void RemoveFromRef(BSPointerHandle<TESObjectREFR> ahRef) const;
};

class BGSStoryTeller {
public:
    bool GetIsQuestStarted(TESQuest* apQuest) const;
};

// BGSStoryTeller::pinstanceS
extern BGSStoryTeller* DAT_1458d0778;

namespace RadioManager {
void RegisterRadioTransmitter(TESObjectREFR& arRef, uint32_t auiQuestID, TESObjectREFR* apSource);
}

struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<void*, BSTArrayHeapAllocator>* pInstancedPackages;
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    void FinishLoadGame(TESObjectREFR* apRef);

    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    BSReadWriteLock AliasArrayLock;
};

// src: PC_PDB_2019 0x1400bfe00
void ExtraAliasInstanceArray::FinishLoadGame(TESObjectREFR* apRef)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(AliasArrayLock);
    if (apRef) {
        for (uint32_t i = 0; i < pAliasArrayA.size; ++i) {
            BGSRefAliasInstanceData data = pAliasArrayA[i];
            if ((data.pAlias->QApplyToNonAliasedRefs() || data.pQuest->IsAliasedRef(data.pAlias->GetID(), apRef->GetHandle()))
                && ((data.pQuest->data.usFlags & TESQuest::QUEST_FLAG_ENABLED) || DAT_1458d0778->GetIsQuestStarted(data.pQuest))) {
                if (apRef->spExtraList->HasExtra(100)) {
                    RadioManager::RegisterRadioTransmitter(*apRef, data.pQuest->iFormID, 0);
                }
            } else {
                data.pAlias->RemoveFromRef(apRef->GetHandle());
                --i;
            }
        }
    }
}
}   // namespace f4m_1400bfe00

// @f4 0x1400bff60
namespace f4m_1400bff60 {
class TESForm;

class BGSBaseAlias {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t uiAliasID;
};

struct BGSRefAliasInstanceData {
    TESForm* pQuest;
    BGSBaseAlias* pAlias;
    uint64_t unk10;
};

class BSReadWriteLock {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;

    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BGSSaveGameBuffer {
public:
    uint64_t unk00;
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiPosition;

    void SaveVariableSizedValue(uint32_t auiVal);
    void SaveFormID(const TESForm* apForm, uint32_t auiFlags = 0);

    template <class T>
    void SaveData(T aVal) {
        uint32_t uiNewPos = uiPosition + static_cast<uint32_t>(sizeof(T));
        if (uiNewPos > uiBufferSize)
            ExpandBuffer(uiNewPos);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aVal;
        uiPosition = uiNewPos;
    }

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiSwapSize, bool abSwap);

    void SaveData(const void* apData, uint32_t auiSize) {
        if (auiSize == 4)
            SaveData(*reinterpret_cast<const uint32_t*>(apData));
        else
            SaveDataEndian(apData, auiSize, auiSize, false);
    }

protected:
    void ExpandBuffer(uint32_t auiNewSize);
};

struct BGSSaveLoadFormHeader {
    uint64_t unk00;
    uint64_t unk08;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveLoadFormHeader Header;
    TESForm* pForm;
};

class BSExtraData {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t size() const { return BSTArrayBase::size; }
    T* data() { return static_cast<T*>(Allocator::data); }
    const T* data() const { return static_cast<const T*>(Allocator::data); }
    const T& operator[](uint32_t i) const { return data()[i]; }
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    BSReadWriteLock AliasArrayLock;

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 0x1400bff60
void ExtraAliasInstanceArray::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(AliasArrayLock);

    const BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>* pArray = &pAliasArrayA;
    uint32_t uiCount = pArray ? pAliasArrayA.size() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);

    for (uint32_t i = 0; i < uiCount; ++i) {
        const BGSRefAliasInstanceData& data = (*pArray)[i];
        apSaveGameBuffer->SaveFormID(data.pQuest, 0);
        uint32_t uiAliasID = data.pAlias ? data.pAlias->uiAliasID : static_cast<uint32_t>(-1);
        apSaveGameBuffer->SaveData(&uiAliasID, sizeof(uiAliasID));
    }
}
}   // namespace f4m_1400bff60
