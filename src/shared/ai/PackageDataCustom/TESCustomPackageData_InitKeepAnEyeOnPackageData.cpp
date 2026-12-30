#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "shared/BSIntToType.h"
#include "types/AIWorldLocationContext.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/AITargetContext.h"
#include "types/BGSPackageDataNameMap.h"
#include "types/BGSPackageDataValidationContext.h"

// src: PC_PDB_2019 0x1407207b0 (function name and the parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types)

class Actor;
class BGSPackageDataList;
class IAIWorldLocation;
class PACK_TARG_FILE;
class PACK_TARG_FILE_ALT;
class PackageLocation;
class TESFile;
class TESForm;
class TESObjectREFR;
class TESPackage;
class TESPackageData;
template <class T0, int I1, template <class, class> class T2> class BSStringT;
template <class T0, class TPolicy> class DynamicMemoryManagementPol;
template <class T>
struct BSTSmartPointerIntrusiveRefCount;
enum PACK_INTERRUPT_LOCATION;
enum PACK_INTERRUPT_TARGET;

// src: PDB 1.10.155 (enumeration, the enumerators)
enum PACK_TARG_TYPE
{
    PTT_NONE = -1,
    PTT_REFERENCE = 0,
    PTT_OBJECT = 1,
    PTT_TYPE = 2,
    PTT_LINKEDREF = 3,
    PTT_REF_ALIAS = 4,
    PTT_INTERRUPT_DATA = 5,
    PTT_SELF = 6,
    PTT_KEYWORD = 7,
    PTT_REF_COLLECTION = 8
};

// src: PDB 1.10.155 (function operator== of BSFixedString)
// The interned-string equality the scatter table's key comparison uses, in our own words.
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs) { return aLhs.pData == aRhs.pData; }

// src: PDB 1.10.155 (class template BSPointerHandle: base, the copy constructor, the size, 0x4)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

extern const BSFixedString kPackageDataBoolTypeName;  // kPackageDataBoolTypeName (src: PDB 1.10.155)
extern const BSFixedString kPackageDataRef2TypeName_2;  // kPackageDataRef2TypeName (src: PDB 1.10.155)

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template StaticAllocator: the buffer)
template <class TEntry, unsigned int CHUNK>
struct StaticAllocator
{
    char Buffer[CHUNK * sizeof(TEntry)];
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}


namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the eight-byte form and the one that picks it by size)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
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

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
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

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTStaticHashMapBase: the allocator and the scatter-table type; the typedef name is ours)
template <class TLookup, class TStored, unsigned int CHUNK, template <class> class THashPolicy>
struct BSTStaticHashMapBase
{
    template <class TEntry>
    struct Allocator;

    template <class TLookup2, class TStored2>
    struct ScatterTableType : public BSTScatterTable<TLookup2, TStored2, BSTScatterTableDefaultKVStorage, THashPolicy, Allocator, CHUNK>
    {
    };
};

// src: PDB 1.10.155 (struct template BSTStaticHashMapBase: the nested allocator); defined out of its class (the lint refuses the bare name Allocator inside it)
template <class TLookup, class TStored, unsigned int CHUNK, template <class> class THashPolicy>
template <class TEntry>
struct BSTStaticHashMapBase<TLookup, TStored, CHUNK, THashPolicy>::Allocator : public StaticAllocator<TEntry, CHUNK>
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
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class template BSTStaticHashMap: base)
template <class TLookup, class TStored, unsigned int CHUNK, template <class> class THashPolicy>
class BSTStaticHashMap : public BSTHashMap<TLookup, TStored, BSTStaticHashMapBase<TLookup, TStored, CHUNK, THashPolicy>::template ScatterTableType>
{
};

// src: PDB 1.10.155 (struct template IBSTCreator: virtual slots 0 to 2, the size, 0x8)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
    virtual void Destroy(const T*) const = 0;
};

// src: PDB 1.10.155 (class template BSTSingletonImplicit: QInstance with its parameter, the size, 0x1)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PDB 1.10.155 (class template BSTFactoryManager: base, the factories table, GetFactory with its parameter)
template <class TLookupKey, class TCreator, unsigned int CHUNK, template <class> class TSingletonPolicy>
class BSTFactoryManager : public TSingletonPolicy<BSTFactoryManager<TLookupKey, TCreator, CHUNK, TSingletonPolicy> >
{
public:
    const TCreator* GetFactory(const TLookupKey& arName)
    {
        const TCreator* pCreator = 0;
        Factories.GetAt(arName, pCreator);
        return pCreator;
    }

    BSTStaticHashMap<TLookupKey, const TCreator*, CHUNK, BSTScatterTableDefaultHashPolicy> Factories;
};

// src: PDB 1.10.155 (class template BSTCreateFactoryManager: base, Create with its parameter)
template <class TLookupKey, class TObjectType, unsigned int CHUNK>
class BSTCreateFactoryManager : public BSTFactoryManager<TLookupKey, IBSTCreator<TObjectType>, CHUNK, BSTSingletonImplicit>
{
public:
    static TObjectType* Create(const TLookupKey& arIdentifier)
    {
        const IBSTCreator<TObjectType>* pCreator = QInstance().GetFactory(arIdentifier);
        return pCreator ? pCreator->Create() : 0;
    }
};


// src: PDB 1.10.155 (the destructor, the constructor, virtual slots 0 to 3, the size, 0x8)
class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext&) const = 0;
    virtual const PackageLocation* GetAsPackageLocation() const;
    virtual bool IsRefAtLocation(AIWorldLocationContext&, TESObjectREFR*) const = 0;
};

// src: PDB 1.10.155 (the destructor, the constructor, virtual slots 0 to 12, the size, 0x8)
class IPackageData
{
public:
    IPackageData();

    virtual ~IPackageData();
    virtual void InitItem(TESForm*) = 0;
    virtual void Load(TESFile*) = 0;
    virtual void Copy(const IPackageData*) = 0;
    virtual bool Compare(const IPackageData*) const = 0;
    virtual bool Validate(BGSPackageDataValidationContext&) const = 0;
    virtual void RemapInterruptData(PACK_INTERRUPT_TARGET, PACK_INTERRUPT_LOCATION, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    virtual void SaveGame(BGSSaveFormBuffer*) const;
    virtual void LoadGame(BGSLoadFormBuffer*);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol>&, TESForm*) const = 0;
    virtual const BSFixedString& QType() const = 0;
    virtual bool QIsCurrLoc() const;
};

class IAIWorldLocation;
class PackageLocation;

// src: PDB 1.10.155 (bases, the size, 0x10)
class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
};

class ObjectListIterInterface;
class TESBoundObject;

// src: PDB 1.10.155 (base, the destructor, virtual slots 4 to 11, the size, 0x10)
class IAITarget : public IPackageDataAIWorldLocationHandle
{
public:
    virtual ~IAITarget();
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRefOrContainer(AITargetContext&) const = 0;
    virtual TESBoundObject* GetObjectA(AITargetContext&) const = 0;
    virtual unsigned int GetAcquireType() const = 0;
    virtual bool IsValidTarget(AITargetContext&, const TESObjectREFR&) const = 0;
    virtual bool GetHasFurtherTargets() const = 0;
    virtual void AdvanceToNextTarget() = 0;
    virtual int GetCount() const = 0;
    virtual ObjectListIterInterface* GetIterInterface();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext&) const = 0;
};

// src: PDB 1.10.155 (class template BGSNamedPackageData: base, the member, SetUserFlag and QUserFlag with their parameters, the size from its instances)
template <class T>
class BGSNamedPackageData : public T
{
public:
    BGSNamedPackageData();

    virtual ~BGSNamedPackageData();
    virtual void InitItem(TESForm*);
    virtual void Load(TESFile* apFile);
    virtual void Copy(const T*);
    virtual bool Compare(const T* apCompare) const;
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol>&, TESForm*) const = 0;
    virtual const BSFixedString& QType() const = 0;

    static const unsigned __int64 uiPublicFlagC;
    static const unsigned __int64 uiUserFlagC = 2;
    static const unsigned __int64 uiFlagMaskC;
    static const unsigned __int64 uiNameMaskC;

protected:
    bool QUserFlag() const { return (NameAndFlags & uiUserFlagC) != 0; }
    void SetUserFlag(bool abSet) { NameAndFlags = abSet ? (NameAndFlags | uiUserFlagC) : (NameAndFlags & ~uiUserFlagC); }

    unsigned __int64 NameAndFlags;
};

class PackageTarget;

// src: PDB 1.10.155 (class template BGSPackageDataPointerTemplate: base, the pointer member, QData and SetData, virtual slot 12)
template <class T, class TPointerValue, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate : public BGSNamedPackageData<T>
{
public:
    BGSPackageDataPointerTemplate();

    virtual ~BGSPackageDataPointerTemplate();
    virtual void InternalLoad(TESFile*) = 0;

    void SetData(TPointerValue* apData) { Pointer = apData; }
    TPointerValue* QData() const { return Pointer; }

    TPointerValue* Pointer;
};

// src: PDB 1.10.155 (base, the overrides declared, the size, 0x20)
class BGSPackageDataRef : public BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName_2>
{
public:
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const;
    virtual bool IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRefOrContainer(AITargetContext& arContext) const;
    virtual TESBoundObject* GetObjectA(AITargetContext& arContext) const;
    virtual unsigned int GetAcquireType() const;
    virtual bool IsValidTarget(AITargetContext& arContext, const TESObjectREFR& apRef) const;
    virtual bool GetHasFurtherTargets() const;
    virtual void AdvanceToNextTarget();
    virtual int GetCount() const;
    virtual void InternalLoad(TESFile* apFile);
};

// src: PDB 1.10.155 (base, the overrides declared, SetData with its parameter, the size, 0x10)
class BGSPackageDataBool : public BGSNamedPackageData<IPackageData>
{
public:
    virtual bool Validate(BGSPackageDataValidationContext&) const;
    virtual void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol>& arBuf, TESForm*) const;
    virtual const BSFixedString& QType() const;

    void SetData(bool abData) { SetUserFlag(abData); }
    bool QData() const { return QUserFlag(); }
};

// src: PDB 1.10.155 (the destructor, the constructors, SetTargType with its parameter and SetTargReference with its parameter, the size, 0x18)
class PackageTarget
{
public:
    PackageTarget(PACK_TARG_FILE_ALT*);
    PackageTarget(PACK_TARG_FILE*);
    PackageTarget();
    ~PackageTarget();

    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void SetTargReference(TESObjectREFR* apRef);
    void Copy(PackageTarget* apCopy);

    unsigned char unknown000[0x18];
};

// src: PDB 1.10.155 (the members, Add with its parameters and DeleteData, the size, 0x18)
class BGSPackageDataList
{
public:
    BGSPackageDataList();
    ~BGSPackageDataList();

    unsigned char Add(IPackageData* apData, unsigned char aiUID);
    void DeleteData();

    IPackageData** pDataA;
    unsigned char* pUIDsA;
    unsigned short uiDataSize;
    unsigned char ucNextUID;
};

// src: PDB 1.10.155 (the size, 0x110; the untouched ranges are gaps named by their offset)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    unsigned char unknown000[0x110];
};

// src: PDB 1.10.155 (base, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    unsigned char unknown110[0x380];
};

// src: PDB 1.10.155 (the destructor, the constructor, virtual slots 0 to 5, the size, 0x8)
class TESPackageData
{
public:
    TESPackageData();

    virtual ~TESPackageData();
    virtual void Copy(TESPackageData*, TESForm*);
    virtual bool Compare(TESPackageData*);
    virtual void InitItem(TESForm*);
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void LoadGame(BGSLoadFormBuffer*);
};

class IPackageDataTypeCheck;
class IProcedureTreeItem;

// src: PDB 1.10.155 (class template BSTSmartPointer: the pointer member, the size, 0x8)
template <class T0, template <class> class TPolicy>
class BSTSmartPointer
{
public:
    T0* pPtr;
};

// src: PC_PDB_2019 0x1407207b0 (InitKeepAnEyeOnPackageData); src: PDB 1.10.155 (base, members at their offsets, the size, 0x40)
class TESCustomPackageData : public TESPackageData
{
public:
    void InitKeepAnEyeOnPackageData(Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc,
                                    const IPackageDataAIWorldLocationHandle* apUntilWithinLoc);

    BGSPackageDataList Data;
    IProcedureTreeItem* pProcedureTree;
    BSTSmartPointer<BGSPackageDataNameMap, BSTSmartPointerIntrusiveRefCount> spNameMap;
    TESPackage* pTemplateParent;
    unsigned short iVersion;
    bool bAlwaysRecheckConditions;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 0x1407207b0
void TESCustomPackageData::InitKeepAnEyeOnPackageData(Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc,
                                                      const IPackageDataAIWorldLocationHandle* apUntilWithinLoc)
{
    typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> PackageDataFactory;
    typedef BSTCreateFactoryManager<BSFixedString, IPackageData, 256> PackageDataCreator;

    BGSPackageDataRef* pTargetRefData =
        static_cast<BGSPackageDataRef*>(PackageDataCreator::Create(kPackageDataRef2TypeName_2));
    PackageTarget* pTarget = pTargetRefData->QData();
    pTarget->SetTargType(PTT_REFERENCE);
    pTarget->SetTargReference(apActorToPursue->GetHandle());

    const BSFixedString& arWhileType = apWhileWithinLoc->QType();
    IPackageData* pWhileWithinLocData = 0;
    const IBSTCreator<IPackageData>* pWhileCreator = PackageDataFactory::QInstance().GetFactory(arWhileType);
    if (pWhileCreator)
        pWhileWithinLocData = pWhileCreator->Create();
    pWhileWithinLocData->Copy(apWhileWithinLoc);

    const BSFixedString& arUntilType = apUntilWithinLoc->QType();
    IPackageData* pUntilWithinLocData = 0;
    const IBSTCreator<IPackageData>* pUntilCreator = PackageDataFactory::QInstance().GetFactory(arUntilType);
    if (pUntilCreator)
        pUntilWithinLocData = pUntilCreator->Create();
    pUntilWithinLocData->Copy(apUntilWithinLoc);

    BGSPackageDataBool* pBoolData = static_cast<BGSPackageDataBool*>(PackageDataCreator::Create(kPackageDataBoolTypeName));
    pBoolData->SetData(false);

    Data.DeleteData();
    Data.Add(pTargetRefData, 0);
    Data.Add(pWhileWithinLocData, 1);
    Data.Add(pUntilWithinLocData, 2);
    Data.Add(pBoolData, 3);
}
