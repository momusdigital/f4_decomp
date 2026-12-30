// src: PC_PDB_2019 0x14131daf0
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSScript_ICachedErrorMessage.h"
#include <intrin.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/BSStorage.h"

// The current thread's memory context id.
extern __declspec(thread) int32_t etMemContextS;

// Q14: stand-in scope object for the thread memory context the game sets around the set insert.
struct AutoMemContext
{
    AutoMemContext(int32_t aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int32_t iOld;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T0, class T1> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;



// src: PC_PDB_2019 (class name)
template <class K>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (class name)
template <class K>
struct BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy>
{
    K key;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (class name)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
public:
    void* pHeap;
    Entry* pTable;
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef Alloc allocator_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class Functor>
    bool SetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey, const mapped_type& aValue, Functor& aFunctor);

    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pTerminator;

protected:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiGood(0), pTerminator(0) {}
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef BSTScatterTableKernel<Traits> kernel_type;

    // Q14: stand-in bodies of the table's inline members (hash, lookup, contains, set, insert), as the game expands them.
    unsigned int Hash(const key_type& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey, 0);
        return uiHash;
    }

    const entry_type* FindEntry(unsigned int auiHash, const key_type& aKey) const
    {
        if (!kAllocator.pTable)
            return 0;
        const entry_type* pEntry = &kAllocator.pTable[auiHash & (this->uiSize - 1)];
        if (pEntry && pEntry->pNext) {
            do {
                if (pEntry->key == aKey)
                    return pEntry;
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != this->pTerminator);
        }
        return 0;
    }

    const entry_type* Find(const key_type& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey, 0);
        return FindEntry(uiHash, aKey);
    }

    bool Contains(const key_type& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey, 0);
        if (!kAllocator.pTable)
            return false;
        const entry_type* pEntry = &kAllocator.pTable[uiHash & (this->uiSize - 1)];
        if (pEntry && pEntry->pNext) {
            do {
                if (pEntry->key == aKey)
                    return true;
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != this->pTerminator);
        }
        return false;
    }

    void SetAt(const key_type& aKey, const mapped_type& aValue)
    {
        unsigned int uiHash = Hash(aKey);
        typename kernel_type::NoOpPreviousValueFunctor kFunctor;
        while (!static_cast<kernel_type&>(*this).SetAt(kAllocator.pTable, uiHash, aKey, aValue, kFunctor))
            Rehash();
    }

    void Insert(const key_type& aKey)
    {
        unsigned int uiHash = Hash(aKey);
        typename kernel_type::NoOpPreviousValueFunctor kFunctor;
        while (!static_cast<kernel_type&>(*this).SetAt(kAllocator.pTable, uiHash, aKey, aKey, kFunctor))
            Rehash();
    }

    typename Traits::allocator_type kAllocator;

private:
    void Rehash();
};

// The word in front of the table.
struct BSTScatterTableHeader
{
    void* unknown000;
};

// src: PC_PDB_2019 (class name)
template <class K, class V>
class BSTHashMapBase : public BSTScatterTableHeader, public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                   BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Table>
class BSTHashMap : public BSTHashMapBase<K, V>
{
public:
    BSTHashMap() {}
};

// src: PC_PDB_2019 (class name)
template <class K>
class BSTSetBase : public BSTScatterTableHeader, public BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<K>,
                               BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> >
{
};

// src: PC_PDB_2019 (class name)
template <class K, class HashPolicy>
class BSTSet : public BSTSetBase<K>
{
public:
    BSTSet() {}
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& aValue);
    // Q14: stand-in inline linear search (index or -1), as the game expands it.
    int Find(const T& aValue) const
    {
        int iFound = -1;
        unsigned int uiSize = this->size;
        for (unsigned int uiIndex = 0; uiIndex < uiSize && iFound == -1; ++uiIndex) {
            if (reinterpret_cast<const T*>(this->data)[uiIndex] == aValue)
                iFound = (int)uiIndex;
        }
        return iFound;
    }
    void AddUnique(const T& aValue)
    {
        if (Find(aValue) == -1)
            Add(aValue);
    }
    T& operator[](unsigned int auiIndex) { return this->data[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->data[auiIndex]; }
    unsigned int QSize() const { return this->size; }
};

namespace BSScript {

// src: PC_PDB_2019 (class name)
class ObjectTypeInfo
{
public:
    virtual void DeleteThis(unsigned int auiFlags);

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (class name)
class Object
{
public:
    ~Object();
    void IncRef();
    unsigned int DecRef();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

} // namespace BSScript

template <class T>
struct BSTSmartPointerRelease
{
    static void IncRef(T* apObject) { _InterlockedIncrement((long*)&apObject->uiRefCount); }
    static unsigned int DecRef(T* apObject) { return _InterlockedDecrement((long*)&apObject->uiRefCount); }
    static void Delete(T* apObject) { apObject->DeleteThis(1); }
};

template <>
struct BSTSmartPointerRelease<BSScript::Object>
{
    static void IncRef(BSScript::Object* apObject) { apObject->IncRef(); }
    static unsigned int DecRef(BSScript::Object* apObject) { return apObject->DecRef(); }
    static void Delete(BSScript::Object* apObject) { delete apObject; }
};

// src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr)
    {
        if (pPtr)
            BSTSmartPointerRelease<T>::IncRef(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && BSTSmartPointerRelease<T>::DecRef(pObject) == 0)
            BSTSmartPointerRelease<T>::Delete(pObject);
    }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class TESForm;
class TESObjectREFR;

// src: PC_PDB_2019 (class name); only the slots used here are named.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    // src: PC_PDB_2019 (slot names, declared in reverse like the game's pair)
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;

    void SetFormRetainsID(bool abRetain);
    void SetInGameFormFlags(unsigned short ausFlags, bool abSet);
};

// src: PC_PDB_2019 (class name)
class TESContainer
{
public:
    static bool ContainerCanHoldForm(const TESForm* apForm);
};

namespace BSScript {

// src: PC_PDB_2019 (class name)
class BoundScript
{
public:
    // src: PC_PDB_2019 (class name)
    enum DiffType
    {
        kDiffNone = 0,
        kDiffOther = 1,
        kDiffOther2 = 2,
        kDiffBoth = 3
    };
};

// src: PC_PDB_2019 (class name)
class MergedBoundScript
{
public:
    BoundScript::DiffType GetDiffType() const;
    const BSFixedString& GetType() const;
    unsigned int GetPropertyCount() const;
    ~MergedBoundScript();

    BSTSmartPointer<BoundScript> pkChildScript;
    BSTSmartPointer<BoundScript> pkParentScript;
};

class IVirtualMachine;

// The form the virtual machine returns for a bound C object (stand-in: only the two slots used here are modelled).
struct IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 aHandle) const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 aHandle) const;
};

// src: PC_PDB_2019 (class name); only the slots used here are named.
class IVMObjectBindInterface
{
public:
    virtual ~IVMObjectBindInterface();
    virtual void GetFormComponentType();
    virtual bool InitializeDataComponent(const BSFixedString& aType, unsigned __int64 auiObject);
    virtual void ClearDataComponent(BSTSmartPointer<Object>& arpObject, unsigned __int64 auiObject, bool abResolve);
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(const BSFixedString& aType, unsigned int auiPropertyCount, BSTSmartPointer<Object>& arpObject);
};

// src: PC_PDB_2019 (class name); only the slots used here are named.
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual bool GetScriptObjectType(const BSFixedString& aName, BSTSmartPointer<ObjectTypeInfo>& arpType);
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual bool FindBoundObject(unsigned __int64 aHandle, const char* asTypeName, bool abAllowConst, BSTSmartPointer<Object>& arpObject, bool abExactMatch) const;
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unknown190();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arError, unsigned int aeSeverity) const;   // the severity is ErrorLogger::Severity
};

class Variable;
class IHandleReaderWriter;

// src: PC_PDB_2019 (class name); only the slots used here are named.
class ObjectBindPolicy
{
public:
    virtual ~ObjectBindPolicy();

    IVirtualMachine* pVM;
    IVMObjectBindInterface* pBindInterface;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
};

} // namespace BSScript


// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    unsigned int QSize() const { return this->size; }

    // Q14: stand-in iterator; begin and end are null for an empty array, as the game's loop tests the size once for both.
    class const_iterator
    {
    public:
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}

        const T& operator*() const { return *pCurrent; }
        const T* operator->() const { return pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(!QSize() ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(!QSize() ? 0 : static_cast<const T*>(this->data) + QSize()); }
};

template <class K, class V> class BSTScrapHashMap;

// src: PC_PDB_2019 (class name)
template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            QPtr()[0].~T();
    }
    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& aRhs);
    template <class A, class B>
    void Add(const A& aFirst, const B& aSecond);
    unsigned int QSize() const { return uiSize; }
    // Q14: stand-in ForEach: stops when the functor returns anything but 1 (continue).
    template <class F>
    void ForEach(F& aFunctor) const
    {
        const T* pData = QPtr();
        int eResult = 1;
        for (unsigned int uiIndex = 0; uiIndex < uiSize && eResult == 1; ++uiIndex)
            eResult = aFunctor(pData[uiIndex]);
    }
    T* QPtr() { return uiSize > 1 ? pExternalStorage : reinterpret_cast<T*>(internalStorage); }
    const T* QPtr() const { return uiSize > 1 ? pExternalStorage : reinterpret_cast<const T*>(internalStorage); }
    T& operator[](unsigned int auiIndex) { return QPtr()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return QPtr()[auiIndex]; }

    unsigned int uiSize;
    unsigned int unknown004;
    union {
        T* pExternalStorage;
        unsigned char internalStorage[sizeof(T)];
    };
};

namespace GameScript {

// src: PC_PDB_2019 (class name)
class ObjectBindPolicy : public BSScript::ObjectBindPolicy
{
public:
    // src: PC_PDB_2019 (class name)
    struct QueuedObject
    {
        QueuedObject(const BSTSmartPointer<BSScript::Object>& aObject, const BSScript::MergedBoundScript& aBoundInfo);
        BSTSmartPointer<BSScript::Object> kCreatedObject;
        BSScript::MergedBoundScript kBoundInfo;
    };

    virtual void EnsureBaseDataLoaded(unsigned __int64 auiObject);
    virtual void ObjectNoLongerNeeded(unsigned __int64 auiObject);
    virtual void AddBoundInfoImpl(unsigned __int64 auiObject);
    virtual void ClearBoundInfoImpl(unsigned __int64 auiObject);
    virtual void ClearDiskLoadedBoundInfoImpl(unsigned __int64 auiObject);
    virtual void ClearAllBoundInfoImpl();
    virtual void PostBindObject(unsigned __int64 auiObject) const;
    virtual unsigned int GetExtraInfoSize(unsigned __int64 auiObject) const;
    virtual void WriteExtraInfo(unsigned __int64 auiObject, const BSScript::IHandleReaderWriter& akReaderWriter, BSStorage& akStorage) const;
    virtual void ReadExtraInfo(unsigned __int64 auiObject, unsigned short ausVersion, const BSScript::IHandleReaderWriter& akReaderWriter, const BSStorage& akStorage);
    virtual bool IsIgnoringClear() const;
    virtual void ResolveProperties(unsigned __int64 auiObject, const BSTSmartPointer<BSScript::Object>& apObject, const BSTSmartPointer<BSScript::BoundScript>& apScript, bool abResolve);
    virtual void ResolveProperties(unsigned __int64 auiObject, const BSTSmartPointer<BSScript::Object>& apObject, const BSScript::MergedBoundScript& akScript, bool abResolve);
    virtual void ConvertProperties(unsigned __int64 auiObject, const BSTSmartPointer<BSScript::BoundScript>& apScript, bool abConstOnly, BSTScrapHashMap<BSFixedString, BSScript::Variable>& arkProperties, unsigned int& aruiNonConverted) const;
    virtual void ConvertProperties(unsigned __int64 auiObject, const BSScript::MergedBoundScript& akScript, bool abConstOnly, BSTScrapHashMap<BSFixedString, BSScript::Variable>& arkProperties, unsigned int& aruiNonConverted) const;

    BSSpinLock kQueueLock;
    bool bResolveCalled;
    bool bIgnoringClear;
    bool bInitialLoadDone;
    BSTHashMap<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTDefaultScatterTable<unsigned __int64, BSTSmallSharedArray<QueuedObject> > > kQueuedObjects;
    BSTArray<unsigned __int64, BSTArrayHeapAllocator> kQueuedAliases;
    BSTSet<unsigned __int64, BSTScatterTableDefaultHashPolicy<unsigned __int64> > kInitiallyLoadedObjects;

    // Q14: the error post as one static member template taking the VM, so the VM pointer is read before the closure and message are built, as in the game.
    template <class T>
    static void PostError(const BSScript::IVirtualMachine& arVM, const T& aFunctor)
    {
        BSScript::Internal::CachedErrorMessageImpl<T> kMessage(aFunctor);
        arVM.PostCachedErrorToLogger(kMessage, 2);   // ErrorLogger::ERR_ERROR
    }

protected:
    void InitScriptsImpl(unsigned __int64 auiObject, const BSScrapArray<BSScript::MergedBoundScript>& aBoundInfoA, bool abCreateIfNecessary);
};

// Q14: the error-reporting lambda of InitScriptsImpl, written out as the closure the compiler generates (its captures,
// in order: the handle policy, the object and the script type by reference).
class lambda_ed07b502b210e8c707dedb26a94ba3a4
{
public:
    lambda_ed07b502b210e8c707dedb26a94ba3a4(BSScript::IObjectHandlePolicy& arHandlePolicy, unsigned __int64& auiObject, BSFixedString& asscriptType)
        : rHandlePolicy(arHandlePolicy), auiObject(auiObject), sscriptType(asscriptType)
    {
    }

    void operator()(BSFixedString& arMessage) const;

    BSScript::IObjectHandlePolicy& rHandlePolicy;
    unsigned __int64& auiObject;
    BSFixedString& sscriptType;
};

// Q14: the lambda checking whether a queued object already has the script's type, written out as its closure
// (captures: the result flag and the bound script); it returns 0 (stop) on a match, 1 (continue) otherwise.
struct FindSameType
{
    bool* pbSame;
    const BSScript::MergedBoundScript* pScript;
    int operator()(const ObjectBindPolicy::QueuedObject& akObject) const
    {
        const BSFixedString& rScriptType = pScript->GetType();
        const BSFixedString& rObjType = akObject.kBoundInfo.GetType();
        *pbSame = (rObjType.pData == rScriptType.pData);
        return *pbSame ? 0 : 1;
    }
};

} // namespace GameScript

namespace BSScript {
namespace Internal {
// src: PDB 1.10.155 (class template CachedErrorMessageImpl: the base, the constructor, virtual slot 1, the functor
// reference and the cached string)
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const T& aFunctor) : Functor(aFunctor) {}

    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    const T& Functor;
    BSFixedString sCachedValue;
};
}
}

namespace GameScript {

// Q14: whether the object's initial load is already recorded, as one inline test (with the two tests written out at
// the call site the compiler does not expand the set's insert behind them).
inline bool IsInitialLoadRecorded(const ObjectBindPolicy& arPolicy, const unsigned __int64& auiObject)
{
    return arPolicy.bInitialLoadDone || arPolicy.kInitiallyLoadedObjects.Contains(auiObject);
}

// src: PC_PDB_2019 0x14131daf0
void ObjectBindPolicy::InitScriptsImpl(unsigned __int64 auiObject, const BSScrapArray<BSScript::MergedBoundScript>& aBoundInfoA, bool abCreateIfNecessary)
{
    BSScript::IObjectHandlePolicy& rHandlePolicy = pVM->GetObjectHandlePolicy();
    BSAutoLock<BSSpinLock> kLockGuard(kQueueLock);

    BSTSmallSharedArray<QueuedObject> objectListA;
    const BSTHashMap<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTDefaultScatterTable<unsigned __int64, BSTSmallSharedArray<QueuedObject> > >::entry_type* pEntry = kQueuedObjects.Find(auiObject);
    if (pEntry)
        objectListA = pEntry->value;

    BSTSmartPointer<BSScript::Object> pnewObj;
    bool bfound = false;
    bool bfirst = false;
    bool balreadyQueued = false;

    for (const BSScript::MergedBoundScript& kScript : aBoundInfoA) {
        BSScript::BoundScript::DiffType eDiffType = kScript.GetDiffType();
        if (eDiffType == BSScript::BoundScript::kDiffBoth)
            continue;
        bfound = true;
        bfirst = bfirst || eDiffType == BSScript::BoundScript::kDiffNone || eDiffType == BSScript::BoundScript::kDiffOther;

        BSFixedString sscriptType(kScript.GetType());
        const char* pScriptType = sscriptType.QString();   // Q14: the name read into a local before the VM call, so QString comes before the VM's table load, as in the game
        pVM->FindBoundObject(auiObject, pScriptType, true, pnewObj, true);

        if (!pnewObj) {
            if (abCreateIfNecessary) {
                if (pBindInterface->InitializeDataComponent(sscriptType, auiObject)) {
                    if (pBindInterface->Load(sscriptType, kScript.GetPropertyCount(), pnewObj)) {
                        pBindInterface->ClearDataComponent(pnewObj, auiObject, true);
                        if (bResolveCalled) {
                            ResolveProperties(auiObject, pnewObj, kScript, false);
                        } else {
                            balreadyQueued = true;
                            objectListA.Add(pnewObj, kScript);
                        }
                    }
                } else if (rHandlePolicy.HandleIsType(0xa0, auiObject) && !bResolveCalled) {
                    if (kQueuedAliases.Find(auiObject) == -1)
                        kQueuedAliases.Add(auiObject);
                } else if (rHandlePolicy.HandleIsType(0x50, auiObject) || rHandlePolicy.HandleIsType(0x4f, auiObject) ||
                           rHandlePolicy.HandleIsType(0x7e, auiObject) || rHandlePolicy.HandleIsType(0x52, auiObject) ||
                           rHandlePolicy.HandleIsType(0xa0, auiObject) || rHandlePolicy.HandleIsType(0x40, auiObject) ||
                           rHandlePolicy.HandleIsType(0xa3, auiObject) || rHandlePolicy.HandleIsType(0x5f, auiObject)) {
                    PostError(*pVM, lambda_ed07b502b210e8c707dedb26a94ba3a4(rHandlePolicy, auiObject, sscriptType));
                }
            }
        } else {
            bool bsameType = false;
            FindSameType kFind = { &bsameType, &kScript };
            objectListA.ForEach(kFind);
            if (!bsameType)
                ResolveProperties(auiObject, pnewObj, kScript, true);
        }
    }

    if (bfound) {
        TESForm* pForm = static_cast<TESForm*>(rHandlePolicy.GetObjectForHandle(0, auiObject));
        if (pForm) {
            pForm->SetFormRetainsID(true);
            if (bfirst && pForm->IsReference() && TESContainer::ContainerCanHoldForm(pForm))
                pForm->SetInGameFormFlags(8, true);
        }
        if (!IsInitialLoadRecorded(*this, auiObject)) {
            AutoMemContext kContext(0x16);
            kInitiallyLoadedObjects.Insert(auiObject);
        }
    }

    if (balreadyQueued)
        kQueuedObjects.SetAt(auiObject, objectListA);
}

} // namespace GameScript
