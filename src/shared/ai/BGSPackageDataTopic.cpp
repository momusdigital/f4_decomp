// Functions of shared/ai/BGSPackageDataTopic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "shared/BSTDerivedCreator.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/IPackageData.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "MemoryManager.h"
#include "shared/IBSTCreator.h"
#include "types/BGSTopicSubtypeUnion.h"
#include "types/BGSPackageDataTopic.h"

// @f4 0x1406b2350  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSPackageDataTopic_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1406b2370  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSPackageDataTopic_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSPackageDataTopic_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1406b23b0  shared/ai/BGSPackageDataTopic.cpp:46
extern "C" void* BGSPackageDataTopic_RTTI_Type_Descriptor;
extern "C" void* IPackageData_RTTI_Type_Descriptor;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flag);
extern "C" void BGSTopicSubtypeUnion_Copy(void* dst, void* src);

extern "C" void BGSPackageDataTopic_Copy(void* self, void* obj)
{
    void* result = RTDynamicCast(obj, nullptr, &IPackageData_RTTI_Type_Descriptor, &BGSPackageDataTopic_RTTI_Type_Descriptor, 0);
    if (result != nullptr) {
        BGSTopicSubtypeUnion_Copy(reinterpret_cast<uint8_t*>(self) + 0x10, reinterpret_cast<uint8_t*>(result) + 0x10);
    }
}

// @f4 0x1406b2400  shared/ai/BGSPackageDataTopic.cpp:57
namespace ns_BGSPackageDataTopic_Compare {
// src: PC_PDB_2019 (BSFixedString: one pool entry pointer; equal when the entries match, the low two bits aside)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRhs) const { return (((uintptr_t)pData ^ (uintptr_t)arRhs.pData) & ~(uintptr_t)3) == 0; }

    void* pData;
};


// src: PC_PDB_2019 (BGSNamedPackageData<T>: the name at 0x8)
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual bool Compare(const IPackageData* apCompare) const
    {
        const BGSNamedPackageData* pNamed = dynamic_cast<const BGSNamedPackageData*>(apCompare);
        if (pNamed && pNamed->sName == sName)
            return false;
        return true;
    }

    BSFixedString sName;
};


// src: PC_PDB_2019 (BGSPackageDataTopic: Data at 0x10, 24 bytes)
class BGSPackageDataTopic : public BGSNamedPackageData<IPackageData>
{
public:
    virtual bool Compare(const IPackageData* apCompare) const;

    BGSTopicSubtypeUnion Data;
};

// Whether the other package data differs from this one (in name, type or topic).
// src: PC_PDB_2019 0x1406b2400
bool BGSPackageDataTopic::Compare(const IPackageData* apCompare) const
{
    const bool bNameDiffers = BGSNamedPackageData<IPackageData>::Compare(apCompare);
    bool bDiffers = bNameDiffers;
    if (!bNameDiffers)
    {
        const BGSPackageDataTopic* pOther = dynamic_cast<const BGSPackageDataTopic*>(apCompare);
        bDiffers = pOther == 0;
        if (pOther)
            bDiffers = Data.Compare(&pOther->Data);
    }
    return bDiffers;
}
}   // namespace ns_BGSPackageDataTopic_Compare

// @f4 0x1406b24b0  shared/ai/BGSPackageDataTopic.cpp:73
namespace ns_BGSPackageDataTopic_Validate {
// Looks up the topic's package data.  src: traced callee
extern "C" void* BGSTopicSubtypeUnion_QTopicSpecific(void* pField);

// The topic package data object.  src: RTTI (BGSPackageDataTopic)
struct BGSPackageDataTopic {
    uint8_t m_pad00[0x10];
    int32_t m_iField10;   // +0x10
    int32_t m_iField14;   // +0x14
};

// Tells whether the topic is valid.  src: RTTI (BGSPackageDataTopic,
// virtual function slot 5)
//
// The goto form makes cl lay out the false block before the shared true
// block, which is the game's order.
bool BGSPackageDataTopic_Validate(BGSPackageDataTopic* self)
{
    int32_t* pField = &self->m_iField10;

    if (BGSTopicSubtypeUnion_QTopicSpecific(pField))
        goto true_;
    if (pField[0] != 1)
        goto false_;
    if (pField[1] < 0x7d)
        goto true_;

false_:
    return false;
true_:
    return true;
}
}   // namespace ns_BGSPackageDataTopic_Validate

// @f4 0x1406b24f0  shared/ai/BGSPackageDataTopic.cpp:161
namespace ns_BGSPackageDataTopic_GetTopicInfo {
struct BGSPackageDataTopic;

struct BGSPackageDataTopic
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    void GetTopicInfo();
};

void BGSTopicSubtypeUnion_GetTopicInfo(void*);

void BGSPackageDataTopic::GetTopicInfo()
{
    BGSTopicSubtypeUnion_GetTopicInfo(&m10);
}
}   // namespace ns_BGSPackageDataTopic_GetTopicInfo

// @f4 0x1406b2500  shared/ai/BGSPackageDataTopic.cpp:145
namespace ns_BGSPackageDataTopic_InitItem {
struct BGSPackageDataTopic;

struct BGSPackageDataTopic
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BGSTopicSubtypeUnion_InitItem(void*);

void BGSPackageDataTopic_InitItem(BGSPackageDataTopic* apArg1)
{
    BGSTopicSubtypeUnion_InitItem(&apArg1->m10);
}
}   // namespace ns_BGSPackageDataTopic_InitItem

// @f4 0x1406b2510  shared/ai/BGSPackageDataTopic.cpp:118
uint64_t BGSNamedPackageData_IPackageData_Load();
uint64_t TESFile_GetTESChunk(uint64_t);
uint64_t BGSTopicSubtypeUnion_Load(uint64_t, uint64_t);
uint64_t TESFile_NextChunk(uint64_t);
uint64_t TESFile_GetChunkData_uint(uint64_t, uint64_t, uint32_t);
uint64_t BGSTopicSubtypeUnion_SetTopic(uint64_t, uint32_t);

uint64_t BGSPackageDataTopic_Load(uint64_t self, uint64_t apFile)
{
    uint32_t outputValue1;
    BGSNamedPackageData_IPackageData_Load();
    const uint64_t callResult2 = TESFile_GetTESChunk(apFile);
    if (!(static_cast<uint32_t>(callResult2) != 0x43495054)) {
        outputValue1 = 0;
        const uint64_t callResult3 = TESFile_GetChunkData_uint(apFile, reinterpret_cast<uintptr_t>(&outputValue1), 4);
        const uint64_t callResult4 = TESFile_NextChunk(apFile);
        const uint32_t value6 = outputValue1;
        const uint64_t callResult5 = BGSTopicSubtypeUnion_SetTopic(self + 0x10, value6);
        return callResult5;
    }
    if (!(static_cast<uint32_t>(callResult2) != 0x4f544450)) {
        const uint64_t callResult3 = BGSTopicSubtypeUnion_Load(self + 0x10, apFile);
        const uint64_t callResult4 = TESFile_NextChunk(apFile);
        return callResult4;
    }
    return callResult2;
}

// @f4 0x1406b25a0  shared/ai/BGSPackageDataTopic.cpp:151
namespace ns_BGSPackageDataTopic_GetDescription {
struct BGSPackageDataTopic;

struct BGSPackageDataTopic
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BGSTopicSubtypeUnion_GetDescription(void*);

void BGSPackageDataTopic_GetDescription(BGSPackageDataTopic* apArg1)
{
    BGSTopicSubtypeUnion_GetDescription(&apArg1->m10);
}
}   // namespace ns_BGSPackageDataTopic_GetDescription

// @f4 0x1406b25b0  shared/ai/BGSPackageDataTopic.cpp:35
namespace ns_BGSPackageDataTopic_InitSDM {

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

struct PackageDataFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_char( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_operator_assign_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_uint64( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(
    PackageDataFactoryTable* table,
    void*                    entries,
    uint32_t                 hash,
    const BSFixedString*     key,
    void* const*             value,
    bool*                    existingOut );
extern "C" void BSTScatterTableBase_Rehash_IPackageData( PackageDataFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_2( this, BSFixedString_ctor_char( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct PackageDataFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t                headerWord00;
    PackageDataFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IPackageData, 256> PackageDataFactoryManager;
typedef BSTDerivedCreator<BGSPackageDataTopic, IPackageData>      PackageDataTopicCreator;

extern "C" PackageDataFactoryManager* BSTSingletonImplicit_QInstance_IPackageData();

extern "C" BSFixedString BGSPackageDataTopic_Type;
extern "C" uint64_t      autoRegBGSPackageDataTopic;
extern "C" uint32_t      S2_BGSPackageDataTopic;
extern "C" void          atexit_BGSPackageDataTopic_InitSDM_autoRegBGSPackageDataTopic();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IPackageData>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterPackageDataTopicFactory() // src: RTTI
{
    BGSPackageDataTopic_Type.Assign( "Topic" );

    if ( ( S2_BGSPackageDataTopic & 1 ) == 0 )
    {
        S2_BGSPackageDataTopic |= 1;
        void* self = new ( &autoRegBGSPackageDataTopic )
            AutoRegisterFactory<PackageDataTopicCreator, PackageDataFactoryManager>();
        PackageDataFactoryTable* table = &BSTSingletonImplicit_QInstance_IPackageData()->table;
        uint32_t                 crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSPackageDataTopic_Type.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData( table, table->entries, hash, &BGSPackageDataTopic_Type, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IPackageData( table );
        }
        new ( &autoRegBGSPackageDataTopic ) AutoRegisterCreator<BGSPackageDataTopic, PackageDataFactoryManager>();
        atexit_atonexit( &atexit_BGSPackageDataTopic_InitSDM_autoRegBGSPackageDataTopic );
    }
}
}   // namespace ns_BGSPackageDataTopic_InitSDM

// @f4 0x1406b27c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSPackageDataTopic_lambda_56e1480b_operator_call {
struct ItemQueueOwner {
    uint8_t unk000[0x200];
    uint8_t queue[0x10]; // 200
};

extern ItemQueueOwner* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, void* item, uint32_t flags);

// Visitor that queues each visited item with a fixed flag value.
struct QueueItemVisitor {
    bool Visit(void* const* item);

    uint32_t flags; // 00
};

// src: reasoned name (queues one visited item; returns false so the visit continues)
bool QueueItemVisitor::Visit(void* const* aHandle)
{
    if (*aHandle)
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->queue, *aHandle, flags);
    return false;
}
}   // namespace ns_BGSPackageDataTopic_lambda_56e1480b_operator_call

// @f4 0x1406b2840  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSPackageDataTopic_lambda_3697b6e7_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSPackageDataTopic_lambda_3697b6e7_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSPackageDataTopic_lambda_3697b6e7_operator_call

// @f4 0x1406b28d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPackageDataTopic_lambda_36f35599_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSPackageDataTopic_lambda_36f35599_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSPackageDataTopic_lambda_36f35599_operator_call

// @f4 0x1406b2920  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSPackageDataTopic_lambda_36f35599_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1406b29a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPackageDataTopic_lambda_3193af7c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSPackageDataTopic_lambda_3193af7c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSPackageDataTopic_lambda_3193af7c_operator_call

// @f4 0x1406b29c0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSPackageDataTopic_lambda_3193af7c_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1406b29f0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSPackageDataTopic {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataTopic;
// vtable of AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterCreator_vftable_BGSPackageDataTopic;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataTopic(const void** creator, const BSFixedString& arIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataTopic;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, arIdentifier, &self);
    *creator = &AutoRegisterCreator_vftable_BGSPackageDataTopic;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageDataTopic

// @f4 0x1406b2a40  bssystem/bstfactory.h:205
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataTopic;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataTopic(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataTopic;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, key, &self);
    return creator;
}

// @f4 0x1406b2aa0
namespace ns_BGSPackageDataTopic_ctor {
extern "C" void BSFixedString_ctor(void* member);
extern "C" void BGSTopicSubtypeUnion_ctor(void* member);

// The base and derived class virtual tables.  src: RTTI (class key)
extern "C" uint8_t BGSNamedPackageData_IPackageData_vftable[];
extern "C" uint8_t BGSPackageDataTopic_vftable[];

// An eight-byte payload that also exposes its address for the null test.  src: reasoned name
union Payload8 {
    uint64_t value;
    char bytes[8];
};

// The package data base: vtable first, then the eight-byte payload.  src: reasoned name
struct PackageDataBase {
    void* vtable;    // 0x00
    Payload8 payload;  // 0x08
    char field10[1]; // 0x10
};

// Initializes the base payload and the derived state.  src: reasoned name
PackageDataBase* PackageDataTopic_Init(PackageDataBase* self)
{
    *(void**)self = BGSNamedPackageData_IPackageData_vftable;
    self->payload.value = 1;

    char* payload = self->payload.bytes;
    if (payload != NULL)
        BSFixedString_ctor(payload);

    *(void**)self = BGSPackageDataTopic_vftable;
    BGSTopicSubtypeUnion_ctor(self->field10);
    return self;
}
}   // namespace ns_BGSPackageDataTopic_ctor

// @f4 0x1406b2b20
namespace ns_BGSPackageDataTopic_dtor {
extern "C" void BGSTopicSubtypeUnion_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* BGSNamedPackageData_IPackageData_vftable;
extern "C" void* IPackageData_vftable;

struct BGSPackageDataTopic {
    void* vtable;
    uint64_t NameAndFlags;
    uint64_t Data;
};

extern "C" void BGSPackageDataTopic_dtor(BGSPackageDataTopic* self)
{
    BGSTopicSubtypeUnion_dtor(&self->Data);
    self->NameAndFlags &= 0xFFFFFFFFFFFFFFFCULL;
    self->vtable = &BGSNamedPackageData_IPackageData_vftable;
    BSFixedString_dtor(&self->NameAndFlags);
    self->vtable = &IPackageData_vftable;
}
}   // namespace ns_BGSPackageDataTopic_dtor

// @f4 0x1406b2b60
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataTopic {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataTopic, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataTopic_BSTCreateFactoryManager_BSFixedString_IPackageData_256_ScalarDeletingDestructor(IBSTCreator<IPackageData>* object, uint32_t flags)
{
    object->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataTopic

// @f4 0x1406b2bb0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataTopic {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTopic, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataTopic_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataTopic

// @f4 0x1406b2c00
namespace ns_BSTDerivedCreator_BGSPackageDataTopic_IPackageData_scalar_deleting_dtor {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataTopic, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataTopic_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_BGSPackageDataTopic_IPackageData_scalar_deleting_dtor

// @f4 0x1406b2c50
namespace ns_BGSPackageDataTopic_scalar_deleting_dtor {
extern "C" void BGSTopicSubtypeUnion_dtor(void* base);
extern "C" void BSFixedString_dtor(void* string);
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);
extern "C" void MemoryManager_Deallocate(void* manager, void* object, bool unk);

extern "C" uint8_t BGSNamedPackageData_IPackageData_vftable[];
extern "C" uint8_t IPackageData_vftable[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

// The package-data object.  src: reasoned name
struct BGSPackageDataTopic
{
    void* m_pVtable;      // 0x00
    uint64_t NameAndFlags;  // 0x08
    uint8_t m_auBase10[0x8];  // 0x10
};

// src: reasoned name — the deleting destructor for the package data.
void* BGSPackageDataTopic_scalar_deleting_dtor(BGSPackageDataTopic* self, uint32_t flags)
{
    BGSTopicSubtypeUnion_dtor(self->m_auBase10);

    self->NameAndFlags &= ~(uint64_t)3;
    void* string = &self->NameAndFlags;

    self->m_pVtable = BGSNamedPackageData_IPackageData_vftable;
    BSFixedString_dtor(string);

    self->m_pVtable = IPackageData_vftable;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }

    return self;
}
}   // namespace ns_BGSPackageDataTopic_scalar_deleting_dtor

// @f4 0x1406b2cd0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSPackageDataTopic_IPackageData_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void BSFixedString_ctor(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { BSFixedString_ctor(this); }
};

template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSTopicSubtypeUnion;
extern void BGSTopicSubtypeUnion_ctor(BGSTopicSubtypeUnion*) throw();
class BGSTopicSubtypeUnion {
    int mode;
    union { unsigned generalTopicSubtype; unsigned specificTopicID; };
public:
    BGSTopicSubtypeUnion() { BGSTopicSubtypeUnion_ctor(this); }
};

class BGSPackageDataTopic : public BGSNamedPackageData<IPackageData> {
public:
    virtual ~BGSPackageDataTopic();
private:
    BGSTopicSubtypeUnion Data;
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406b2cd0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataTopic, IPackageData>::Create() const;
}   // namespace ns_BSTDerivedCreator_BGSPackageDataTopic_IPackageData_Create

// @f4 0x1406b2d60  bssystem/bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSPackageDataTopic_IPackageData_Destroy(void*, IPackageData* product)
{
    delete product;
}
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406b2d80  shared/ai/BGSPackageDataTopic.h:78
namespace ns_BGSPackageDataTopic_QType {
class BSFixedString;
extern const BSFixedString BGSPackageDataTopic_Type;

class BGSPackageDataTopic {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the class. The static fixed string names the package data type.
const BSFixedString& BGSPackageDataTopic::GetTypeName() const
{
    return BGSPackageDataTopic_Type;
}
}   // namespace ns_BGSPackageDataTopic_QType

// @f4 0x1406b2d90  shared/ai/BGSPackageDataTopic.h:79
extern void* BGSPackageDataTopic_Type;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03030.
void* BGSPackageDataTopic_QTypeS()
{
    return &BGSPackageDataTopic_Type;
}

// @f4 0x142a56dc0  shared/ai/BGSPackageDataTopic.cpp:28
namespace ns_init_BGSPackageDataTopic_Type {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSPackageDataTopic_Type();
extern uint64_t BGSPackageDataTopic_Type;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSPackageDataTopic_Type() {
    BSFixedString_ctor(&BGSPackageDataTopic_Type);
    atexit_atonexit(atexit_BGSPackageDataTopic_Type);
}
}   // namespace ns_init_BGSPackageDataTopic_Type

// @f4 0x142a56de0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSPackageDataTopic[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSPackageDataTopic()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSPackageDataTopic, 0);
}

// @f4 0x142bb87d0
namespace ns_atexit_BGSPackageDataTopic_Type {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSPackageDataTopic_Type;
void BSFixedString_dtor(void *object);

void atexit_BGSPackageDataTopic_Type() { BSFixedString_dtor(&BGSPackageDataTopic_Type); }
}   // namespace ns_atexit_BGSPackageDataTopic_Type

// @f4 0x142bb87e0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IPackageData_vftable;
extern void* autoRegBGSPackageDataTopic;

void atexit_BGSPackageDataTopic_InitSDM_autoRegBGSPackageDataTopic()
{
    autoRegBGSPackageDataTopic = &IBSTCreator_IPackageData_vftable;
}
