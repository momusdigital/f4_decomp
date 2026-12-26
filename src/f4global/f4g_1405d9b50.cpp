#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

// src: PC_PDB_2019 0x1405d9b50 (function name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases and layouts of the stand-in types; untouched ranges are gaps named by their offset)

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

class HandleManager;
class TESFile;
class TESObjectREFR;
class TESQuest;
class BGSLocation;
class BGSLocationRefType;
class BGSKeyword;
class TESContainer;
class ExtraDataList;
class BGSBaseAlias;
struct SpecialRefData;
class ScrapHeap;

namespace BSStringPool
{
    class Entry;
}

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (enumeration, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_GAME_MISC = 0x57
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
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
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the class template, member, the default and copy constructors, the destructor, the assignment
// from a pointer, the conversion, the dereference and getPtr, Acquire and Release); the bodies as the game's own
// copies of the reference instance have them
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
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

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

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

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten bits
// of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because the
// shared header declares no QHandleEntryIndex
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

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex, QAge and the assignment from bits); the
// bodies as the game's own copies of the 21 / 5 instance have them; a private stand-in because the shared header
// declares none of them
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle& operator=(unsigned int aiBits)
    {
        iBits = aiBits;
        return *this;
    }

    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the bodies as
// the game's own copies of the 21 / 5 instance have them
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

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer;  // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (base, the copy constructor); a private stand-in because the shared header declares no member
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}

    BSPointerHandle& operator=(unsigned int aiBits)
    {
        Handle::operator=(aiBits);
        return *this;
    }
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (0x14000ab60): the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age and still naming that entry, and a stale handle is cleared
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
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

// src: PDB 1.10.155 (the base)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle)
    {
        Manager::GetSmartPointer(aHandle, *this);
    }
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor and the comparison with their parameters)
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

// src: PDB 1.10.155 (base, the constructors, the destructor, dereference and increment with their parameters)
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

// src: PDB 1.10.155 (class over the kit's allocator and base: begin, end, operator[], AddUninitialized and Add)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }
};

// src: PDB 1.10.155 (class, members, Initialize, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, QAllocSize and QBuffer)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator();

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.uiUsingInternalBuffer ? ExtendedBuffer.Core.Buffer.InternalA : ExtendedBuffer.Core.Buffer.pExternal; }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the base, the default constructor)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (class and member)
struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();

    ScrapHeap* pScrapHeap;
};

// src: PDB 1.10.155 (base, Allocate and its parameter)
struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

// src: PDB 1.10.155 (members, the node layout of a 128-byte page: 8 entries and 9 child nodes, with uiAllocatedSize 8)
template <class KeyType, class StoredType, class EntryType, class NodeAllocator, unsigned int PageBytes, unsigned int Option>
class BSTBTreePolicy : protected NodeAllocator
{
public:
    struct Node
    {
        EntryType Entries[8];
        Node* pNodes[9];
        unsigned int uiUsedEntries;
    };

    BSTBTreePolicy() : uiActiveEntry(0), uiAllocatedSize(8), pRoot(0), pAvailNodes(0)
    {
        Node* pNewRoot = static_cast<Node*>(this->Allocate(PageBytes));
        pNewRoot->uiUsedEntries = 0;
        pNewRoot->pNodes[0] = 0;
        pRoot = pNewRoot;
    }

    ~BSTBTreePolicy();

    bool SetAtImpl(const unsigned int& arKey, const unsigned int& arValue);
    bool SetAtIfNotPresentImpl(const unsigned int& arKey, const unsigned int& arValue);

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

// src: PDB 1.10.155 (members, AddElement and AddElementUnique with their parameter)
template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T Elem;
    };

    bool AddElement(const T& arElem) { return Map.SetAtImpl(arElem, arElem); }
    bool AddElementUnique(const T& arElem) { return Map.SetAtIfNotPresentImpl(arElem, arElem); }

    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Map;
};

// src: PDB 1.10.155 (struct, members, the default constructor and the size, 0xc)
struct UnloadedRefData
{
    UnloadedRefData()
    {
        uiCellKey = 0x7fff7fff;
        iRefID = 0;
        iParentSpaceID = 0;
    }

    unsigned int iRefID;              // 00
    unsigned int iParentSpaceID;      // 04
    unsigned int uiCellKey;           // 08
};

// src: PDB 1.10.155 (class, members, the constructor and its parameters, the call operator and its parameter, the size, 0x10)
class FindUnloadedDataForSpecialRefVisitor
{
public:


    BSContainer::ForEachResult operator()(const SpecialRefData& aData) const;

    UnloadedRefData* pFoundData;   // 00
    unsigned int uiSearchID;       // 08
};

// src: PDB 1.10.155 (class, LockForRead, UnlockRead and the members, the size); a private stand-in because the shared header declares no member
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

// src: PDB 1.10.155 (Lock and Unlock): the read-lock policy of the shared BSAutoLock; the parameter name is ours
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PDB 1.10.155 (class, members, GetLocation and GetLinkedRef with their parameters, the size, 0x28)
class ExtraDataList
{
public:
    BGSLocation* GetLocation() const;
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abWarn) const;

    uint8_t unknown000[0x28];
};

// src: PDB 1.10.155 (class, base, the member template ForEachSpecialRef with its parameter, the size, 0x140)
class BGSLocation : public TESForm
{
public:
    template <class TVisitor>
    BSContainer::ForEachResult ForEachSpecialRef(TVisitor& aVisitor) const;

    uint8_t unknown020[0x120];
};

// src: PDB 1.10.155 (class, virtual slots, AliasName, QName, QFillType and eFillType, the size, 0x28)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile* apFile) = 0;
    virtual void InitItem(TESForm* apForm) = 0;
    virtual const BSFixedString& QType() const = 0;
    virtual TESQuest* QExternalQuest() const = 0;
    virtual void ClearExternalQuest() = 0;
    virtual void UpdateFromExternalAlias() const = 0;
    virtual BGSBaseAlias* GetLinkedAlias() const = 0;

    const BSFixedString& QName() const { return AliasName; }
    unsigned int QFillType() const { return eFillType; }

    BSFixedString AliasName;       // 08
    TESQuest* pOwningQuest;        // 10
    unsigned int uiAliasID;        // 18
    unsigned int uiFlags;          // 1c
    unsigned short eFillType;      // 20
    uint8_t unknown022[0x6];
};

// src: PDB 1.10.155 (class, bases, methods with their parameters, the extra-list member at its offset, the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool HasLocationRefType(BGSLocationRefType* apType) const;
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) const;
    void SetLinkedRef(TESObjectREFR* apRef, BGSKeyword* apKeyword);
    void AddReferenceItem(TESObjectREFR* apObject, int aiNumber);
    void MarkAsPickedUp();
    // TESObjectREFR::HasContainer, which the shared map does not name
    TESContainer* FUN_1404011f0() const;

    uint8_t unknown030[0xd0];
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    uint8_t unknown108[0x8];
};

// src: PDB 1.10.155 (class, virtual slot 0, IncRefCount, DecRefCount and iRefCount at its offset, the size, 0x40)
class IOTask
{
public:
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&iRefCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&iRefCount)) == 0)
            delete this;
    }

    uint8_t unknown008[0x28];
    int iRefCount;   // 0x30
    uint8_t unknown034[0xc];
};

// src: PDB 1.10.155 (class, base, members at their offsets, AddReference with its parameter, the size, 0x78)
class QueuedPromoteReferencesTask : public IOTask
{
public:
    void AddReference(const UnloadedRefData& arUnloadedRefData);
    // QueuedPromoteReferencesTask::QueueMe, which the shared map does not name
    void FUN_14018b790();

    BSTArray<UnloadedRefData, BSTArrayHeapAllocator> RefDataArray;   // 40
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> PromotedRefsArray;   // 58
    TESForm* pOwner;   // 70
};

// src: PDB 1.10.155 (struct, members, the size, 0x20)
struct BGSLocationReferenceIDArray
{
    BGSLocation* pLocation;   // 00
    BSTArray<unsigned int, BSTArrayHeapAllocator> ReferenceIDArray;   // 08
};

// src: PC_PDB_2019 0x1405ee570 (the constructor); src: PDB 1.10.155 (class, base, members at their offsets, AddReference
// with its parameters, the size, 0x98)
class QueuedPromoteQuestTask : public QueuedPromoteReferencesTask
{
public:
    QueuedPromoteQuestTask(TESQuest* apQuest);

    void AddReference(unsigned int aiFormID, BGSLocation* apLocation);

    TESQuest* pQuest;   // 78
    BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator> LocationReferencesArray;   // 80
};

// src: PDB 1.10.155 (class, PromoteReference with its parameters, the nested lock struct, the size, 0x28)
class BGSDynamicPersistenceManager
{
public:
    bool PromoteReference(TESObjectREFR* apRef, TESForm* apOwner);

    struct RefPromoteAutoLock
    {
        RefPromoteAutoLock();
        ~RefPromoteAutoLock();
    };

    uint8_t unknown000[0x28];
};

// src: PDB 1.10.155 (class, IsFormIDCreated with its parameter, the size, 0x1020)
class TESDataHandler
{
public:
    bool IsFormIDCreated(unsigned int aiFormID);

    uint8_t unknown000[0x1020];
};

// src: PDB 1.10.155 (class, GetSaveGameLoading, iGlobalFlags at its offset, the size, 0x370)
class BGSSaveLoadGame
{
public:
    bool GetSaveGameLoading() const { return (iGlobalFlags >> 1) & 1; }

    uint8_t unknown000[0x360];
    unsigned int iGlobalFlags;   // 0x360
    uint8_t unknown364[0xc];
};

extern BGSSaveLoadGame* DAT_145a73360;              // pSaveLoadGame
extern BGSDynamicPersistenceManager* DAT_1458d0888;
extern TESDataHandler* DAT_1458cf080;
extern BSFixedString DAT_1459da838;                 // BGSRefAlias::Type
extern BSFixedString DAT_1458e29a8;                 // BGSRefAlias::CollType

// src: PDB 1.10.155 (struct, members, the size, 0x8)
struct QUEST_DATA
{
    float fQuestDelayTime;        // 00
    unsigned short usFlags;       // 04
    unsigned char ucPriority;     // 06
    unsigned char ucQuestType;    // 07
};

// src: PDB 1.10.155 (class, base, members at their offsets, the size, 0x2f0)
class TESQuest : public TESForm
{
public:
    void StartUp();

    uint8_t unknown020[0x50];
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;   // 70
    uint8_t unknown088[0x30];
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;   // b8
    BSReadWriteLock AliasAccessLock;   // d0
    uint8_t unknown0d8[0x18];
    QUEST_DATA data;   // f0
    uint8_t unknown0f8[0x1be];
    bool bAlreadyRun;   // 2b6
    uint8_t unknown2b7[0x19];
    NiPointer<QueuedPromoteQuestTask> spPromoteTask;   // 2d0
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> PromotedRefsArray;   // 2d8
};

// src: PC_PDB_2019 0x1405d9b50
void TESQuest::StartUp()
{
    AutoMemContext memContext(MC_GAME_MISC, false, __FILE__, __LINE__);

    bAlreadyRun = true;
    AddChange(0x4000000);

    BSTScrapSet<unsigned int> addedrefs;
    spPromoteTask = new QueuedPromoteQuestTask(this);

    {
        BGSDynamicPersistenceManager::RefPromoteAutoLock promotelocker;
        {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> aliasLock(AliasAccessLock);

            for (unsigned int uiAliasIdx = 0; uiAliasIdx < pAliasesA.size; ++uiAliasIdx)
            {
                for (BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href : hAliasedHandlesA[uiAliasIdx])
                {
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(href);

                    if (spref)
                    {
                        if ((unsigned char)(spref->iFormFlags >> 14) & 1)
                        {
                            if (spref->HasLocationRefType(0))
                            {
                                UnloadedRefData refdata;
                                ExtraDataList* pExtra = spref->spExtraList.pPtr;
                                FindUnloadedDataForSpecialRefVisitor FindUnloadedDataForSpecialRef;
                                FindUnloadedDataForSpecialRef.pFoundData = &refdata;
                                FindUnloadedDataForSpecialRef.uiSearchID = spref->GetFormID();
                                pExtra->GetLocation()->ForEachSpecialRef(FindUnloadedDataForSpecialRef);

                                if (refdata.iRefID != 0 && addedrefs.AddElementUnique(refdata.iRefID))
                                    spPromoteTask->QueuedPromoteReferencesTask::AddReference(refdata);
                            }
                            else if (!spref->GetLinkedRef(0))
                            {
                                BGSLocation* pLocation = spref->spExtraList.pPtr->GetLocation();
                                if (pLocation)
                                {
                                    if (addedrefs.AddElementUnique(spref->GetFormID()))
                                        spPromoteTask->AddReference(spref->GetFormID(), pLocation);
                                }
                                else
                                {
                                    pAliasesA[uiAliasIdx]->QName().QString();
                                }
                            }
                        }
                        else
                        {
                            if (!DAT_145a73360->GetSaveGameLoading())
                            {
                                if (addedrefs.AddElementUnique(spref->GetFormID()))
                                {
                                    DAT_1458d0888->PromoteReference(spref, this);
                                    PromotedRefsArray.Add(href);
                                }
                            }
                            else
                            {
                                addedrefs.AddElement(spref->GetFormID());
                            }

                            if (DAT_1458cf080->IsFormIDCreated(spref->GetFormID()))
                            {
                                if (spref->GetLinkedRef(0))
                                {
                                    BGSBaseAlias* pAlias = pAliasesA[uiAliasIdx];
                                    if (pAlias && (pAlias->QType().pData == DAT_1459da838.pData || pAlias->QType().pData == DAT_1458e29a8.pData) && pAlias->QFillType() == 4)
                                    {
                                        TESObjectREFR* pLinkedRef = spref->spExtraList.pPtr->GetLinkedRef(0, true);
                                        spref->SetLinkedRef(0, 0);
                                        if (pLinkedRef->FUN_1404011f0())
                                        {
                                            pLinkedRef->AddReferenceItem(spref, 1);
                                            spref->MarkAsPickedUp();
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (!DAT_145a73360->GetSaveGameLoading())
        spPromoteTask->FUN_14018b790();

    data.usFlags |= 1;
    AddChange(2);
}
