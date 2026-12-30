// src: PC_PDB_2019 0x1403e41e0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and template argument names, bases, virtual
// slots and layouts of the stand-in types; untouched ranges are gaps named by their offset)
// The handle is the shared header's BSUntypedPointerHandle<21,5> with its special-members
// switch: its zeroing default constructor is the engine's.

#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"

// src: PC_PDB_2019 0x140003110: the engine global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}
#include <memory>
#include <string.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/BSIntToType.h"
#include "BSFixedString.h"
#include "shared/BSTObjectArenaHeapAlloc.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class NiAVObject;
class NiNode;
class TESObjectREFR;
class BSMultiBoundNode;
class TESBoundObject;

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        T* pOldObject = m_pObject;
        m_pObject = Acquire(arPtr.m_pObject);
        Release(pOldObject);
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }
    bool operator!=(T* pObject) const { return m_pObject != pObject; }

protected:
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



class HandleManager;


// src: PDB 1.10.155 (base over NiPointer<TESObjectREFR>, the constructor from the handle):
// the constructor resolves the handle through the interface
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and
// QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage
// base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}


namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the four-byte form and the one that picks it
    // by size)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *&aData, aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two
// GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool RemoveAt(EntryType* apTable, unsigned int aHashValue, const KeyType& aKey)
    {
        if (!apTable)
            return false;
        EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
        if (!pEntry->pNext)
            return false;
        EntryType* pPrev = 0;
        do
        {
            if (pEntry->QKey() == aKey)
            {
                EntryType* pNext = pEntry->pNext;
                if (pNext == pTerminator)
                {
                    if (pPrev)
                        pPrev->pNext = pNext;
                    pEntry->pNext = 0;
                }
                else
                {
                    memcpy_s(pNext, sizeof(EntryType), pEntry, sizeof(EntryType));
                    pNext->pNext = 0;
                }
                return true;
            }
            pPrev = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pTerminator);
        return false;
    }

    static EntryType* GetOccupied(EntryType* apBegin, const EntryType* apEnd)
    {
        while (apBegin < apEnd && apBegin->pNext == 0)
            ++apBegin;
        return apBegin;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, GetAtImpl and the
// iterators with BeginImpl and EndImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator() : pCurr(0), pEnd(0) {}
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}

        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        ConstIterator& operator++()
        {
            if (pCurr)
            {
                ++pCurr;
                while (pCurr && pCurr->pNext == 0 && pCurr != pEnd)
                    ++pCurr;
            }
            return *this;
        }

        const EntryType* pCurr;
        const EntryType* pEnd;
    };

    struct Iterator : public ConstIterator
    {
        Iterator() : ConstIterator() {}
        Iterator(EntryType* apCurr, const EntryType* apEnd) : ConstIterator(apCurr, apEnd) {}

        Iterator& operator++()
        {
            ConstIterator::operator++();
            return *this;
        }

        operator ConstIterator&() { return static_cast<ConstIterator&>(*this); }
    };

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

    Iterator FindImpl(const KeyType& aKey)
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        return pEntry ? Iterator(const_cast<EntryType*>(pEntry), pTable ? &pTable[this->uiSize] : 0) : EndImpl();
    }

    bool RemoveImpl(const KeyType& aKey)
    {
        if (this->RemoveAt(pTable, this->Hash(aKey), aKey))
        {
            ++this->uiFree;
            return true;
        }
        return false;
    }

    Iterator BeginImpl()
    {
        EntryType* pEntry = pTable;
        if (pEntry && pEntry->pNext == 0)
        {
            EntryType* pEnd = &pTable[this->uiSize];
            ++pEntry;
            while (pEntry && pEntry != pEnd && pEntry->pNext == 0)
                ++pEntry;
        }
        return Iterator(pEntry, pTable ? &pTable[this->uiSize] : 0);
    }

    Iterator EndImpl()
    {
        EntryType* pEnd = pTable ? &pTable[this->uiSize] : 0;
        return Iterator(pEnd, pEnd);
    }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (class template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }

    typename TTraits::TableType::Iterator Find(const typename TTraits::KeyType& aKey) { return this->FindImpl(aKey); }
    bool Remove(const typename TTraits::KeyType& aKey) { return this->RemoveImpl(aKey); }

    typename TTraits::TableType::Iterator Begin() { return this->BeginImpl(); }
    typename TTraits::TableType::Iterator End() { return this->EndImpl(); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

class NiSwitchNode;
class BSFadeNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class NiCullingProcess;
class NiRTTI;

// src: PDB 1.10.155 (members, the destructor, GetSize, GetAt and its parameter)
template <class T, class TInterface>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (base)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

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

// src: PDB 1.10.155 (base over the shared NiRefObject, virtual slots 2 to 39 with their parameters; the IsNode
// overload pair in descending slot order)
// src: PDB 1.10.155 (base, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

private:
    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (member, GetBit and its parameter)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }

    T Flags;
};


// src: PDB 1.10.155 (base, virtual slots 40 to 57 with their parameters, members m_pkParent, m_uFlags and
// fFadeAmount; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    NiNode* m_pkParent;
    unsigned char unknown030[0xd8];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned char unknown110[0x8];
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char unknown11d[0x3];
};


// src: PDB 1.10.155 (base, virtual slots 58 to 66 with their parameters; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();
    virtual void AttachChild(NiAVObject*, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject>&);
    virtual void DetachChildAt(unsigned int);
    virtual void SetAt(unsigned int, NiAVObject*, NiPointer<NiAVObject>&);
    virtual void SetAt(unsigned int, NiAVObject*);
    virtual void UpdateUpwardPass(NiUpdateData&);

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned char unknown138[0x8];
};


// src: PDB 1.10.155 (class template BSTArrayIterator: member pCurrent, the dereference and increment)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator() : pCurrent(0) {}
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    T* operator->() const { return pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the shared allocator and base: the constructor, the
// destructor, begin, end, operator[], QSize, Swap and Clear)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    void Swap(BSTArray& arOther)
    {
        std::swap(size, arOther.size);
        std::swap(capacity, arOther.capacity);
        std::swap(data, arOther.data);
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

struct LOADED_CELL_DATA
{
    unsigned char unknown000[0x60];
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<BSMultiBoundNode>, BSTDefaultScatterTable> MultiboundRefMap;
    unsigned char unknown090[0x218 - 0x90];
};

// src: PDB 1.10.155 (bases; the size, 0xf0)
class TESObjectCELL
{
public:
    unsigned char unknown000[0xd0];
    LOADED_CELL_DATA* pLoadedData;
    unsigned char unknown0d8[0x18];

    // src: PC_PDB_2019 0x1403b30f0
    NiNode* Get3D() const;

    void AttachMultiBoundNodes();
};

// src: PDB 1.10.155 (bases, members pParentCell and pLoadedData; the size, 0x110)
class TESObjectREFR : public BSHandleRefObject
{
public:
    unsigned char unknown010[0xa8];
    TESObjectCELL* pParentCell;
    unsigned char unknown0c0[0x20];
    TESBoundObject* pObjectReference;
    unsigned char unknown0e8[0x28];

    // src: PC_PDB_2019 0x141b107a0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

// src: PDB 1.10.155 (class BSMultiBoundNode: base; the size, 0x150)
class BSMultiBoundNode : public NiNode
{
public:
    unsigned char unknown140[0x10];

    NiPointer<class BSMultiBound> spMultiBound;
    int CullingMode;
    float fLastAccumTime;
};


// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (member, Lock and Unlock): a private stand-in because the shared header declares
// only the lock word; the bodies are the engine's spinlock form (the compare-exchange loop with the
// safe sleep, and the fenced exchange on release)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&uiLock), 0);
    }

    unsigned int uiLock;
};

namespace BSJobs
{
    // src: PC_PDB_2019 0x141b503d0
    class JobList
    {
    public:
        void AddJob(void (*apFunc)(void*), void* apData, const char* apName);
    };
}


template <class T, class Alloc, unsigned int Count>
class BSTObjectArena
{
public:
    ~BSTObjectArena();
};

namespace
{

class QueuedAttachData;

// src: PDB 1.10.155 (members)
class QueuedNodeAttaches
{
public:
    const NiPointer<NiNode> spParentNode;
    void (*pAttachFunc)(TESObjectREFR&, NiNode*, bool);
    BSTObjectArena<QueuedAttachData, BSTObjectArenaHeapAlloc, 128> ChildrenToAttach;

    // src: PC_PDB_2019 0x1403e3dd0
    void UnqueueAttach(TESObjectREFR& arChildRef);
};

// src: PDB 1.10.155 (base, members; the size, 0x58)
class QueuedCellAttachManager
{
public:
    unsigned char unknown000[0x8];
    BSTArray<std::unique_ptr<QueuedNodeAttaches>, BSTArrayHeapAllocator> QueuedAttaches;
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int, BSTDefaultScatterTable> QueuedReferenceMap;
    BSNonReentrantSpinLock DataLock;
    unsigned char unknown054[0x4];

    bool DispatchToJobs(void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool), BSJobs::JobList& arJobList);

private:
    // src: PC_PDB_2019 0x1403e4660
    void ClearImpl();
    // src: PC_PDB_2019 0x1403e4b40
    static void RunCellAttachJob(void* apData);
};

}


// src: PC_PDB_2019 0x1403e41e0
bool QueuedCellAttachManager::DispatchToJobs(void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool), BSJobs::JobList& arJobList)
{
    BSTArray<std::unique_ptr<QueuedNodeAttaches>, BSTArrayHeapAllocator> localQueue;
    {
        BSAutoLock<BSNonReentrantSpinLock> guard(DataLock); // Q14: the scoped lock guard, kept for the bytes (the PDB lists no such local)
        QueuedAttaches.Swap(localQueue);
        ClearImpl();
    }

    bool bDispatched = localQueue.QSize() != 0; // Q14: whether any job was dispatched, kept for the bytes (the PDB lists no such local)
#ifdef __clang__
    BSTArrayIterator<std::unique_ptr<QueuedNodeAttaches> > iter = localQueue.begin();
#else
    BSTArrayIterator<std::unique_ptr<QueuedNodeAttaches> >& iter = localQueue.begin();
#endif
    BSTArrayIterator<std::unique_ptr<QueuedNodeAttaches> > iterEnd = localQueue.end();
    for (; iter != iterEnd; ++iter)
    {
        (*iter)->pAttachFunc = apPerformAttachFunc;
        arJobList.AddJob(&QueuedCellAttachManager::RunCellAttachJob, iter->release(), 0);
    }
    return bDispatched;
}
