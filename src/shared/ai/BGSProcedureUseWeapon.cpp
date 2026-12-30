// Functions of shared/ai/BGSProcedureUseWeapon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <stdint.h>
#include <new>
#include "BSFixedString.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "Actor.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "shared/BGSTypedItem.h"
#include "shared/BSIntToType.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/IPackageData.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnedRef.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "NiPointer.h"
#include "MemoryManager.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/BGSPackageDataList.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "shared/BSStringT.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/ReferenceHandle.h"
#include "shared/IBSTCreator.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSPathingStreamRead.h"
#include "AITimeStamp.h"
#include "shared/Form.h"
#include "fields/BGSProcedureUseWeaponExecState.h"
#include "types/BGSAttackData.h"
#include "types/ScrapHeap.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSListForm.h"
#include "types/BGSProcedureCleanUpContext.h"
#include "types/BGSVisitProceduresInitActorLocation.h"
#include "types/BGSTopicSubtypeUnion.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/WeaponFiredEvent.h"
#include "shared/IAIWorldLocation.h"
#include "types/BGSProcedureTravelExecState.h"
#include "TESObjectREFR.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "types/TBO_InstanceData.h"
#include "types/EquippedItemData.h"
#include "types/BGSPackageFlagOverrides.h"
#include "types/CustomActorPackageData.h"
#include "types/ContainerObject.h"
#include "types/TESContainer.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x14070ecc0  bsmain/BSModelDB.h:365
uint64_t *BGSProcedureUseWeapon_lambda_3763db3e_ctor(uint64_t *destination, uint64_t first,
                        uint64_t second) {
  destination[0] = first;
  destination[1] = second;
  return destination;
}

// @f4 0x14070ece0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureUseWeapon_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureUseWeapon_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14070ed20  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureUseWeapon_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14070ed30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureUseWeapon_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureUseWeapon_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureUseWeapon_lambda_3917b636_operator_call

// @f4 0x14070ed80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureUseWeapon_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcedureUseWeapon_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureUseWeapon_lambda_4b841932_operator_call

// @f4 0x14070edd0  shared/ai/BGSProcedureUseWeapon.cpp:215
namespace ns_BGSProcedureUseWeapon_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureUseWeapon@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUseWeapon {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 20 for this class.
uint32_t BGSProcedureUseWeapon::GetNumParamsExpected()
{
    return 20;
}
}   // namespace ns_BGSProcedureUseWeapon_GetNumParamsExpected

// @f4 0x14070f110  shared/ai/BGSProcedureUseWeapon.cpp:388
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialLocation(void* self, void* ptr);

struct Cls_1 {
    uint8_t unk00[0x10];
    void* ptr10;
    uint8_t unk18[0x10];
    void* ptr28;
    uint8_t unk30[0x30];
};

struct Cls_2 {
    uint8_t unk00[0x48];
    void (*fn48)();
};

extern "C" void BGSProcedureUseWeapon_InitActorLocation(void* self, void* arContext, void* arVisitor)
{
    Cls_1* p = *reinterpret_cast<Cls_1**>(reinterpret_cast<uint8_t*>(arContext) + 8);
    if (p->ptr28 == nullptr && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x30) == 0) {
        Cls_2* v = *reinterpret_cast<Cls_2**>(self);
        v->fn48();
    }
    void* rdx = p->ptr10;
    if (rdx != nullptr) {
        BGSVisitProceduresInitActorLocation_SetInitialLocation(arVisitor, rdx);
    }
}

// @f4 0x14070f160  shared/ai/BGSProcedureUseWeapon.cpp:235
extern "C" int Actor_GetProcessLevel(void* self);
extern "C" void BGSProcedureUseWeapon_ProcessLow(void* self, void* arg);
extern "C" void BGSProcedureUseWeapon_ProcessHigh(void* self, void* arg);

extern "C" void BGSProcedureUseWeapon_Process(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* obj = *reinterpret_cast<void**>(vtable);
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x300) == nullptr) {
        return;
    }
    int result = Actor_GetProcessLevel(obj);
    if (result < 0) {
        return;
    }
    if (result > 1) {
        if (result > 3) {
            return;
        }
        BGSProcedureUseWeapon_ProcessLow(self, arg);
        return;
    }
    BGSProcedureUseWeapon_ProcessHigh(self, arg);
}

// @f4 0x14070f1d0  shared/ai/BGSProcedureUseWeapon.cpp:222
namespace ns_BGSProcedureUseWeapon_InitSDM {
class BGSProcedureUseWeapon; // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_char( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_operator_assign_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_uint64( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash_IProcedure( ProcedureFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_2( this, BSFixedString_ctor_char( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure>    ProcedureUseWeaponCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes;
extern "C" uint64_t      autoRegBGSProcedureUseWeapon;
extern "C" uint32_t      S14_BGSProcedureUseWeapon;
extern "C" void          atexit_BGSProcedureUseWeapon_InitSDM_autoRegBGSProcedureUseWeapon();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureUseWeaponFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes.Assign( "UseWeapon" );

    if ( ( S14_BGSProcedureUseWeapon & 1 ) == 0 )
    {
        S14_BGSProcedureUseWeapon |= 1;
        void* self = new ( &autoRegBGSProcedureUseWeapon )
            AutoRegisterFactory<ProcedureUseWeaponCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureUseWeapon )
            AutoRegisterCreator<BGSProcedureUseWeapon, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureUseWeapon_InitSDM_autoRegBGSProcedureUseWeapon );
    }
}
}   // namespace ns_BGSProcedureUseWeapon_InitSDM

// @f4 0x140711460  shared/ai/BGSProcedureUseWeapon.cpp:1326
namespace ns_BGSProcedureUseWeapon_ProcessLow {
// src: PC_PDB_2019 0x140711460 (function name, parameter and the absence of locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, TSecond, ...) and the typedef names are
// ours; bytes no member names are gaps named by their offset)

class BGSProcessContext;
class TESObjectCELL;
class TESWorldSpace;
class BGSProcedureTravelExecState;
class BGSProcedureUseWeaponExecState;
class CustomActorPackageData;
class IAIWorldLocation;
class IPackageDataTypeCheck;
class IProcedureTreeExecState;
class TESBoundObject;
class TESFile;
class TESForm;
class WeaponFiredEvent;
enum BSEventNotifyControl;
template <class T0, class TPolicy> class DynamicMemoryManagementPol;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
class PathingRequest;

// src: PDB 1.10.155 (function operator== of BSFixedString)
// The interned-string equality the scatter table's key comparison uses, in our own words.
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs) { return aLhs.pData == aRhs.pData; }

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
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetEntry(const KeyType& aKey) const { return this->GetAt(pTable, this->Hash(aKey), aKey); }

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

// src: PDB 1.10.155 (struct template BSTStaticHashMapBase: the nested allocator)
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
    const typename TTraits::TableType::EntryType* GetEntry(const typename TTraits::KeyType& aKey) const { return this->TableType::GetEntry(aKey); }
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

// src: PC_PDB_2019 0x1406bf130 (QInstance); src: PDB 1.10.155 (class template BSTFactoryManager: base, the factories table, GetFactory with its parameter)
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

// src: PDB 1.10.155 (class template BSTCreateFactoryManager: base)
template <class TLookupKey, class TObjectType, unsigned int CHUNK>
class BSTCreateFactoryManager : public BSTFactoryManager<TLookupKey, IBSTCreator<TObjectType>, CHUNK, BSTSingletonImplicit>
{
public:
    static TObjectType* Create(const TLookupKey& arIdentifier)
    {
        TObjectType* pCreated = 0;
        const typename BSTStaticHashMap<TLookupKey, const IBSTCreator<TObjectType>*, CHUNK, BSTScatterTableDefaultHashPolicy>::TableType::EntryType* pEntry = QInstance().Factories.GetEntry(arIdentifier);
        if (pEntry && pEntry->QValue())
            pCreated = pEntry->QValue()->Create();
        return pCreated;
    }
};

// src: PDB 1.10.155 (class BGSProcedureTreeExecStateFactory: base)
class BGSProcedureTreeExecStateFactory : public BSTCreateFactoryManager<BSFixedString, IProcedureTreeExecState, 256>
{
};

// src: PDB 1.10.155 (the virtual destructor, virtual slots 1 to 8, the size, 0x8)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext&);
    virtual void RecycleChildren() = 0;
    virtual const BGSTopicSubtypeUnion* GetDialogueTopicSelection() const;
    virtual const IAIWorldLocation* GetHoldPositionLocation() const;
    virtual const BSFixedString& QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer*, CustomActorPackageData*);
    virtual void LoadGame(BGSLoadFormBuffer*, CustomActorPackageData*);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
};


// the travel exec state's type name (BGSTypedItem<BGSProcedureTravelExecState, IProcedureTreeExecState>::TypeName, src: PDB 1.10.155), read through its placeholder
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureTravelExecState;

// src: PDB 1.10.155 (class template BSTSmartPointer: the pointer member, the size, 0x8)
template <class T0, template <class> class TPolicy>
class BSTSmartPointer
{
public:
    T0* pPtr;
};

// src: PDB 1.10.155 (base, the members at their offsets, Init and Process with their parameters, the size, 0x30)
class BGSProcedureTravelExecState : public BGSTypedItem<BGSProcedureTravelExecState, IProcedureTreeExecState>
{
public:
    // src: PC_PDB_2019 0x140702750
    void Init(const IAIWorldLocation* apDestination);
    // src: PC_PDB_2019 0x140702790
    void Process(BGSProcessContext& arContext, bool abRideHorse);

    const IAIWorldLocation* pDestination;                                            // 08
    const class IPackageDataAIWorldLocationHandle* pPackLocData;                       // 10
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;       // 18
    bool bNewPackage;                                                                  // 20
    bool bDoneClothesChange;                                                           // 21
    bool bPreferPreferredPath;                                                         // 22
    bool bAtDestination;                                                               // 23
    bool bForceSoftRadius;                                                             // 24
    bool bForceHardRadius;                                                             // 25
    bool bIgnoreHeading;                                                               // 26
    bool bSearchForLandingSite;                                                        // 27
    bool bAllowWarpingInDialogue;                                                      // 28
    bool bTriggeredLandingProcedure;                                                   // 29
    uint8_t unknown02a[0x6];
};

// src: PDB 1.10.155 (the destructor, virtual slots 1 to 26, the size, 0x8)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const = 0;
    virtual void RecycleChildren() const = 0;
    virtual bool IsInSameSpaceAs(TESObjectREFR*) const = 0;
    virtual float GetRefDistanceSqFrom(TESObjectREFR*) const = 0;
    virtual bool IsRefAt(TESObjectREFR*) const = 0;
    virtual float GetOrientation() const = 0;
    virtual const NiPoint3& GetLocationCoord() const = 0;
    virtual TESObjectCELL* GetParentCell() const = 0;
    virtual TESWorldSpace* GetWorldSpace() const = 0;
    virtual float GetOuterBoundRadius() const = 0;
    virtual float GetRadius() const = 0;
    virtual bool IsMobile() const = 0;
    virtual bool GetPathingShouldOrientAtEnd() const = 0;
    virtual bool GetPreferSoftPathing() const = 0;
    virtual float GetPathingOrientAtEndTolerance() const = 0;
    virtual bool GetWorldLocation(class BGSWorldLocation&) const = 0;
    virtual bool IsSpherical() const = 0;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAsRef() const = 0;
    virtual bool IsValid() const = 0;
    virtual bool IsAirborne() const = 0;
    virtual float GetHeight() const = 0;
    virtual void SetRadius(float);
    virtual const BSFixedString& QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer*) const = 0;
    virtual void LoadGame(BGSLoadFormBuffer*) = 0;
    virtual void InitLoadGame(BGSLoadFormBuffer*) = 0;
};

// src: PDB 1.10.155 (enumeration PROCESS_TYPE)
enum PROCESS_TYPE : int
{
};

// src: PDB 1.10.155 (the members at their offsets, the size, 0x38)
class BGSProcessParams
{
public:
    Actor& rProcessingActor;          // 00
    class TESQuest* pQuest;           // 08
    BGSPackageDataList& PackageData;  // 10
    class ActorPackage& rActorPackage; // 18
    class IVisitProcedures& rVisitor; // 20
    float fSeconds;                   // 28
    PROCESS_TYPE eProcessLevel;       // 2c
    bool bPackageDone;                // 30
    bool bEvaluateConditions;         // 31
    bool bContinueProcessing;         // 32
    bool bProcedureControlsSpeedAtPathEnd;  // 33
    bool bLoadIntoFurniture;          // 34
    uint8_t unknown035[0x3];
};

// src: PC_PDB_2019 0x140717100 (SetNodeFailed); src: PDB 1.10.155 (the members at their offsets, the size, 0x18)
class BGSProcessContext
{
public:
    void SetNodeFailed();
    Actor& QActor() const { return rParams.rProcessingActor; }

    BGSProcessParams& rParams;                  // 00
    IProcedureTreeExecState& rExecState;        // 08
    bool bNodeDone;                             // 10
    bool bNodeSucceeded;                        // 11
    bool bSuccessCompletesPackage;              // 12
    uint8_t unknown013[0x5];
};

// src: PDB 1.10.155 (bases at 0 and 8, the members at their offsets, QInitialized, the size, 0x50)
class BGSProcedureUseWeaponExecState : public BGSTypedItem<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>, public BSTEventSink<WeaponFiredEvent>
{
public:
    bool QInitialized() const { return pWeaponObject != 0 || uiWeaponType != 0; }

    virtual ~BGSProcedureUseWeaponExecState();
    virtual void RecycleChildren();
    virtual BSEventNotifyControl ProcessEvent(const WeaponFiredEvent&, BSTEventSource<WeaponFiredEvent>*);

    const IAIWorldLocation* pLocation;                                          // 10
    const IAIWorldLocation* pTargetLocation;                                    // 18
    BGSProcedureTravelExecState* pTravelExecState;                              // 20
    TESBoundObject* pWeaponObject;                                              // 28
    unsigned int uiWeaponType;                                                  // 30
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAttacker;   // 34
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAttackTarget; // 38
    unsigned int eUseWeaponStatus;                                              // 3c
    float fUseItemTimer;                                                        // 40
    short sShotsToFire;                                                         // 44
    short sShotsFired;                                                          // 46
    short sVolleysFired;                                                        // 48
    unsigned char ucPowerAttacks;                                               // 4a
    unsigned char ucNormalAttacks;                                              // 4b
    uint8_t unknown04c[0x4];
};

// src: PDB 1.10.155 (the destructor, virtual slots 1 to 31, the size, 0x8)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void Copy(IProcedure*);
    virtual bool Compare(IProcedure*);
    virtual void Save();
    virtual void Load(TESFile*);
    virtual void InitItem(TESForm*) = 0;
    virtual bool Validate(BGSProcessContext&) const = 0;
    virtual bool ValidateExecState(const IProcedureTreeExecState&) const = 0;
    virtual IProcedureTreeExecState* CreateExecState() const = 0;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const = 0;
    virtual void InitActorAnimPose(BGSProcessContext&) const = 0;
    virtual void Process(BGSProcessContext&) const = 0;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFollowTarget(BGSProcessContext&) const = 0;
    virtual const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>* GetEscortTargets(BGSProcessContext&) const = 0;
    virtual bool CheckGuardWarnTargets(BGSProcessContext&, BGSListForm&) const = 0;
    virtual bool GetWarningToLeave(BGSProcessContext&) const = 0;
    virtual unsigned int GetNumParamsExpected() const = 0;
    virtual const IPackageDataTypeCheck& QExpectedParamType(unsigned int) const = 0;
    virtual const char* QExpectedParamName(unsigned int) const = 0;
    virtual bool GetParamRequired(unsigned int) const = 0;
    virtual bool GetCanSucceed() const = 0;
    virtual bool GetSuccessCompletesPackage() const = 0;
    virtual bool GetContinueWhenDone() const = 0;
    virtual bool GetSandbox() const = 0;
    virtual bool GetCombatProcedure() const = 0;
    virtual bool IsForceGreet() const = 0;
    virtual bool GetAllowPreferredSpeed() const = 0;
    virtual const BGSPackageFlagOverrides* GetFlagOverrides() const = 0;
    virtual void SetFlagOverrides(BGSPackageFlagOverrides*) = 0;
    virtual void SetParameterListToPointerMode(const BGSPackageDataList&, bool) = 0;
    virtual const BSFixedString& QType() const = 0;
};

// src: PDB 1.10.155 (base, the nested class ParameterArray, the members at their offsets, virtual slots 32 to 34 and the overrides declared, the size, 0x38)
class BGSProcedureBase : public IProcedure
{
public:
    class ParameterArray
    {
    public:
        uint8_t unknown000[0x20];
    };

    virtual ~BGSProcedureBase();
    virtual bool GetMentalOnly() const;
    virtual bool CanHaveFlagOverrides() const;
    virtual void SetSuccessCompletesPackage(bool);
    virtual void InitItem(TESForm*);
    virtual bool Validate(BGSProcessContext&) const;
    virtual bool ValidateExecState(const IProcedureTreeExecState&) const;
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void InitActorAnimPose(BGSProcessContext&) const;
    virtual void Process(BGSProcessContext&) const = 0;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFollowTarget(BGSProcessContext&) const;
    virtual const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>* GetEscortTargets(BGSProcessContext&) const;
    virtual bool CheckGuardWarnTargets(BGSProcessContext&, BGSListForm&) const;
    virtual bool GetWarningToLeave(BGSProcessContext&) const;
    virtual bool GetCanSucceed() const;
    virtual bool GetSuccessCompletesPackage() const;
    virtual bool GetContinueWhenDone() const;
    virtual bool GetSandbox() const;
    virtual bool GetCombatProcedure() const;
    virtual bool IsForceGreet() const;
    virtual bool GetAllowPreferredSpeed() const;
    virtual const BGSPackageFlagOverrides* GetFlagOverrides() const;
    virtual void SetFlagOverrides(BGSPackageFlagOverrides*);
    virtual void SetParameterListToPointerMode(const BGSPackageDataList&, bool);

    ParameterArray Parameters;               // 08
    unsigned int uiFlags;                    // 28
    uint8_t unknown02c[0x4];
    BGSPackageFlagOverrides* pFlagOverrides; // 30
};

extern const IPackageDataTypeCheck* const kProcedureUseWeaponParamTypes[];
// src: PDB 1.10.155 (class template, from its instance BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes> (the parameter names are ours), base, virtual slot 35 and the overrides declared, the size, 0x38)
template <class T0, const IPackageDataTypeCheck* const* TSecond>
class BGSProcedureTyped : public T0
{
public:
    virtual const BSFixedString& QExpectedParamTypeName(unsigned int) const;
    virtual unsigned int GetNumParamsExpected() const = 0;
    virtual const IPackageDataTypeCheck& QExpectedParamType(unsigned int) const;
    virtual const char* QExpectedParamName(unsigned int) const;
    virtual bool GetParamRequired(unsigned int) const;
    virtual const BSFixedString& QType() const;
};

// src: PDB 1.10.155 (base, the destructor, the overrides declared, ProcessLow, the size, 0x38)
class BGSProcedureUseWeapon : public BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>
{
public:
    virtual ~BGSProcedureUseWeapon();
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void Process(BGSProcessContext&) const;
    virtual unsigned int GetNumParamsExpected() const;

    void ProcessLow(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x140711460
void BGSProcedureUseWeapon::ProcessLow(BGSProcessContext& arContext) const
{
    Actor& rActor = arContext.QActor();  // Q14: the processing actor, kept for the bytes (the PDB lists no such local)
    if (!rActor.pCurrentProcess)
        return;

    BGSProcedureUseWeaponExecState& rExecState = static_cast<BGSProcedureUseWeaponExecState&>(arContext.rExecState);
    if (!rExecState.QInitialized())
        InitExecState(arContext);
    if (rExecState.QInitialized())
    {
        arContext.SetNodeFailed();
        return;
    }

    if (rExecState.pLocation && !rExecState.pLocation->IsInSameSpaceAs(&rActor))
    {
        if (!rExecState.pTravelExecState)
        {
            rExecState.pTravelExecState =
                static_cast<BGSProcedureTravelExecState*>(BGSProcedureTreeExecStateFactory::Create(BGSTypedItem_TypeName_BGSProcedureTravelExecState));
            rExecState.pTravelExecState->Init(rExecState.pLocation);
        }
        if (rExecState.pTravelExecState)
            rExecState.pTravelExecState->Process(arContext, false);
    }
}
}   // namespace ns_BGSProcedureUseWeapon_ProcessLow

// @f4 0x1407115c0  shared/ai/BGSProcedureUseWeapon.cpp:1415



extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void TESObjectWEAP_RegisterWeaponFiredEvent(void* sink) throw();

class TESBoundObject;
class BGSProcedureUseWeaponExecState : public BGSTypedItem<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>, public BSTEventSink<WeaponFiredEvent>
{
public:
    BGSProcedureUseWeaponExecState() throw();
    virtual ~BGSProcedureUseWeaponExecState() throw();
    virtual int ProcessEvent(const WeaponFiredEvent* event, void* source);
    IAIWorldLocation* ptr10;
    IAIWorldLocation* ptr18;
    BGSProcedureTravelExecState* ptr20;
    TESBoundObject* ptr28;
    uint32_t value30;
    uint32_t value34;
    uint32_t value38;
    float pair3c[2];
    float pair44[2];
};
BGSProcedureUseWeaponExecState::BGSProcedureUseWeaponExecState() throw() : ptr10(0), ptr18(0), ptr20(0), ptr28(0), value30(0), value34(BSUntypedPointerHandle_21_5_hNull), value38(BSUntypedPointerHandle_21_5_hNull)
{
    pair3c[0] = pair3c[1] = 0.0f;
    pair44[0] = pair44[1] = 0.0f;
    TESObjectWEAP_RegisterWeaponFiredEvent(static_cast<BSTEventSink<WeaponFiredEvent>*>(this));
}

// @f4 0x140711630  shared/ai/BGSProcedureUseWeapon.cpp:1422
namespace ns_BGSProcedureUseWeaponExecState_dtor {
uint64_t BGSProcedureUseWeaponExecState_RecycleChildren();
uint64_t TESObjectWEAP_UnregisterWeaponFiredEvent(uint64_t);

extern unsigned char BGSProcedureUseWeaponExecState_vftable_BGSTypedItem[];
extern unsigned char BGSProcedureUseWeaponExecState_vftable_BSTEventSink[];
extern unsigned char BSTEventSink_WeaponFiredEvent_vftable[];
extern unsigned char IProcedureTreeExecState_vftable[];

uint64_t BGSProcedureUseWeaponExecState_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSProcedureUseWeaponExecState_vftable_BGSTypedItem);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BGSProcedureUseWeaponExecState_vftable_BSTEventSink);
    BGSProcedureUseWeaponExecState_RecycleChildren();
    TESObjectWEAP_UnregisterWeaponFiredEvent(self + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_WeaponFiredEvent_vftable);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
    return reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
}
}   // namespace ns_BGSProcedureUseWeaponExecState_dtor

// @f4 0x140711690  shared/ai/BGSProcedureUseWeapon.cpp:1433
namespace ns_BGSProcedureUseWeaponExecState_ProcessEvent {
struct NiRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct BSHandleRefObject : NiRefObject
{
};

struct TESObjectREFR
{
    unsigned char pad0[0x20];
    BSHandleRefObject handleRefObject;      // +0x20
};

struct BSPointerHandleSmartPointerBase
{
    BSPointerHandleSmartPointerBase() {}
    BSPointerHandleSmartPointerBase(const BSPointerHandleSmartPointerBase&) {}
};

struct ActorSmartPointer : BSPointerHandleSmartPointerBase
{
    TESObjectREFR* m_pObject;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* apHandle, ActorSmartPointer* aspOut);

struct WeaponFiredEvent
{
    char pad00[8];
    TESObjectREFR* spShooter;                  // 0x08
};

class BGSProcedureUseWeaponExecState
{
public:
    virtual void v00();
    virtual int ProcessEvent(WeaponFiredEvent* ctx);

    char pad08[0x2c - 8];
    uint32_t handle;                        // 0x2c
    char pad30[0x3e - 0x30];
    uint16_t counter;                       // 0x3e
};

int BGSProcedureUseWeaponExecState::ProcessEvent(WeaponFiredEvent* arEvt)
{
    ActorSmartPointer spattacker;
    spattacker.m_pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle, &spattacker);
    TESObjectREFR* refr = spattacker.m_pObject;
    if (refr)
    {
        if (refr == arEvt->spShooter)
            ++counter;
        refr->handleRefObject.DecRefHandle();
    }
    return Continue;
}
}   // namespace ns_BGSProcedureUseWeaponExecState_ProcessEvent

// @f4 0x140711a40  shared/ai/BGSProcedureUseWeapon.cpp:1601
namespace ns_BGSProcedureUseWeaponExecState_RecycleChildren {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t);
typedef void (*StoredCallback6)(uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance_IAIWorldLocation();
uint64_t BSTFactoryManager_GetFactory_IAIWorldLocation(uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
uint64_t BSTFactoryManager_GetFactory_IProcedureTreeExecState(uint64_t, uint64_t);

void BGSProcedureUseWeaponExecState_RecycleChildren(int64_t self)

{

  int64_t *value1;

  uint64_t value2;

  uint64_t value3;

  int64_t *value4;

  value1 = *(int64_t * *)&((fields::BGSProcedureUseWeaponExecState *)self)->pLocation;

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_IAIWorldLocation();

    value4 = (int64_t *)BSTFactoryManager_GetFactory_IAIWorldLocation((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t * *)&((fields::BGSProcedureUseWeaponExecState *)self)->pTargetLocation;

  *(uint64_t *)&((fields::BGSProcedureUseWeaponExecState *)self)->pLocation = 0;

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0xb8)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_IAIWorldLocation();

    value4 = (int64_t *)BSTFactoryManager_GetFactory_IAIWorldLocation((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback4*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  value1 = *(int64_t * *)&((fields::BGSProcedureUseWeaponExecState *)self)->pTravelExecState;

  *(uint64_t *)&((fields::BGSProcedureUseWeaponExecState *)self)->pTargetLocation = 0;

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x28)))((uint64_t)(value1));

    value3 = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();

    value4 = (int64_t *)BSTFactoryManager_GetFactory_IProcedureTreeExecState((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback6*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

  }

  *(uint64_t *)&((fields::BGSProcedureUseWeaponExecState *)self)->pTravelExecState = 0;

  return;

}
}   // namespace ns_BGSProcedureUseWeaponExecState_RecycleChildren

// @f4 0x140711b50  shared/ai/BGSProcedureUseWeapon.cpp:1499
namespace ns_BGSProcedureUseWeaponExecState_SaveGame {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void BGSSaveGameBuffer_SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      BGSSaveGameBuffer_SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer *, TESForm *, bool);
extern void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer *, const char *, bool);
struct TypeName;
extern const char *BSFixedString_QString(const TypeName *);
struct IAIWorldLocation {
  struct Methods {
    void (*baseMethods[23])();
    const TypeName *(*type)(IAIWorldLocation *);
    void (*save)(IAIWorldLocation *, BGSSaveFormBuffer *);
  } *methods;
};
struct BGSProcedureTravelExecState {
  struct Methods {
    void (*baseMethods[6])();
    void (*save)(BGSProcedureTravelExecState *, BGSSaveFormBuffer *, void *);
  } *methods;
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void release() {
    if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
struct ObjectReference : TESForm {
  NiRefObject handle;
};
struct ResolvedReference {
  ObjectReference *value;
  ResolvedReference(ObjectReference *p) : value(p) {}
  void release() {
    ObjectReference *old = value;
    if (old)
      old->handle.release();
  }
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const ReferenceHandle &, ObjectReference *&);
class BGSProcedureUseWeaponExecState {
public:
  void SaveGame(BGSSaveFormBuffer *out, CustomActorPackageData* context) const;
  void *procedureType;
  void *eventSink;
  IAIWorldLocation *target, *location;
  BGSProcedureTravelExecState *child;
  TESForm *weapon;
  unsigned stage;
  ReferenceHandle targetHandle, sourceHandle;
  unsigned counter;
  float delay;
  unsigned short shots, volleys, remaining;
  unsigned char flags, mode;
};
// src: RTTI BGSProcedureUseWeaponExecState, virtual slot 6
void BGSProcedureUseWeaponExecState::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer,
                                              CustomActorPackageData* apCustomData) const {
  {
    bool present = this->target != 0;
    apSaveGameBuffer->SaveData(&present, sizeof(present));
    if (present) {
      BGSSaveGameBuffer_SaveString(
          apSaveGameBuffer, BSFixedString_QString(this->target->methods->type(this->target)), false);
      this->target->methods->save(this->target, apSaveGameBuffer);
    }
  }
  {
    bool present = this->location != 0;
    apSaveGameBuffer->SaveData(&present, sizeof(present));
    if (present) {
      BGSSaveGameBuffer_SaveString(
          apSaveGameBuffer, BSFixedString_QString(this->location->methods->type(this->location)),
          false);
      this->location->methods->save(this->location, apSaveGameBuffer);
    }
  }
  bool present = this->child != 0;
  apSaveGameBuffer->SaveData(&present, sizeof(present));
  if (present)
    this->child->methods->save(this->child, apSaveGameBuffer, apCustomData);
  BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, this->weapon, false);
  apSaveGameBuffer->SaveData(&this->stage, sizeof(this->stage));
  {
    ReferenceHandle handle = this->targetHandle;
    ObjectReference *ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref);
    ResolvedReference resolved(ref);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, resolved.value, false);
    resolved.release();
  }
  {
    ReferenceHandle handle = this->sourceHandle;
    ObjectReference *ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref);
    ResolvedReference resolved(ref);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, resolved.value, false);
    resolved.release();
  }
  apSaveGameBuffer->SaveData(&this->shots, sizeof(this->shots));
  apSaveGameBuffer->SaveData(&this->volleys, sizeof(this->volleys));
  apSaveGameBuffer->SaveData(&this->remaining, sizeof(this->remaining));
  apSaveGameBuffer->SaveData(&this->delay, sizeof(this->delay));
  apSaveGameBuffer->SaveData(&this->mode, sizeof(this->mode));
  apSaveGameBuffer->SaveData(&this->flags, sizeof(this->flags));
}
}   // namespace ns_BGSProcedureUseWeaponExecState_SaveGame

// @f4 0x140711e60  shared/ai/BGSProcedureUseWeapon.cpp:1538
namespace ns_BGSProcedureUseWeaponExecState_LoadGame {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void BSFixedString_ctor();       // constructor (empty string)
    void BSFixedString_dtor();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
    bool LoadFormID(uint32_t& formID);
    void LoadStringA(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};



// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    IProcedureTreeExecState* pProcedureExecState;          // 20
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual void IsValid();
    virtual void IsAirborne();
    virtual void GetHeight();
    virtual void SetRadius();
    virtual void QType();
    virtual void SaveGame();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};


// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;


// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer() : m_pointer(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pointer = other.m_pointer;
        T* old = m_pointer;
        if (pointer != old) {
            if (pointer)
                _InterlockedIncrement(&pointer->m_refCount);
            m_pointer = pointer;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pointer;
};


// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};


// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void QType();
    virtual void SaveGame();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ProcedureTreeExecStateFactory;

extern const BSFixedString BGSTypedItem_TypeName_BGSProcedureTravelExecState;      // type name of the travel exec state

// src: RTTI (BGSProcedureTravelExecState)
class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (BSTEventSink<WeaponFiredEvent>)
class WeaponFiredEventSink
{
public:
    virtual ~WeaponFiredEventSink();
};

// src: reasoned name (reads a form ID and looks the form up)
template <class T>
inline T* LoadForm(BGSLoadGameBuffer* buffer)
{
    uint32_t formID = 0;
    buffer->LoadFormID(formID);
    return dynamic_cast<T*>(TESForm::GetFormByNumericID(formID));
}

// src: PC_PDB_2019 (BGSProcedureUseWeaponExecState)
class BGSProcedureUseWeaponExecState : public IProcedureTreeExecState, public WeaponFiredEventSink
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pLocation;                      // 10
    const IAIWorldLocation* pTargetLocation;                // 18
    BGSProcedureTravelExecState* pTravelExecState;          // 20
    TESBoundObject* pWeaponObject;                          // 28
    uint32_t uiWeaponType;                                  // 30
    BSPointerHandle<TESObjectREFR> hAttacker;               // 34
    BSPointerHandle<TESObjectREFR> hAttackTarget;           // 38
    uint32_t eUseWeaponStatus;                              // 3c
    float fUseItemTimer;                                    // 40
    int16_t sShotsToFire;                                   // 44
    int16_t sShotsFired;                                    // 46
    int16_t sVolleysFired;                                  // 48
    uint8_t ucPowerAttacks;                                 // 4a
    uint8_t ucNormalAttacks;                                // 4b
};

// src: PC_PDB_2019 0x140711e60
void BGSProcedureUseWeaponExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, sizeof(bhasLocation), sizeof(bhasLocation));
    if (bhasLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pLocation = location;
        string.BSFixedString_dtor();
    }
    bool bhasTargetLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasTargetLocation, sizeof(bhasTargetLocation), sizeof(bhasTargetLocation));
    if (bhasTargetLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pTargetLocation = location;
        string.BSFixedString_dtor();
    }
    bool btravelExecState;
    apLoadGameBuffer->LoadDataEndian(&btravelExecState, sizeof(btravelExecState), sizeof(btravelExecState));
    if (btravelExecState) {
        IProcedureTreeExecState* state = 0;
        IBSTCreator<IProcedureTreeExecState>* creator = BSTSingletonImplicit<ProcedureTreeExecStateFactory>::QInstance().GetCreator(BGSTypedItem_TypeName_BGSProcedureTravelExecState);
        if (creator)
            state = creator->Create();
        pTravelExecState = static_cast<BGSProcedureTravelExecState*>(state);
        pTravelExecState->LoadGame(apLoadGameBuffer, apCustomData);
    }
    pWeaponObject = LoadForm<TESBoundObject>(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&uiWeaponType, sizeof(uiWeaponType), sizeof(uiWeaponType));
    apLoadGameBuffer->LoadFormID(hAttacker);
    apLoadGameBuffer->LoadFormID(hAttackTarget);
    apLoadGameBuffer->LoadDataEndian(&sShotsToFire, sizeof(sShotsToFire), sizeof(sShotsToFire));
    apLoadGameBuffer->LoadDataEndian(&sShotsFired, sizeof(sShotsFired), sizeof(sShotsFired));
    apLoadGameBuffer->LoadDataEndian(&sVolleysFired, sizeof(sVolleysFired), sizeof(sVolleysFired));
    apLoadGameBuffer->LoadDataEndian(&fUseItemTimer, sizeof(fUseItemTimer), sizeof(fUseItemTimer));
    apLoadGameBuffer->LoadDataEndian(&ucNormalAttacks, sizeof(ucNormalAttacks), sizeof(ucNormalAttacks));
    apLoadGameBuffer->LoadDataEndian(&ucPowerAttacks, sizeof(ucPowerAttacks), sizeof(ucPowerAttacks));
    eUseWeaponStatus = 0;
}
}   // namespace ns_BGSProcedureUseWeaponExecState_LoadGame

// @f4 0x1407121d0  shared/ai/BGSProcedureUseWeapon.cpp:1587
namespace ns_BGSProcedureUseWeaponExecState_InitLoadGame {
struct BGSProcedureUseWeaponExecState;
class IAIWorldLocation;
class Type2_18;

struct BGSProcedureUseWeaponExecState
{
	char pad00[0x10];
	IAIWorldLocation* pLocation;
	Type2_18* pTargetLocation;
};

class IAIWorldLocation
{

public:
	virtual void V0();
	virtual void Clone();
	virtual void RecycleChildren();
	virtual void IsInSameSpaceAs();
	virtual void GetRefDistanceSqFrom();
	virtual void IsRefAt();
	virtual void GetOrientation();
	virtual void GetLocationCoord();
	virtual void GetParentCell();
	virtual void GetWorldSpace();
	virtual void GetOuterBoundRadius();
	virtual void GetRadius();
	virtual void IsMobile();
	virtual void GetPathingShouldOrientAtEnd();
	virtual void GetPreferSoftPathing();
	virtual void GetPathingOrientAtEndTolerance();
	virtual void GetWorldLocation();
	virtual void IsSpherical();
	virtual void GetAsRef();
	virtual void IsValid();
	virtual void IsAirborne();
	virtual void GetHeight();
	virtual void SetRadius();
	virtual void QType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
};

class Type2_18
{

public:
	virtual void V0();
	virtual void Clone();
	virtual void RecycleChildren();
	virtual void IsInSameSpaceAs();
	virtual void GetRefDistanceSqFrom();
	virtual void IsRefAt();
	virtual void GetOrientation();
	virtual void GetLocationCoord();
	virtual void GetParentCell();
	virtual void GetWorldSpace();
	virtual void GetOuterBoundRadius();
	virtual void GetRadius();
	virtual void IsMobile();
	virtual void GetPathingShouldOrientAtEnd();
	virtual void GetPreferSoftPathing();
	virtual void GetPathingOrientAtEndTolerance();
	virtual void GetWorldLocation();
	virtual void IsSpherical();
	virtual void GetAsRef();
	virtual void IsValid();
	virtual void IsAirborne();
	virtual void GetHeight();
	virtual void SetRadius();
	virtual void QType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame(unsigned __int64);
};

void BGSProcedureUseWeaponExecState_InitLoadGame(BGSProcedureUseWeaponExecState* apThis, unsigned __int64 apLoadGameBuffer)
{
	IAIWorldLocation* p102 = apThis->pLocation;
	if (p102)
	{
	p102->InitLoadGame();
	}
	Type2_18* p182 = apThis->pTargetLocation;
	if (p182)
	{
	p182->InitLoadGame(apLoadGameBuffer);
	}
}
}   // namespace ns_BGSProcedureUseWeaponExecState_InitLoadGame

// @f4 0x140712230  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureUseWeapon_lambda_72c298de_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t BGSProcedureUseWeapon_lambda_72c298de_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_BGSProcedureUseWeapon_lambda_72c298de_operator_call

// @f4 0x140712260  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureUseWeapon_lambda_d1af22c5_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t BGSProcedureUseWeapon_lambda_d1af22c5_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_BGSProcedureUseWeapon_lambda_d1af22c5_operator_call

// @f4 0x140712280  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSProcedureUseWeapon_lambda_44e31d93_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1407122b0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSProcedureUseWeapon_lambda_44e31d93_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140712330  shared/ai/BGSProcedureUseWeapon.cpp:620
namespace ns_BGSProcedureUseWeapon_lambda_c90f35d1_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct TBO_InstanceData;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;
struct Object13;

struct Object
{
    Object3* m0;
    Object5* m8;
    void* m10;
    Object11* m18;
    Object8* m20;
    Object9* m28;
    Object10* m30;
    Object13* m38;
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object3
{
    int m0;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    void* m0;
};

struct TBO_InstanceData
{
    virtual void* vf0(int);
    int uiRefCount;
};

struct Object7
{
    virtual void* vf0(int);
    int m8;
};

struct Object8
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object9
{
    unsigned char m0;
};

struct Object10
{
    int m0;
};

struct Object11
{
    Object12* m0;
};

struct Object12
{
    uint8_t pad0[0x2cf];
    unsigned char m2cf;
};

struct Object13
{
    unsigned char m0;
};

struct StackObj30
{
    uint8_t pad0[0x8];
    Object7* m8;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    TBO_InstanceData* m8;
};

void BGSObjectInstance_operator_assign(void*, void*);
unsigned char TESPackage_FormMatchesPackageObjectType(void*, int);
void* Actor_GetCurrentAmmo(void*, int);
void* Actor_EquipAmmo(void*, int);
Object4* Actor_GetEquippedItem(void*, void*, int);
void* Actor_GetCurrentWeapon(void*, void*, int);

bool BGSProcedureUseWeapon_lambda_c90f35d1_operator_call(Object* apArg1, Object2* arEquippedWeapon)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    apArg1->m0->m0 = arEquippedWeapon->m18;
    Object4* result = (Object4*)(Actor_GetEquippedItem(apArg1->m10, &tmp, apArg1->m0->m0));
    apArg1->m8->m0 = result->m0;
    TBO_InstanceData* value = tmp.m8;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    void* result3 = Actor_GetCurrentWeapon(apArg1->m10, &tmp2, apArg1->m0->m0);
    BGSObjectInstance_operator_assign((&apArg1->m18)[0], result3);
    TBO_InstanceData* value4 = (TBO_InstanceData *)(tmp2.m8);
    if (0 != value4)
    {
        if (_InterlockedDecrement((long*)&value4->uiRefCount) == 0)
        {
            value4->vf0(1);
        }
    }
    if (apArg1->m20->m28 != 0)
    {
        apArg1->m28->m0 = (apArg1->m8->m0 == apArg1->m20->m28);
    }
    else
    {
        unsigned char result6 = TESPackage_FormMatchesPackageObjectType(apArg1->m8->m0, apArg1->m30->m0);
        apArg1->m28->m0 = result6;
    }
    unsigned char flags = apArg1->m18->m0->m2cf;
    if (!((unsigned char)(flags - 7) & 0xFD))
    {
        void* result7 = Actor_GetCurrentAmmo(apArg1->m10, apArg1->m0->m0);
        if (result7 == 0)
        {
            Actor_EquipAmmo(apArg1->m10, apArg1->m0->m0);
            void* result9 = Actor_GetCurrentAmmo(apArg1->m10, apArg1->m0->m0);
            if (result9 == 0)
            {
                apArg1->m28->m0 = 0;
                apArg1->m38->m0 = 1;
            }
        }
    }
    return apArg1->m28->m0 == 0;
}
}   // namespace ns_BGSProcedureUseWeapon_lambda_c90f35d1_operator_call

// @f4 0x1407126f0  shared/ai/BGSProcedureUseWeapon.cpp:1623
namespace ns_UnitTestBGSProcedureUseWeapon {
struct BSFixedString {
    const char* data;
};

struct Obj {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct Val {
    void** vtbl;
    Obj* GetObj() {
        typedef Obj* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct Entry {
    const char* key;
    Val* val;
    Entry* next;
};

extern "C" {
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes;
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const char* key, uint32_t seed);
}

struct Table {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    Entry* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    Entry* entries;

    Entry* Find(uint32_t h, const BSFixedString& key) {
        Entry* res = 0;
        if (entries) {
            Entry* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" Table* BSTSingletonImplicit_QInstance_IProcedure();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry() {
    Table* tbl = BSTSingletonImplicit_QInstance_IProcedure();
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes;
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, k.data, 0);
    Entry* found = tbl->Find(h, k);
    if (found && found->val) {
        Obj* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace ns_UnitTestBGSProcedureUseWeapon

// @f4 0x1407127b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureUseWeapon_lambda_56e7361f_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureUseWeapon_lambda_56e7361f_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureUseWeapon_lambda_56e7361f_operator_call

// @f4 0x140712830  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureUseWeapon_lambda_e27bd481_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureUseWeapon_lambda_e27bd481_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureUseWeapon_lambda_e27bd481_operator_call

// @f4 0x1407128e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureUseWeapon_lambda_b9c0aa90_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureUseWeapon_lambda_b9c0aa90_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureUseWeapon_lambda_b9c0aa90_operator_call

// @f4 0x140712900  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureUseWeapon_lambda_b9c0aa90_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureUseWeapon_lambda_b9c0aa90_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureUseWeapon_lambda_b9c0aa90_helper_func_cdecl

// @f4 0x140712950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureUseWeapon_lambda_48558cb6_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcedureUseWeapon_lambda_48558cb6_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureUseWeapon_lambda_48558cb6_operator_call

// @f4 0x1407129a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureUseWeapon_lambda_48558cb6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureUseWeapon_lambda_48558cb6_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureUseWeapon_lambda_48558cb6_helper_func_cdecl

// @f4 0x140712a20  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureUseWeapon_lambda_e8f67e45_operator_call {
// src: modding community (TESForm, formType at 0x1A)
struct TESForm
{
    uint64_t vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t BGSProcedureUseWeapon_lambda_e8f67e45_operator_call(const FormTypeFilter* filter, TESForm* const& arEquippedItem)
{
    if (arEquippedItem->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureUseWeapon_lambda_e8f67e45_operator_call

// @f4 0x140712a60  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureUseWeapon_lambda_6ced74c9_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureUseWeapon_lambda_6ced74c9_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureUseWeapon_lambda_6ced74c9_operator_call

// @f4 0x140712bc0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureUseWeapon_lambda_447064fa_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t BGSProcedureUseWeapon_lambda_447064fa_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_BGSProcedureUseWeapon_lambda_447064fa_operator_call

// @f4 0x140712c50  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_NiPointer_BGSAttackData {
struct Object;
struct Object2;
struct NiRefObject;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object2
{
    NiRefObject* m0;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object4
{
    void* m0;
    float m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_Add_NiPointer_BGSAttackData(Object* aP0, Object2* aP1, float apArg1)
{
    StackObj20 tmp;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    tmp.m8 = aP0;
    int result = BSTArrayBase_AddUninitialized(&aP0->m18, &tmp, aP0->m10, 0x10);
    if (result != -1)
    {
        NiRefObject* value4 = aP1->m0;
        if (value4 != 0)
        {
            _InterlockedIncrement((long*)&value4->m_uiRefCount);
        }
        Object4* sub = (Object4*)((uint8_t*)aP0->m8 + ((uint64_t)(uint32_t)result << 4));
        if (sub != 0)
        {
            sub->m0 = value4;
            if (value4 != 0)
            {
                _InterlockedIncrement((long*)&value4->m_uiRefCount);
            }
            sub->m8 = apArg1;
            sub->m0 = value4;
        }
        if (value4 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value4->m_uiRefCount);
            if (count0 == 0)
            {
                value4->DeleteThis();
            }
        }
    }
    if (aP1->m0 != 0)
    {
        NiRefObject* value7 = aP1->m0;
        if (_InterlockedDecrement((long*)&value7->m_uiRefCount) == 0)
        {
            value7->DeleteThis();
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Add_NiPointer_BGSAttackData

// @f4 0x140712d70  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_462fdddb {
struct Item
{
    uint8_t unknown000[0x18];
    uint64_t key;
    uint8_t unknown020[0x8];
};

struct List
{
    uint8_t unknown000[0x8];
    Item* items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct BSFixedString
{
    uint64_t key;
};

int Find_lambda_462fdddb(List* arArray, BSFixedString* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    for (uint32_t index = aiStartIndex; index < count; ++index)
    {
        if (result != -1)
            break;
        if (arArray->items[index].key == arValue->key)
            result = (int)index;
    }
    return result;
}
}   // namespace ns_Find_lambda_462fdddb

// @f4 0x140712dd0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6895fb16 {
// BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6895fb16: hands each item of an array whose object has the filter's type to BGSProcedureUseWeapon_lambda_c90f35d1_operator_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t BGSProcedureUseWeapon_lambda_c90f35d1_operator_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? BGSProcedureUseWeapon_lambda_c90f35d1_operator_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6895fb16(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6895fb16(TypeFilter& functor)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = functor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_6895fb16

// @f4 0x140712e70  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_186ccedc {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

class TESBoundObject;


struct Holder {
    Target* target;
    void* owner;
};

uint32_t GetObjectbyPackObjTypeFunctor_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->i_count;
        target->field_00 = record->pObj;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = GetObjectbyPackObjTypeFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_186ccedc(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_186ccedc

// @f4 0x140712f00  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_3d582481 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct LocalAIProcess;

struct TESForm {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem {
	TESForm* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray {
	EquippedItem* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(LocalAIProcess* thisPtr);
EquippedItemArray* __fastcall AIProcess_GetEquippedItemArray(LocalAIProcess* thisPtr);

BSContainer::ForEachResult __fastcall BGSProcedureUseWeapon_lambda_c90f35d1_operator_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor,
	EquippedItem* arItem);

BSContainer::ForEachResult __fastcall AIProcess_ForEachEquippedItem_lambda_3d582481(
	LocalAIProcess* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = BGSProcedureUseWeapon_lambda_c90f35d1_operator_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_3d582481

// @f4 0x140712ff0  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_c90f35d1 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_3d582481(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_c90f35d1(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_3d582481(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_c90f35d1

// @f4 0x140713100  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
class LockedKeyCollection;
class KeyTable;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl_lambda_4a9527d0(KeyTable* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = key;
    KeyTable* table = reinterpret_cast<KeyTable*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl_lambda_4a9527d0(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}

// @f4 0x140713140  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureUseWeapon {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_BGSProcedureUseWeapon[];
extern const void* const AutoRegisterCreator_vftable_BGSProcedureUseWeapon[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_IProcedure();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_BGSProcedureUseWeapon(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_BGSProcedureUseWeapon(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_BGSProcedureUseWeapon;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(BSTSingletonImplicit_QInstance_IProcedure()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_BGSProcedureUseWeapon;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureUseWeapon

// @f4 0x140713190  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureUseWeapon {
class BGSProcedureUseWeapon;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseWeapon, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IProcedure>* creator = this;
    BSTSingletonImplicit_QInstance_IProcedure()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureUseWeapon

// @f4 0x1407131e0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUseWeaponParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureUseWeaponParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray {
    ParamArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParameterArray {
    ParameterArray() { bPointerMode = false; }

    ParamArray ParametersA;  // 00
    bool                 bPointerMode;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray  params;  // 08
    uint32_t             uiFlags;   // 28
    uint64_t             pFlagOverrides;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUseWeaponParamTypes_ctor

// @f4 0x140713240  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_NiPointer_BGSAttackData_float_ctor {
// A BSScrapArray of 16-byte items: the allocator first, then the element count.
struct BSScrapArray16 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scrap array and reserves room for capacity items.
BSScrapArray16* BSScrapArray_BSTTuple_NiPointer_BGSAttackData_float_ctor(BSScrapArray16* array, uint32_t auiReserveSize) {
    array->allocator.heap = 0;
    array->allocator.data = 0;
    array->allocator.capacity = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, auiReserveSize, 16);
    return array;
}
}   // namespace ns_BSScrapArray_BSTTuple_NiPointer_BGSAttackData_float_ctor

// @f4 0x1407132b0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BGSAttackData {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

// Stand-in for the array base; its default constructor is BSTArrayBase_ctor (listed in BSTArray.h).
class ArrayBase_BSTArrayBase_ctor
{
public:
    ArrayBase_BSTArrayBase_ctor();

    uint32_t size;
};

void BSTArrayBase_InitialReserve(ArrayBase_BSTArrayBase_ctor* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

class ScrapArray : public BSScrapArrayAllocator
{
public:
    explicit ScrapArray(uint32_t initialCapacity);

    ArrayBase_BSTArrayBase_ctor base;   // 0x18
};

// Constructs an empty scrap array of 16-byte items with room for initialCapacity items.
ScrapArray::ScrapArray(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_ctor_BGSAttackData

// @f4 0x140713370  shared/ai/BGSProcedureUseWeapon.h:54
namespace ns_BGSProcedureUseWeapon_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureUseWeapon)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct ParameterArray
{
    ParameterArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : Parameters_bPointerMode(false)
    {
    }
    virtual ~BGSProcedureBase();

    ParameterArray unknown08;
    bool Parameters_bPointerMode;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureUseWeapon : public BGSProcedureBase
{
public:
    BGSProcedureUseWeapon();
};

BGSProcedureUseWeapon::BGSProcedureUseWeapon()
{
}
}   // namespace ns_BGSProcedureUseWeapon_ctor

// @f4 0x1407133c0  game/ai/AIProcess.h:288
namespace ns_EquippedItem_ctor_BGSProcedureUseWeapon {
// EquippedWeapon layout: two counted-pointer words at +0/+8, a qword at +0x10,
// an int at +0x18 and a qword at +0x20.
struct EquippedWeapon {
    TESForm* ptr00;
    TBO_InstanceData* ptr08;
    unsigned long long field10;
    volatile int field18;
    volatile unsigned long long field20;
};

extern void BGSObjectInstance_ctor_TESForm(EquippedWeapon* self, void* first, void* second);

// src: PC_PDB_2019 0x1407133c0
EquippedWeapon* EquippedItem_ctor_BGSProcedureUseWeapon(EquippedWeapon* self)
{
    BGSObjectInstance_ctor_TESForm(self, 0, 0);
    self->field10 = 0;
    self->field18 = -1;
    self->field20 = 0;
    return self;
}
}   // namespace ns_EquippedItem_ctor_BGSProcedureUseWeapon

// @f4 0x1407133f0
namespace ns_EquippedWeapon_ctor_BGSProcedureUseWeapon {
// Initialises the base object.  src: reasoned name
extern "C" void BGSObjectInstance_ctor_TESForm(void* aSelf, void* a2, void* a3);

// The object being constructed.  src: reasoned name
struct EquippedWeapon
{
    char pad000[0x10];
    void* pEquipSlot;          // 0x10
    int EquipIndex;            // 0x18
    char pad01C[0x04];
    void* spData;          // 0x20
};

// Constructs the object.  src: reasoned name
EquippedWeapon* EquippedWeapon_ctor_BGSProcedureUseWeapon(EquippedWeapon* self)
{
    BGSObjectInstance_ctor_TESForm(self, NULL, NULL);
    void** p10 = &self->pEquipSlot;
    *p10 = NULL;
    self->EquipIndex = -1;
    void** p20 = &self->spData;
    *p20 = NULL;
    return self;
}
}   // namespace ns_EquippedWeapon_ctor_BGSProcedureUseWeapon

// @f4 0x140713470  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSAttackData {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct NiRefObject {
    virtual void v0();
    virtual void Destroy();
    long m_uiRefCount;
};

struct Elem {
    NiRefObject* ptr;
    uint64_t extra;
};

void BSTArrayBase_dtor(BSTArrayBase*) throw();

struct ScrapArray {
    BSScrapArrayAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x18

    void BSTArray_dtor_BGSAttackData();
};

void ScrapArray::BSTArray_dtor_BGSAttackData()
{
    Elem* e = (Elem*)allocator.data;
    if (e) {
        uint32_t n = base.size;
        if (n != 0) {
            uint64_t i = n;
            do {
                NiRefObject* p = e->ptr;
                if (p) {
                    if (AtomicDecrement(&p->m_uiRefCount) == 0)
                        p->Destroy();
                }
                ++e;
                --i;
            } while (i != 0);
        }
        allocator.Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_BGSAttackData

// @f4 0x140713530
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_39 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void EquippedWeapon_dtor(uint64_t self)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    if (!(value131 == 0)) {
        const uint32_t atomicValue221 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue221 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface_1f*>(value131)->Invoke();
        }
    }
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value341 == 0)) {
        const uint32_t atomicValue431 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value));
        if (!(atomicValue431 != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<DispatchInterface_39*>(value341)->Invoke(1);
        }
    }
}

// @f4 0x140713580  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_EquippedItemData_operator_assign_BGSProcedureUseWeapon(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1407135c0
namespace ns_EquippedItem_operator_assign {



class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7c20
    BGSObjectInstance& operator=(const BGSObjectInstance&);

    uint8_t unknown000[0x10];
};

class EquippedItem
{
public:
    // src: PC_PDB_2019 0x1407135c0
    EquippedItem& operator=(const EquippedItem&);

    BGSObjectInstance Item;
    uint64_t pEquipSlot;
    uint32_t EquipIndex_uiIndex;
    uint8_t unknown01c[0x4];
    NiPointer<EquippedItemData> spData;
};


// src: PC_PDB_2019 0x1407135c0 (function name)
// src: PDB 1.10.155 (class names, member names, member types)
EquippedItem& EquippedItem::operator=(const EquippedItem& rhs)
{
    this->Item = rhs.Item;
    this->pEquipSlot = rhs.pEquipSlot;
    this->EquipIndex_uiIndex = rhs.EquipIndex_uiIndex;
    this->spData = rhs.spData;
    return *this;
}
}   // namespace ns_EquippedItem_operator_assign

// @f4 0x140713620
namespace ns_EquippedWeapon_operator_assign {



class BGSObjectInstance
{
public:
    // src: PC_PDB_2019 0x1402f7c20
    BGSObjectInstance& operator=(const BGSObjectInstance&);

    uint8_t unknown000[0x10];
};

class EquippedWeapon
{
public:
    // src: PC_PDB_2019 0x140713620
    EquippedWeapon& operator=(const EquippedWeapon&);

    BGSObjectInstance Item;
    uint64_t pEquipSlot;
    uint32_t EquipIndex_uiIndex;
    uint8_t unknown01c[0x4];
    NiPointer<EquippedItemData> spData;
};


// src: PC_PDB_2019 0x140713620 (function name)
// src: PDB 1.10.155 (class names, member names, member types)
EquippedWeapon& EquippedWeapon::operator=(const EquippedWeapon& rhs)
{
    this->Item = rhs.Item;
    this->pEquipSlot = rhs.pEquipSlot;
    this->EquipIndex_uiIndex = rhs.EquipIndex_uiIndex;
    this->spData = rhs.spData;
    return *this;
}
}   // namespace ns_EquippedWeapon_operator_assign

// @f4 0x1407136c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureUseWeapon {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureUseWeapon(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureUseWeapon

// @f4 0x140713710
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureUseWeapon {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureUseWeapon(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureUseWeapon

// @f4 0x140713760
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureUseWeaponParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureUseWeaponParamTypes(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureUseWeaponParamTypes

// @f4 0x1407137c0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureUseWeaponExecState {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureUseWeaponExecState(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureUseWeaponExecState

// @f4 0x140713810
namespace ns_BSTDerivedCreator_BGSProcedureUseWeapon_IProcedure_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Creator base for procedure factories.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_BGSProcedureUseWeapon_IProcedure_scalar_deleting_dtor(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<IProcedure>;
}   // namespace ns_BSTDerivedCreator_BGSProcedureUseWeapon_IProcedure_scalar_deleting_dtor

// @f4 0x140713860
namespace ns_BSTEventSink_WeaponFiredEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_WeaponFiredEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_WeaponFiredEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_WeaponFiredEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_WeaponFiredEvent_scalar_deleting_dtor

// @f4 0x1407138b0
namespace ns_BSTTuple_NiPointer_BGSAttackData_float_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct BGSAttackData {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct Holder {
    BGSAttackData* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* BSTTuple_NiPointer_BGSAttackData_float_scalar_deleting_dtor(Holder* holder, uint32_t flags)
{
    BGSAttackData* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
    }

    return holder;
}
}   // namespace ns_BSTTuple_NiPointer_BGSAttackData_float_scalar_deleting_dtor

// @f4 0x140713920
namespace ns_BGSProcedureUseWeapon_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureUseWeapon, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureUseWeapon
{
public:
	virtual ~BGSProcedureUseWeapon() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureUseWeapon_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureUseWeapon::BGSProcedureUseWeapon_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureUseWeapon::~BGSProcedureUseWeapon();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureUseWeapon_scalar_deleting_dtor

// @f4 0x140713980
namespace ns_BGSProcedureUseWeaponExecState_scalar_deleting_dtor {
struct BGSProcedureUseWeaponExecState;

struct BGSProcedureUseWeaponExecState
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IProcedureTreeExecState_vftable[];
extern unsigned char BSTEventSink_WeaponFiredEvent_vftable[];
extern unsigned char BGSProcedureUseWeaponExecState_vftable_BGSTypedItem[];
extern unsigned char BGSProcedureUseWeaponExecState_vftable_BSTEventSink[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* TESObjectWEAP_UnregisterWeaponFiredEvent(void*);
void* BGSProcedureUseWeaponExecState_RecycleChildren(BGSProcedureUseWeaponExecState*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureUseWeaponExecState_scalar_deleting_dtor(BGSProcedureUseWeaponExecState* apArg1, int apArg2)
{
    apArg1->m0 = BGSProcedureUseWeaponExecState_vftable_BGSTypedItem;
    apArg1->m8 = BGSProcedureUseWeaponExecState_vftable_BSTEventSink;
    BGSProcedureUseWeaponExecState_RecycleChildren(apArg1, apArg2);
    TESObjectWEAP_UnregisterWeaponFiredEvent(&apArg1->m8);
    apArg1->m8 = BSTEventSink_WeaponFiredEvent_vftable;
    apArg1->m0 = IProcedureTreeExecState_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSProcedureUseWeaponExecState_scalar_deleting_dtor

// @f4 0x140713a20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSAttackData {
struct BSTTupleNiPointerBGSAttackDataFloat;  // BSTTuple<NiPointer<BGSAttackData>,float>
class ScrapHeap;

// BSTArray<BSTTuple<NiPointer<BGSAttackData>,float>, BSScrapArrayAllocator>
struct BSTTupleNiPointerBGSAttackDataFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleNiPointerBGSAttackDataFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<NiPointer<BGSAttackData>,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSAttackData

// @f4 0x140713a60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BGSAttackData {



// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x140713a60
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool abFreeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (abFreeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::Clear(bool);
}   // namespace ns_BSTArray_Clear_BGSAttackData

// @f4 0x140713b80  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureUseWeapon_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x140713ba0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BGSAttackData {
extern "C" long _InterlockedDecrement(long volatile* value);



template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>
    : public BSScrapArrayAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x140713ba0
void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<NiPointer<BGSAttackData>, float> Item;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        item[i].~Item();
}
}   // namespace ns_BSTArray_DestructItems_BGSAttackData

// @f4 0x140713bf0  game/ai/AIProcess.h:1386
namespace ns_AIProcess_GetEquippedWeapon {
// src: PC_PDB_2019 0x140713bf0
// AIProcess::GetEquippedWeapon (Shared/AI/BGSProcedureUseWeapon.cpp): the item equipped at the index when it is a
// weapon; otherwise the result is reset to an empty item and false is returned.

class TBO_InstanceData;

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    enum FormType
    {
        kWEAP = 0x2b
    };

    char pad00[0x1a];
    unsigned char formType;    // 1a
};

// src: PC_PDB_2019 (TBO_InstanceData, intrusively ref-counted)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long iRefCount;   // 08
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData) {
            long count = _InterlockedDecrement(&pData->iRefCount);
            if (count == 0)
                delete pData;
        }
    }

    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);

    TESForm* pObject;                   // 00
    TBO_InstanceData* spInstanceData;   // 08
};


// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0xffffffff) {}

    unsigned int uiIndex;
};

// src: PC_PDB_2019 (EquippedItemData, intrusively ref-counted, reduced)
class EquippedItemData
{
public:
    virtual ~EquippedItemData();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        long count = _InterlockedDecrement(&uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject)
            pObject->DecRef();
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOld = pObject;
        if (pOld != arOther.pObject) {
            T* pNew = arOther.pObject;
            if (pNew)
                pNew->IncRef();
            pObject = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }

    T* pObject;
};

// src: PC_PDB_2019 (EquippedItem)
class EquippedItem
{
public:
    EquippedItem() : kItem(0, 0), pEquipSlot(0) {}

    BGSObjectInstance kItem;                    // 00
    const BGSEquipSlot* pEquipSlot;             // 10
    BGSEquipIndex kEquipIndex;                  // 18
    BSTSmartPointer<EquippedItemData> spData;   // 20
};

// src: PC_PDB_2019 (EquippedWeapon)
class EquippedWeapon : public EquippedItem
{
};

// src: PC_PDB_2019 (AIProcess, reduced)
class AIProcess
{
public:
    bool GetEquippedItem(BGSEquipIndex aEquipIndex, EquippedItem& arItem) const;
    bool GetEquippedWeapon(BGSEquipIndex aEquipIndex, EquippedWeapon& arWeapon) const;
};

bool AIProcess::GetEquippedWeapon(BGSEquipIndex aEquipIndex, EquippedWeapon& arWeapon) const throw()
{
    bool bResult = GetEquippedItem(aEquipIndex, arWeapon) && arWeapon.kItem.pObject->formType == TESForm::kWEAP;
    if (!bResult)
        arWeapon = EquippedWeapon();
    return bResult;
}
}   // namespace ns_AIProcess_GetEquippedWeapon

// @f4 0x140713ce0  shared/ai/BGSProcedure.h:354
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b kProcedureUseWeaponParamTypes_0_bRequired[];

unsigned char BGSProcedureTyped_GetParamRequired_kProcedureUseWeaponParamTypes(void* apThis, unsigned int auiIndex)
{
	return kProcedureUseWeaponParamTypes_0_bRequired[auiIndex].ucValue;
}

// @f4 0x140713d00  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BGSAttackData {
// BSTArray_InitialReserve_BGSAttackData: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_BGSAttackData(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_InitialReserve_BGSAttackData(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_InitialReserve_BGSAttackData

// @f4 0x140713d40  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BGSAttackData {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_MoveItems_NiPointer(char* apThis, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, aiDestIndex, aiSrcIndex, aiCount, 0x10);
}
}   // namespace ns_BSTArray_MoveItems_BGSAttackData

// @f4 0x140713d70  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureUseWeaponParamTypes {

extern const BGSProcedureParamInfo kProcedureUseWeaponParamTypes_2[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* BGSProcedureTyped_QExpectedParamName_kProcedureUseWeaponParamTypes(const void* object, uint32_t iparamIndex)
{
    return kProcedureUseWeaponParamTypes_2[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureUseWeaponParamTypes

// @f4 0x140713d90  shared/ai/BGSProcedure.h:336
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureUseWeaponParamTypes {
extern "C" char kProcedureUseWeaponParamTypes_0_pTypeCheck[];

void* BGSProcedureTyped_QExpectedParamType_kProcedureUseWeaponParamTypes(void* self, unsigned iparamIndex) { return *(void**)(kProcedureUseWeaponParamTypes_0_pTypeCheck + (unsigned __int64)iparamIndex * 24); }
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureUseWeaponParamTypes

// @f4 0x140713db0  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureUseWeaponParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureUseWeaponParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureUseWeaponParamTypes_0_pTypeCheck.
// src: reasoned (name unknown)
class IPackageDataTypeCheck {
public:
    virtual void Unk00();
    virtual void GetTypeName();  // 08
};

struct Entry {
    IPackageDataTypeCheck* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry kProcedureUseWeaponParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureUseWeaponParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureUseWeaponParamTypes(uint32_t iparamIndex)
{
    kProcedureUseWeaponParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureUseWeaponParamTypes

// @f4 0x140713dd0  game/ai/ActorState.h:141
bool ActorState_QGunLowered(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0xc);
    return (((value1 >> 14) & 15) - 1) <= 2;
}

// @f4 0x140713df0  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUseWeaponParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureUseWeaponParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUseWeaponParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUseWeaponParamTypes_QType

// @f4 0x140713e00  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_QType_BGSProcedureUseWeaponExecState {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState;

class BGSProcedureUseWeaponExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureUseWeaponExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState;
}
}   // namespace ns_BGSTypedItem_QType_BGSProcedureUseWeaponExecState

// @f4 0x140713e10  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUseWeaponParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureUseWeaponParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUseWeaponParamTypes_QTypeS

// @f4 0x140713e20  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BGSAttackData {
extern "C" long _InterlockedDecrement(long volatile* value);



template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>
    : public BSScrapArrayAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140713e20
void BSTArray<BSTTuple<NiPointer<BGSAttackData>, float>, BSScrapArrayAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef BSTTuple<NiPointer<BGSAttackData>, float> Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BGSAttackData

// @f4 0x142a61220  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseWeapon {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseWeapon();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseWeapon() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureUseWeapon

// @f4 0x142a61250  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureUseWeapon()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a61260  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseWeapon {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseWeapon();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseWeapon()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseWeapon

// @f4 0x142a61270  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseWeapon();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseWeapon()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseWeapon);
}

// @f4 0x142a61280  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseWeapon {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseWeapon();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseWeapon()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseWeapon

// @f4 0x142a61290  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseWeapon {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseWeapon();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseWeapon()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseWeapon

// @f4 0x142a612a0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseWeapon {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseWeapon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseWeapon()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseWeapon

// @f4 0x142a612c0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureUseWeapon {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureUseWeapon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureUseWeapon()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureUseWeapon

// @f4 0x142a612e0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes_BGSProcedureUseWeapon {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes_BGSProcedureUseWeapon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes_BGSProcedureUseWeapon()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes_BGSProcedureUseWeapon

// @f4 0x142a61300  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseWeapon {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseWeapon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseWeapon()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseWeapon

// @f4 0x142a61320  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureUseWeapon {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTravelExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureUseWeapon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureUseWeapon()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTravelExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureUseWeapon

// @f4 0x142a61340  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseWeapon {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseWeapon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseWeapon()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseWeapon

// @f4 0x142a61360  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon

// @f4 0x142a61380  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseWeapon {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseWeapon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseWeapon()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseWeapon

// @f4 0x142a613a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon

// @f4 0x142a613c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseWeapon {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseWeapon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseWeapon()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseWeapon

// @f4 0x142a613e0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseWeapon {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseWeapon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseWeapon()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseWeapon

// @f4 0x142a61400  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseWeapon {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseWeapon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseWeapon()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseWeapon

// @f4 0x142a61420  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon

// @f4 0x142a61440  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseWeapon {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseWeapon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseWeapon()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseWeapon

// @f4 0x142a61460  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState_BGSProcedureUseWeapon {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState_BGSProcedureUseWeapon();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState_BGSProcedureUseWeapon()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState_BGSProcedureUseWeapon);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState_BGSProcedureUseWeapon

// @f4 0x142a61480  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureUseWeapon {
extern float DEG_1_BGSProcedureUseWeapon;
extern float DEG_15_BGSProcedureUseWeapon;

// Derives one global setting from another at startup.
void init_DEG_15_BGSProcedureUseWeapon()
{
    DEG_15_BGSProcedureUseWeapon = DEG_1_BGSProcedureUseWeapon * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSProcedureUseWeapon

// @f4 0x142a614a0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureUseWeapon {
extern float DEG_TO_RAD_BGSProcedureUseWeapon;
extern float DEG_1_BGSProcedureUseWeapon;

void init_DEG_1_BGSProcedureUseWeapon()
{
    DEG_1_BGSProcedureUseWeapon = DEG_TO_RAD_BGSProcedureUseWeapon;
}
}   // namespace ns_init_DEG_1_BGSProcedureUseWeapon

// @f4 0x142a614c0  bscore/bscoremath.h:52
namespace ns_init_DEG_90_BGSProcedureUseWeapon {
extern float DEG_1_BGSProcedureUseWeapon;
extern float DEG_90_BGSProcedureUseWeapon;

// Derives one global setting from another at startup.
void init_DEG_90_BGSProcedureUseWeapon()
{
    DEG_90_BGSProcedureUseWeapon = DEG_1_BGSProcedureUseWeapon * 90.0f;
}
}   // namespace ns_init_DEG_90_BGSProcedureUseWeapon

// @f4 0x142a614e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureUseWeapon[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureUseWeapon()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureUseWeapon, 0);
}

// @f4 0x142a614f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureUseWeapon {
extern float fHk2BSScaleSC_BGSProcedureUseWeapon;
extern float fBS2HkScaleSC_BGSProcedureUseWeapon;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSProcedureUseWeapon()
{
    fBS2HkScaleSC_BGSProcedureUseWeapon = 1.0f / fHk2BSScaleSC_BGSProcedureUseWeapon;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureUseWeapon

// @f4 0x142a61510  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureUseWeapon {
extern float DEG_15_BGSProcedureUseWeapon;
extern float fMaxAngleToConsiderForwardC_BGSProcedureUseWeapon;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureUseWeapon()
{
    fMaxAngleToConsiderForwardC_BGSProcedureUseWeapon = DEG_15_BGSProcedureUseWeapon;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureUseWeapon

// @f4 0x142a61530  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureUseWeapon {
extern float DEG_15_BGSProcedureUseWeapon;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureUseWeapon;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureUseWeapon()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureUseWeapon = DEG_15_BGSProcedureUseWeapon;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureUseWeapon

// @f4 0x142a61550  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureUseWeapon {
extern float DEG_1_BGSProcedureUseWeapon;
extern float fSmallAngleS_BGSProcedureUseWeapon;

void init_Movement_Constants_fSmallAngleS_BGSProcedureUseWeapon()
{
    fSmallAngleS_BGSProcedureUseWeapon = DEG_1_BGSProcedureUseWeapon;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureUseWeapon

// @f4 0x142a61570  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureUseWeapon {
extern float DEG_1_BGSProcedureUseWeapon;
extern float fSmallAngleSpeedS_BGSProcedureUseWeapon;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureUseWeapon()
{
    fSmallAngleSpeedS_BGSProcedureUseWeapon = DEG_1_BGSProcedureUseWeapon;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureUseWeapon

// @f4 0x142a61590  shared/ai/BGSProcedureUseWeapon.cpp:103
namespace ns_init_kProcedureUseWeaponParamTypes {
// Fills the parameter table of a package procedure (Weapon, Target, AlwaysHit, ...): each entry pairs a
// parameter name with the shared type check for its data type (a function-local static, constructed
// once and destroyed at exit).

// The type check of one package data type (BGSPackageDataTypeCheck<T>).  src: RTTI
struct PackageDataTypeCheck
{
    const void* vtable;
};

// One parameter of the table.
struct PackageDataParam
{
    const char* name;                    // 0x00
    PackageDataTypeCheck* typeCheck;     // 0x08
    bool unk10;                          // 0x10
};

extern const char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;   // BGSPackageDataTypeCheck<IAITarget> vtable  src: RTTI
extern PackageDataTypeCheck BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();
extern const char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;   // BGSPackageDataTypeCheck<BGSPackageDataBool> vtable  src: RTTI
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();
extern const char BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;   // BGSPackageDataTypeCheck<BGSPackageDataFloat> vtable  src: RTTI
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat();
extern const char BGSPackageDataTypeCheck_vftable_BGSPackageDataTargetSelector;   // BGSPackageDataTypeCheck<BGSPackageDataTargetSelector> vtable  src: RTTI
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector;
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector();
extern const char BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_vftable;   // BGSPackageDataTypeCheck<BGSPackageDataInt> vtable  src: RTTI
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt;
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt();
extern const char BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;   // BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle> vtable  src: RTTI
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();
extern PackageDataParam kProcedureUseWeaponParamTypes_2[20];

int atexit_atonexit(void (*function)());

void init_kProcedureUseWeaponParamTypes()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation.vtable = &BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureUseWeaponParamTypes_2[0].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureUseWeaponParamTypes_2[0].unk10 = false;
    kProcedureUseWeaponParamTypes_2[1].name = "Weapon";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector.vtable = &BGSPackageDataTypeCheck_vftable_BGSPackageDataTargetSelector;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector);
    }
    kProcedureUseWeaponParamTypes_2[1].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
    kProcedureUseWeaponParamTypes_2[1].unk10 = true;
    kProcedureUseWeaponParamTypes_2[2].name = "Target";
    if (!(BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef |= 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance.vtable = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureUseWeaponParamTypes_2[2].typeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    kProcedureUseWeaponParamTypes_2[2].unk10 = true;
    kProcedureUseWeaponParamTypes_2[3].name = "AlwaysHit";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.vtable = &BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureUseWeaponParamTypes_2[3].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureUseWeaponParamTypes_2[3].unk10 = true;
    kProcedureUseWeaponParamTypes_2[4].name = "DoHeadtracking";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.vtable = &BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureUseWeaponParamTypes_2[4].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureUseWeaponParamTypes_2[4].unk10 = false;
    kProcedureUseWeaponParamTypes_2[5].name = "VolleyFire";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.vtable = &BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureUseWeaponParamTypes_2[5].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureUseWeaponParamTypes_2[5].unk10 = true;
    kProcedureUseWeaponParamTypes_2[6].name = "CrouchReload";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.vtable = &BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureUseWeaponParamTypes_2[6].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureUseWeaponParamTypes_2[6].unk10 = true;
    kProcedureUseWeaponParamTypes_2[7].name = "DoNoDamage";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.vtable = &BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureUseWeaponParamTypes_2[7].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureUseWeaponParamTypes_2[7].unk10 = true;
    kProcedureUseWeaponParamTypes_2[8].name = "HoldWhenBlocked";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.vtable = &BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureUseWeaponParamTypes_2[8].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureUseWeaponParamTypes_2[8].unk10 = true;
    kProcedureUseWeaponParamTypes_2[9].name = "VolleyWaitMin";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureUseWeaponParamTypes_2[9].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureUseWeaponParamTypes_2[9].unk10 = true;
    kProcedureUseWeaponParamTypes_2[10].name = "VolleyWaitMax";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureUseWeaponParamTypes_2[10].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureUseWeaponParamTypes_2[10].unk10 = true;
    kProcedureUseWeaponParamTypes_2[11].name = "VolleysToFire";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataInt.vtable = &BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt);
    }
    kProcedureUseWeaponParamTypes_2[11].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
    kProcedureUseWeaponParamTypes_2[11].unk10 = true;
    kProcedureUseWeaponParamTypes_2[12].name = "VolleyShotsMin";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataInt.vtable = &BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt);
    }
    kProcedureUseWeaponParamTypes_2[12].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
    kProcedureUseWeaponParamTypes_2[12].unk10 = true;
    kProcedureUseWeaponParamTypes_2[13].name = "VolleyShotsMax";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataInt.vtable = &BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt);
    }
    kProcedureUseWeaponParamTypes_2[13].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
    kProcedureUseWeaponParamTypes_2[13].unk10 = true;
    kProcedureUseWeaponParamTypes_2[14].name = "AllowCombatStart";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.vtable = &BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureUseWeaponParamTypes_2[14].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureUseWeaponParamTypes_2[14].unk10 = false;
    kProcedureUseWeaponParamTypes_2[15].name = "AimWithoutFiring";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.vtable = &BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureUseWeaponParamTypes_2[15].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureUseWeaponParamTypes_2[15].unk10 = false;
    kProcedureUseWeaponParamTypes_2[16].name = "Stationary";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.vtable = &BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureUseWeaponParamTypes_2[16].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureUseWeaponParamTypes_2[16].unk10 = false;
    kProcedureUseWeaponParamTypes_2[17].name = "BlockPercent";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureUseWeaponParamTypes_2[17].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureUseWeaponParamTypes_2[17].unk10 = false;
    kProcedureUseWeaponParamTypes_2[18].name = "PowerAttackPercent";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureUseWeaponParamTypes_2[18].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureUseWeaponParamTypes_2[18].unk10 = false;
    kProcedureUseWeaponParamTypes_2[19].name = "BodyLocation";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataInt.vtable = &BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt);
    }
    kProcedureUseWeaponParamTypes_2[19].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
    kProcedureUseWeaponParamTypes_2[19].unk10 = false;
}
}   // namespace ns_init_kProcedureUseWeaponParamTypes

// @f4 0x142a61b50  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureUseWeapon {
extern float fBS2HkScaleSC_BGSProcedureUseWeapon;
extern float vBS2HkScaleSC_BGSProcedureUseWeapon;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureUseWeapon;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureUseWeapon;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSProcedureUseWeapon()
{
    vBS2HkScaleSC_BGSProcedureUseWeapon = fBS2HkScaleSC_BGSProcedureUseWeapon;
    vBS2HkScaleSC_m128_f32_1_BGSProcedureUseWeapon = fBS2HkScaleSC_BGSProcedureUseWeapon;
    vBS2HkScaleSC_m128_f32_2_BGSProcedureUseWeapon = fBS2HkScaleSC_BGSProcedureUseWeapon;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureUseWeapon

// @f4 0x142a61b80  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureUseWeapon {
extern float fHk2BSScaleSC_BGSProcedureUseWeapon;
extern float vHk2BSScaleSC_BGSProcedureUseWeapon;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureUseWeapon;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureUseWeapon;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSProcedureUseWeapon()
{
    vHk2BSScaleSC_BGSProcedureUseWeapon = fHk2BSScaleSC_BGSProcedureUseWeapon;
    vHk2BSScaleSC_m128_f32_1_BGSProcedureUseWeapon = fHk2BSScaleSC_BGSProcedureUseWeapon;
    vHk2BSScaleSC_m128_f32_2_BGSProcedureUseWeapon = fHk2BSScaleSC_BGSProcedureUseWeapon;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureUseWeapon

// @f4 0x142bbc210
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bbc270
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseWeapon {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseWeapon()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureUseWeapon

// @f4 0x142bbc280
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseWeapon {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseWeapon()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureUseWeapon

// @f4 0x142bbc290
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureUseWeapon()
{
}

// @f4 0x142bbc2a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseWeapon {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseWeapon()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureUseWeapon

// @f4 0x142bbc2b0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseWeapon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseWeapon() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureUseWeapon

// @f4 0x142bbc2c0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureUseWeapon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureUseWeapon() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSProcedureUseWeapon

// @f4 0x142bbc2d0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes_BGSProcedureUseWeapon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes_BGSProcedureUseWeapon() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes_BGSProcedureUseWeapon

// @f4 0x142bbc2e0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseWeapon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseWeapon() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureUseWeapon

// @f4 0x142bbc2f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureUseWeapon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTravelExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureUseWeapon() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTravelExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSProcedureUseWeapon

// @f4 0x142bbc300
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseWeapon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseWeapon() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureUseWeapon

// @f4 0x142bbc310
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon

// @f4 0x142bbc320
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseWeapon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseWeapon() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureUseWeapon

// @f4 0x142bbc330
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon

// @f4 0x142bbc340
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseWeapon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseWeapon() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureUseWeapon

// @f4 0x142bbc350
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseWeapon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseWeapon() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureUseWeapon

// @f4 0x142bbc360
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseWeapon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseWeapon() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureUseWeapon

// @f4 0x142bbc370
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureUseWeapon

// @f4 0x142bbc380
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseWeapon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseWeapon() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureUseWeapon

// @f4 0x142bbc390
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState_BGSProcedureUseWeapon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState_BGSProcedureUseWeapon() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState_BGSProcedureUseWeapon

// @f4 0x142bbc3a0
namespace ns_atexit_BGSProcedureUseWeapon_InitSDM_autoRegBGSProcedureUseWeapon {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureUseWeapon;

void atexit_BGSProcedureUseWeapon_InitSDM_autoRegBGSProcedureUseWeapon()
{
    autoRegBGSProcedureUseWeapon = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureUseWeapon_InitSDM_autoRegBGSProcedureUseWeapon
