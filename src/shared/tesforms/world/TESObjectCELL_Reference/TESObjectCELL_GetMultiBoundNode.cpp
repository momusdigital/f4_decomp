// src: PC_PDB_2019 0x1403e2bd0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and template argument names, bases, virtual
// slots and layouts of the stand-in types; untouched ranges are gaps named by their offset)
// The handle is the shared header's BSUntypedPointerHandle<21,5> with its special-members
// switch: its zeroing default constructor is the engine's.

#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
// BSPointerHandle is a private stand-in (flag-only shared header): the PDB copy constructor makes the handle non-trivial, so it passes by reference to a copy
#include <intrin.h>
#include "shared/BSIntToType.h"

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

// src: PDB 1.10.155 (base, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}

    bool operator==(const BSPointerHandle& arOther) const { return iBits == arOther.iBits; }
};

class HandleManager;

// src: PDB 1.10.155 (the interface: GetSmartPointer, the handle-reference overload at
// 0x14000ab60 and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool __declspec(noalias) GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);   // Q14: noalias
};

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
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned int*>(&aData), aInitialValue);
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

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }
    template <class TResult>
    __forceinline bool GetAtRawImpl(const KeyType& aKey, TResult& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }
    __forceinline const typename TTraits::EntryType* GetEntryImpl(const KeyType& aKey) const { return this->GetAt(pTable, this->Hash(aKey), aKey); }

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
    __forceinline const typename TTraits::TableType::EntryType* GetEntry(const typename TTraits::KeyType& aKey) const { return this->GetEntryImpl(aKey); }
    template <class TResult>
    __forceinline bool GetAtRaw(const typename TTraits::KeyType& aKey, TResult& aValue) const { return this->GetAtRawImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

struct LOADED_CELL_DATA;

// src: PDB 1.10.155 (bases; the size, 0xf0)
class TESObjectCELL
{
public:
    unsigned char unknown000[0xd0];
    LOADED_CELL_DATA* pLoadedData;
    unsigned char unknown0d8[0x18];

    // src: PC_PDB_2019 0x1403c2c10
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<BSMultiBoundNode>, BSTDefaultScatterTable>* GetMultiboundRefMap();
    // src: PC_PDB_2019 0x1403e26b0
    BSMultiBoundNode* AddMultiBoundRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, bool abAttach);

    BSMultiBoundNode* GetMultiBoundNode(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
};

// src: PDB 1.10.155 (class BSMultiBoundNode: base; the size, 0x150)
class BSMultiBoundNode : public NiRefObject
{
public:
    unsigned char unknown010[0x130];
    NiPointer<class BSMultiBound> spMultiBound;
    int CullingMode;
    float fLastAccumTime;
};

// pBoundMarker (src: PDB 1.10.155), a global the shared map does not name, read through its
// placeholder
extern TESBoundObject* pBoundMarker;

// pRoomMarker (src: PDB 1.10.155), a global the shared map does not name, read through its
// placeholder
extern TESBoundObject* pRoomMarker;

// src: PC_PDB_2019 0x1403e2bd0
BSMultiBoundNode* TESObjectCELL::GetMultiBoundNode(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(ahRef);
    NiPointer<BSMultiBoundNode> spMultiBoundNode;
    if (pLoadedData && spref)
    {
        TESBoundObject* pObject = spref->data.pObjectReference;
        if (pObject == pBoundMarker || pObject == pRoomMarker)
        {
            BSMultiBoundNode* pValue = 0;
            if (!GetMultiboundRefMap()->GetAtRaw(ahRef, pValue) || !pValue)
                spMultiBoundNode = AddMultiBoundRef(ahRef, false);
            else
                spMultiBoundNode = pValue;
            return spMultiBoundNode;
        }
    }
    return 0;
}

