// src: PC_PDB_2019 0x1403c4ce0 (function name and the locals)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)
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
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "shared/BSIntToType.h"
#include "BSFixedString.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class NiAVObject;
class NiNode;
class TESObjectCELL;
struct LOADED_CELL_DATA;
class TESObjectREFR;
class BSMultiBoundNode;
class BSMultiBound;
class QueuedFile;
class IOTask;
class HandleManager;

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
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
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

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount and DecRefCount): the low
// ten bits of the count are the references
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (base, the copy constructor); the shared BSUntypedPointerHandle_21_5.h
// and BSPointerHandle.h are flag-only and omit the PDB copy constructor
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}

    BSPointerHandle& operator=(unsigned int aiBits)
    {
        iBits = aiBits;
        return *this;
    }

    bool operator==(const BSPointerHandle& arOther) const { return iBits == arOther.iBits; }

    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << 21) - 1); }
    unsigned int QAge() const { return iBits & 0x3e00000; }
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (0x14000ab60): the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age, and still names that entry; a stale handle is cleared
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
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

// src: PDB 1.10.155 (base over NiPointer<TESObjectREFR>, the constructor from the handle)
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

    bool IsEmpty() const { return pNext == 0; }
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

// An iterator's base lifetime keeps its cursor valid through scoped element references.
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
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

    struct ConstIterator : public BSTIteratorBase
    {
        ConstIterator() : pCurr(0), pEnd(0) {}
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}

        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && pCurr->IsEmpty());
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

    static bool IsEmpty(const EntryType* current, const EntryType* end) { return current < end && current->pNext == 0; }

    Iterator BeginImpl()
    {
        EntryType* first = 0;
        const EntryType* last = 0;
        if (pTable)
        {
            first = pTable;
            last = &pTable[this->uiSize];
            while (IsEmpty(first, last))
                ++first;
        }
        return Iterator(first, last);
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

// src: PDB 1.10.155 (members, GetSize, GetAt and its parameter)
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
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
    virtual void DetachChildAt(unsigned int);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject>&);
    virtual void SetAt(unsigned int, NiAVObject*);
    virtual void SetAt(unsigned int, NiAVObject*, NiPointer<NiAVObject>&);
    virtual void UpdateUpwardPass(NiUpdateData&);

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned char unknown138[0x8];
};

// src: PDB 1.10.155 (base; the size, 0x20)
class BSMultiBound : public NiRefObject
{
public:
    unsigned char unknown010[0x10];
};

// src: PDB 1.10.155 (class BSMultiBoundNode: base, members; the size, 0x150)
class BSMultiBoundNode : public NiNode
{
public:
    NiPointer<BSMultiBound> spMultiBound;
    int CullingMode;
    float fLastAccumTime;
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator : public BSTIteratorBase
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

// src: PDB 1.10.155 (class BSTArray over the shared allocator and base: begin, end, operator[] and QSize)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { const T* first = 0; if (size) first = static_cast<const T*>(this->QBuffer()); return BSTArrayConstIterator<T>(first); }
    BSTArrayConstIterator<T> end() const { const T* last; if (!size) last = 0; else last = static_cast<const T*>(this->QBuffer()) + size; return BSTArrayConstIterator<T>(last); }

    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }
};

// src: PC_PDB_2019 0x1403d5980 (the destructor)
struct LOADED_CELL_DATA
{
    unsigned char unknown000[0x60];
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<BSMultiBoundNode>, BSTDefaultScatterTable> MultiboundRefMap;
    unsigned char unknown090[0x48];
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> AttachedTransitionCellA;
    unsigned char unknown0f0[0xa0];
    NiPointer<QueuedFile> spCombinedGeometryTask;
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > ActivatingRefs;
    unsigned char unknown1a8[0x18];
    NiPointer<NiNode> spCell3D;
    unsigned char unknown1c8[0x50];

    ~LOADED_CELL_DATA();
};

// src: PDB 1.10.155 (bases, members pParentCell and pObjectReference; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    unsigned char unknown030[0x88];
    TESObjectCELL* pParentCell;
    unsigned char unknown0c0[0x30];
    TESBoundObject* pObjectReference;

    void FreeMultiBound();
};

// src: PDB 1.10.155 (class, members kSpinLock and pLoadedData; the size, 0xf0)
class TESObjectCELL
{
public:
    unsigned char unknown000[0xc0];
    BSSpinLock kSpinLock;
    unsigned char unknown0c8[0x8];
    LOADED_CELL_DATA* pLoadedData;
    unsigned char unknown0d8[0x18];

    void ClearPortalGraph();

private:
    void CellRefLockEnter();
    void CellRefLockLeave() { kSpinLock.Unlock(); }
    void FreeLoadedData();
};

// src: PDB 1.10.155 (base; the size, 0x40)
class IOTask
{
public:
    unsigned char unknown000[0x40];
};

// src: PDB 1.10.155 (base over IOTask; the size, 0x60)
class QueuedFile : public IOTask
{
public:
    unsigned char unknown040[0x20];
};

// src: PDB 1.10.155 (the interface: CancelTask and its parameters)
class IOManager
{
public:
    void CancelTask(IOTask* apTask, void* apArg);
};

// src: PDB 1.10.155 (class, UnregisterDynamicObject and its parameter)
namespace BSPrecomputedVisibility
{
    class MultiCellVisibilityData
    {
    public:
        void UnregisterDynamicObject(NiAVObject* apObject);
    };
}

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator this function sets)
enum MEM_CONTEXT
{
    MC_GAME_CELL = 0x67
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the
// shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters):
// the thread's memory context is set for the scope and the old one put back at its end; the
// other arguments do not change the code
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
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// a .data global with no name in the shared map: the invalid handle (src: PDB 1.10.155)
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// a .data global with no name in the shared map: the IO manager instance (src: PDB 1.10.155)
extern IOManager* pIOManager_2;

// a .data global with no name in the shared map: the multi-cell visibility data instance (src: PDB 1.10.155)
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

// src: PC_PDB_2019 0x1403c4ce0
void TESObjectCELL::FreeLoadedData()
{
    AutoMemContext memContext(MC_GAME_CELL, false, 0, 0);
    CellRefLockEnter();
    if (pLoadedData)
    {
        if (pLoadedData->spCombinedGeometryTask)
            pIOManager_2->CancelTask(pLoadedData->spCombinedGeometryTask, 0);

        BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >& activatingRefs = pLoadedData->ActivatingRefs;
        while (activatingRefs.m_pkNext)
        {
            BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >* pNextItem = activatingRefs.m_pkNext->m_pkNext;
            activatingRefs.m_pkNext->m_pkNext = 0;
            BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >* discard = activatingRefs.m_pkNext;
            if (discard)
            {
                discard->RemoveAll(0, 0);
                MemoryManager::Instance().Deallocate(discard, false);
            }
            activatingRefs.m_pkNext = pNextItem;
        }
        activatingRefs.m_item = BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >();

        BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<BSMultiBoundNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<BSMultiBoundNode>, BSTScatterTableDefaultKVStorage> >, 8> >::Iterator iter = pLoadedData->MultiboundRefMap.Begin();
        BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<BSMultiBoundNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<BSMultiBoundNode>, BSTScatterTableDefaultKVStorage> >, 8> >::Iterator iterEnd = pLoadedData->MultiboundRefMap.End();;
        while (iter != iterEnd)
        {
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = BSUntypedPointerHandle_21_5_hNull;
            NiPointer<BSMultiBoundNode> spNode;
            if (iter.pCurr)
            {
                href = iter.pCurr->QKey();
                spNode = iter.pCurr->QValue();
            }
            ++iter;

            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(href);
            if (spref && spNode && spNode->spMultiBound->GetRefCount() == 2)
                spref->FreeMultiBound();
        }

        if (pLoadedData)
        {
            for (const NiPointer<NiNode>& spNode : pLoadedData->AttachedTransitionCellA)
            {
                if (spNode)
                    BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->UnregisterDynamicObject(spNode);
            }
        }
        if (pLoadedData->spCell3D)
        {
            ClearPortalGraph();
            if (pLoadedData->spCell3D->m_pkParent)
                pLoadedData->spCell3D->m_pkParent->DetachChild(pLoadedData->spCell3D);
        }

        delete pLoadedData;
        pLoadedData = 0;
    }
    CellRefLockLeave();
}

